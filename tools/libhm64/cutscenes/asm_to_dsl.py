"""
HM64 Cutscene ASM to DSL Converter.

Converts the assembly files (.s) that libhm64.cutscenes.extractor writes into
DSL for the cutscene transpiler.

Usage:
    python -m libhm64.cutscenes.asm_to_dsl input.s -o output.cutscene
    python -m libhm64.cutscenes.asm_to_dsl input.s  # prints to stdout
"""

import argparse
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple, Union

from .opcodes import ANIM_END, ANIM_LOOP, COMMAND_SPECS, OPERAND_SIZES, SET_ANIM_DATA_PTR_OPCODES


# =============================================================================
# DATA CLASSES
# =============================================================================

@dataclass
class AsmValue:
    """A value from a data directive: a number, or a symbol"""
    offset: int
    size: int  # 1, 2, or 4 bytes
    value: int = 0
    symbol: Optional[str] = None


@dataclass
class AsmFile:
    """The contents of an assembly file"""
    values: List[AsmValue] = field(default_factory=list)
    labels: Dict[int, str] = field(default_factory=dict)  # offset -> label
    anim_offsets: Set[int] = field(default_factory=set)  # bytes marked as animation data


@dataclass
class DecodedCommand:
    """A decoded cutscene command"""
    offset: int
    opcode: int
    params: List[str]

    @property
    def name(self) -> str:
        return COMMAND_SPECS[self.opcode][0]

    @property
    def size(self) -> int:
        return COMMAND_SPECS[self.opcode][1]


@dataclass
class AnimFrame:
    """Animation frame data"""
    offset: int
    anim_id: int
    flag: int
    vec: Tuple[int, int, int]
    wait: int
    flip: int


@dataclass
class AnimEnd:
    """Animation end marker"""
    offset: int


@dataclass
class AnimLoop:
    """Animation loop marker"""
    offset: int
    target_label: str


@dataclass
class RawData:
    """A 32-bit data word emitted verbatim (.long)"""
    offset: int
    word: int


# Type alias for decoded items
DecodedItem = Union[DecodedCommand, AnimFrame, AnimEnd, AnimLoop, RawData]


# =============================================================================
# ASM PARSER
# =============================================================================

ASM_DATA_SIZES = {'byte': 1, 'half': 2, 'hword': 2, 'short': 2, 'word': 4, 'long': 4}


def parse_asm(path: Path) -> AsmFile:
    """Parse the data directives, labels, and animation markers of an assembly file"""

    asm = AsmFile()
    offset = 0
    in_animation = False

    for line in path.read_text().splitlines():

        if '@anim_begin' in line:
            in_animation = True
        elif '@anim_end' in line:
            in_animation = False

        line = line.split('#')[0].strip()

        label = re.match(r'(\w+):\s*', line)
        if label:
            asm.labels[offset] = label.group(1)
            line = line[label.end():]

        align = re.match(r'\.b?align\s+(\d+)', line)
        if align:
            offset += -offset % int(align.group(1))
            continue

        data = re.match(r'\.(byte|half|hword|short|word|long)\s+(.+)', line)
        if not data:
            continue

        size = ASM_DATA_SIZES[data.group(1)]
        for text in data.group(2).split(','):
            text = text.strip()
            try:
                asm.values.append(AsmValue(offset, size, value=int(text, 0)))
            except ValueError:
                asm.values.append(AsmValue(offset, size, symbol=text))
            if in_animation:
                asm.anim_offsets.update(range(offset, offset + size))
            offset += size

    return asm


# =============================================================================
# COMMAND DECODER
# =============================================================================

def to_signed(value: int, size: int) -> int:
    """Convert an unsigned value of a number of bytes to signed"""
    sign_bit = 1 << (8 * size - 1)
    return value - 2 * sign_bit if value >= sign_bit else value


class CommandDecoder:
    """
    Decodes the values of an assembly file into commands and animation data.

    code_start is the size of the bank's leading local-buffer storage. The bytes before it are
    the initial values of variables, not code. Use 0 for a bank that doesn't begin with storage.
    """

    def __init__(self, asm: AsmFile, code_start: int = 0):
        self.values = asm.values
        self.labels = asm.labels  # labels created while decoding are added to it
        self.marked_offsets = asm.anim_offsets
        self.code_start = code_start
        self.start_idx = next((i for i, v in enumerate(self.values) if v.offset >= code_start), 0)
        self.idx = 0
        self.animation_targets: Set[int] = set()
        self.animation_offsets: Set[int] = set()  # every byte of animation data

    def decode(self) -> List[DecodedItem]:
        """Decode everything, in order of offset"""

        if self.marked_offsets:
            animations = self._decode_marked_animations()
        else:
            animations = self._decode_targeted_animations()

        items = animations + self._decode_commands()
        items.sort(key=lambda item: item.offset)

        # Everything that can't be written as a command or animation data stays as raw words, so
        # that the output always assembles to the same bytes
        self._read_words()
        items = self._lift_false_commands(items)
        items += self._decode_leading_storage()
        items += self._fill_gaps(items)

        return sorted(items, key=lambda item: item.offset)

    # --- Commands ---

    def _decode_commands(self) -> List[DecodedCommand]:
        """Decode everything outside the animation data that looks like a command"""

        commands = []
        self.idx = self.start_idx

        while self.idx < len(self.values):
            value = self.values[self.idx]
            self.idx += 1
            if (value.offset not in self.animation_offsets
                    and value.size == 2 and value.symbol is None and value.value in COMMAND_SPECS):
                commands.append(self._decode_command(value))

        return commands

    def _decode_command(self, opcode: AsmValue) -> DecodedCommand:
        """Decode the operands of a command"""

        name, _, operands = COMMAND_SPECS[opcode.value]
        params = []

        for operand_name, operand_type in operands:
            operand = self.values[self.idx] if self.idx < len(self.values) else None
            if operand is None or operand.size != OPERAND_SIZES[operand_type]:
                raise ValueError(f"{name} at 0x{opcode.offset:X}: expected a value of "
                                 f"{OPERAND_SIZES[operand_type]} byte(s) for {operand_name}")
            self.idx += 1

            if operand_type.startswith('pad'):
                continue

            if operand.symbol is not None:
                params.append(operand.symbol)
            elif operand_type == 'rel16':
                target = operand.offset + to_signed(operand.value, 2)
                if opcode.value in SET_ANIM_DATA_PTR_OPCODES and target > 0:
                    self.animation_targets.add(target)
                params.append(self._get_label_at(target))
            elif operand_type in ('addr32', 'rom_start32', 'rom_end32'):
                # Addresses of local variables stay as numbers too. Declaring the variables
                # could get the size of the leading storage wrong, because they can overlap.
                params.append(f"0x{operand.value:08X}")
            elif operand_type in ('s8', 's16'):
                params.append(str(to_signed(operand.value, operand.size)))
            else:
                params.append(str(operand.value))

        return DecodedCommand(opcode.offset, opcode.value, params)

    def _get_label_at(self, offset: int) -> str:
        """Get or create a label for an offset"""
        return '.' + self.labels.setdefault(offset, f"loc_{offset:X}")

    # --- Animation data ---

    def _decode_marked_animations(self) -> List[DecodedItem]:
        """Decode the animation data that the extractor marked"""

        self.animation_offsets = set(self.marked_offsets)
        items = []

        # A run of marked bytes can hold several animations
        self.idx = 0
        while self.idx < len(self.values):
            before = self.idx
            if self.values[self.idx].offset in self.marked_offsets:
                items += self._decode_animation()
            if self.idx == before:
                self.idx += 1

        return items

    def _decode_targeted_animations(self) -> List[DecodedItem]:
        """
        Decode the animation data that commands point to, for a file without markers.

        The extractor leaves them out if it finds no animation data in a bank.
        """

        self._decode_commands()  # to collect animation_targets

        idx_by_offset = {value.offset: i for i, value in enumerate(self.values)}
        items = []
        for target in sorted(self.animation_targets):
            if target in idx_by_offset:
                self.idx = idx_by_offset[target]
                items += self._decode_animation()

        return items

    def _decode_animation(self) -> List[DecodedItem]:
        """Decode animation data up to a terminator, or to the first value that can't be part of it"""

        items = []

        while self.idx < len(self.values):
            start = self.values[self.idx]

            if start.size != 2 or (self.marked_offsets and start.offset not in self.marked_offsets):
                break

            if start.value in (ANIM_END, ANIM_LOOP):
                operand = self.values[self.idx + 1] if self.idx + 1 < len(self.values) else None
                has_operand = operand is not None and operand.size == 2
                self.idx += 2 if has_operand else 1
                self.animation_offsets.update(range(start.offset, start.offset + (4 if has_operand else 2)))

                if start.value == ANIM_END:
                    items.append(AnimEnd(start.offset))
                elif has_operand:
                    target = operand.offset + to_signed(operand.value, 2)
                    items.append(AnimLoop(start.offset, self._get_label_at(target)))
                break

            frame = self.values[self.idx + 1:self.idx + 7]
            if len(frame) < 6 or any(value.size != 1 for value in frame):
                break

            flag, x, y, z, wait, flip = (value.value for value in frame)
            items.append(AnimFrame(start.offset, start.value, flag, (x, y, z), wait, flip))
            self.animation_offsets.update(range(start.offset, start.offset + 8))
            self.idx += 7

        return items

    # --- Raw data ---

    def _read_words(self) -> None:
        """Collect the bytes of the file, and the aligned 32-bit words that have no symbols"""

        self.bytes: Dict[int, Optional[int]] = {}  # None for part of a symbol
        for value in self.values:
            raw = (value.value & ((1 << (8 * value.size)) - 1)).to_bytes(value.size, 'big')
            for i, byte in enumerate(raw):
                self.bytes[value.offset + i] = None if value.symbol is not None else byte

        self.words: Dict[int, int] = {}
        for offset in self.bytes:
            if offset % 4 == 0:
                word = [self.bytes.get(offset + i) for i in range(4)]
                if None not in word:
                    self.words[offset] = int.from_bytes(bytes(word), 'big')

    def _decode_leading_storage(self) -> List[RawData]:
        """Return the initial values of the local variables, before code_start"""

        storage = []
        offset = 0
        while offset < self.code_start and offset in self.words:
            storage.append(RawData(offset, self.words[offset]))
            offset += 4

        return storage

    def _lift_false_commands(self, items: List[DecodedItem]) -> List[DecodedItem]:
        """Turn commands that are really data into raw words"""

        item_offsets = {item.offset for item in items}

        lifted = []
        for item in items:
            if (isinstance(item, DecodedCommand)
                    and (self._has_false_target(item, item_offsets) or self._has_nonzero_padding(item))
                    and all(item.offset + i in self.words for i in range(0, item.size, 4))):
                lifted += [RawData(item.offset + i, self.words[item.offset + i]) for i in range(0, item.size, 4)]
            else:
                lifted.append(item)

        return lifted

    def _has_false_target(self, command: DecodedCommand, item_offsets: Set[int]) -> bool:
        """Check for a SET_ANIM_DATA_PTR that points to itself, or into the middle of something"""

        if command.opcode not in SET_ANIM_DATA_PTR_OPCODES:
            return False

        # Only labels that _get_label_at() created: the extractor's are right
        target = re.fullmatch(r'\.loc_([0-9A-F]+)', command.params[0])
        return target is not None and int(target.group(1), 16) not in item_offsets

    def _has_nonzero_padding(self, command: DecodedCommand) -> bool:
        """
        Check for data in a command's padding, which is always 0 in a real one.

        The transpiler would write 0 over it. This happens to animation frames that start with a
        valid opcode: as a SET_FRAME_DELTA, their wait and flip bytes are padding.
        """

        offset = command.offset + 2
        for _, operand_type in COMMAND_SPECS[command.opcode][2]:
            size = OPERAND_SIZES[operand_type]
            if operand_type.startswith('pad') and any(self.bytes.get(offset + i) for i in range(size)):
                return True
            offset += size

        return False

    def _fill_gaps(self, items: List[DecodedItem]) -> List[RawData]:
        """Return the words with bytes that no item covers, like an ANIM_END between commands"""

        covered = set(self.animation_offsets)
        for item in items:
            if isinstance(item, (DecodedCommand, RawData)):
                size = item.size if isinstance(item, DecodedCommand) else 4
                covered.update(range(item.offset, item.offset + size))

        gaps = {offset - offset % 4 for offset in self.bytes.keys() - covered}
        return [RawData(offset, self.words[offset]) for offset in sorted(gaps & self.words.keys())]


# =============================================================================
# DSL OUTPUT
# =============================================================================

def format_item(item: DecodedItem) -> str:
    """Format a decoded item as DSL"""

    if isinstance(item, DecodedCommand):
        return f"{item.name.removeprefix('CMD_')} {', '.join(item.params)}".rstrip()

    if isinstance(item, AnimFrame):
        x, y, z = item.vec
        return f".anim_frame {item.anim_id}, 0x{item.flag:02X}, ({x}, {y}, {z}), {item.wait}, {item.flip}"

    if isinstance(item, AnimEnd):
        return ".anim_end"

    if isinstance(item, AnimLoop):
        return f".anim_loop {item.target_label}"

    # In the DSL, .word is 2 bytes and .long is 4
    return f".long   0x{item.word:08X}"


def format_dsl(items: List[DecodedItem], labels: Dict[int, str]) -> str:
    """Format decoded items as DSL"""

    lines = ["; Auto-generated from ASM by hm64_asm_to_dsl.py", ""]

    for item in items:
        if item.offset in labels:
            lines += ["", f".{labels[item.offset]}:"]
        lines.append(f"    {format_item(item)}")

    return '\n'.join(lines)


# =============================================================================
# MAIN
# =============================================================================

def main():
    parser = argparse.ArgumentParser(
        description='Convert HM64 cutscene ASM files to DSL format'
    )
    parser.add_argument('input', help='Input .s assembly file')
    parser.add_argument('-o', '--output', help='Output .cutscene file (default: stdout)')
    parser.add_argument('--code-start', type=lambda x: int(x, 0), default=0,
                        help="Offset where code begins (bank's cutscene entry-point "
                             "offset). Bytes before it are leading local-buffer storage.")

    args = parser.parse_args()

    input_path = Path(args.input)
    if not input_path.exists():
        print(f"Error: Input file '{args.input}' not found", file=sys.stderr)
        sys.exit(1)

    asm = parse_asm(input_path)
    output = format_dsl(CommandDecoder(asm, args.code_start).decode(), asm.labels)

    # Write output
    if args.output:
        output_path = Path(args.output)
        with open(output_path, 'w') as f:
            f.write(output)
            f.write('\n')
        print(f"Wrote {output_path}")
    else:
        print(output)


if __name__ == '__main__':
    main()
