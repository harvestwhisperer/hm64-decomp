"""
HM64 Cutscene Bytecode Extractor.

Extracts cutscene bytecode from ROM and generates GNU assembly (.s) files.

They go to a folder of their own by default: the build writes the assembly it transpiles
from the DSL to assets/cutscenes/, under the same names.

Usage:
    python -m libhm64.cutscenes.extractor --all
    python -m libhm64.cutscenes.extractor --bank <name>
    python -m libhm64.cutscenes.extractor --offset <hex> --length <hex>
"""

import argparse
import csv
import sys
import traceback
from collections import deque
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Optional, Set

from ..common import rom
from ..common.paths import REGIONS, baserom_path
from ..data import ROM_SEGMENT_START_SYMBOLS, ROM_SEGMENT_END_SYMBOLS, address_csv
from .opcodes import (
    ANIM_END, ANIM_LOOP, COMMAND_SPECS, DATA_DIRECTIVES, EXECUTE_SUBROUTINE_OPCODE, OPERAND_SIZES,
    SET_ANIM_DATA_PTR_OPCODES, SPAWN_EXECUTOR_OPCODE
)

# Active cutscene-addresses CSV. Defaults to US; switch via set_region().
ACTIVE_CUTSCENE_CSV: Path = address_csv('cutscene', 'us')

ANIM_FRAME_SIZE = 8
ANIM_TERMINATOR_SIZE = 4

# SET_OTHER_EXECUTOR_PTR, SET_CALLBACK_ROUTINE, BRANCH_IF_U16_PTR_IN_RANGE, and
# BRANCH_IF_U8_PTR_RANGE have a target too, but it gets no label and doesn't count as evidence
# of code in CutsceneBytecodeParser._is_animation()
UNLABELED_TARGET_OPCODES = (12, 39, 80, 86)


def set_region(region: str) -> None:
    """Select which region's cutscene-address CSV the loaders use ('us' or 'jp')."""
    global ACTIVE_CUTSCENE_CSV
    ACTIVE_CUTSCENE_CSV = address_csv('cutscene', region)


# =============================================================================
# DATA CLASSES
# =============================================================================

@dataclass
class ParsedItem:
    """A piece of a bank. This class is for raw data, and the subclasses are for everything else."""
    offset: int
    raw_bytes: bytes

    def u16(self, pos: int) -> int:
        return int.from_bytes(self.raw_bytes[pos:pos + 2], 'big')

    def s16(self, pos: int) -> int:
        return int.from_bytes(self.raw_bytes[pos:pos + 2], 'big', signed=True)


@dataclass
class ParsedCommand(ParsedItem):
    """A cutscene command"""

    def __post_init__(self):
        self.opcode = self.u16(0)
        self.name, _, operands = COMMAND_SPECS[self.opcode]
        self.operand_types = [operand_type for _, operand_type in operands]

    @property
    def target(self) -> Optional[int]:
        """Offset of the code or animation data that the command points to"""
        if 'rel16' not in self.operand_types or self.opcode in UNLABELED_TARGET_OPCODES:
            return None
        preceding = self.operand_types[:self.operand_types.index('rel16')]
        pos = 2 + sum(OPERAND_SIZES[operand_type] for operand_type in preceding)
        return self.offset + pos + self.s16(pos)

    @property
    def targets_animation(self) -> bool:
        return self.opcode in SET_ANIM_DATA_PTR_OPCODES

    @property
    def target_label(self) -> str:
        if self.targets_animation:
            prefix = 'anim'
        elif self.opcode == EXECUTE_SUBROUTINE_OPCODE:
            prefix = 'sub'
        elif self.opcode == SPAWN_EXECUTOR_OPCODE:
            prefix = f'executor_{self.u16(2)}'
        else:
            prefix = 'branch'
        return f'{prefix}_{self.target:X}'


@dataclass
class ParsedAnimationEntry(ParsedItem):
    """A frame of an animation sequence, or its end or loop marker"""

    @property
    def target(self) -> Optional[int]:
        """Offset of the frame that a loop marker returns to"""
        return self.offset + 2 + self.s16(2) if self.u16(0) == ANIM_LOOP else None

    @property
    def target_label(self) -> str:
        return f'anim_{self.target:X}'


# =============================================================================
# BYTECODE PARSER
# =============================================================================

class CutsceneBytecodeParser:
    """
    Splits a bank into commands, animation data, and raw data.

    Nothing in a bank marks where animation data is, so parse() finds it by scanning the bank
    for commands twice. The first scan collects the targets of the commands. It also reads
    animation data as if it were commands, so some of the targets it finds are false.
    _is_animation() rejects those, and the second scan splits the bank with what's left.
    """

    def __init__(self, data: bytes, base_offset: int = 0):
        self.data = bytes(data)
        self.base_offset = base_offset
        # Code targets, and the offsets of the commands that point to each of them
        self.code_target_sources: Dict[int, Set[int]] = {}

    def parse(self, code_start: int = 0) -> List[ParsedItem]:
        """
        Parse the whole bank.

        code_start: byte offset (within the bank) where executable code begins.
        Bytes before it are the leading local-buffer storage and are emitted as
        a single raw data block, not decoded -- otherwise the scan mis-frames
        them and corrupts the framing of the code that follows.
        """
        targets = self._follow_animation_loops(self._find_targets(code_start))
        anim_targets = {target for target in targets if self._is_animation(target)}

        items: List[ParsedItem] = []
        if code_start > 0:
            items.append(ParsedItem(self.base_offset, self.data[:code_start]))

        pos = code_start
        while pos + 2 <= len(self.data):
            if self.base_offset + pos in anim_targets:
                parsed = self._parse_animation(pos)
            elif self._u16(pos) not in COMMAND_SPECS:
                parsed = [self._parse_padding(pos)]
            else:
                command = self._parse_command(pos)
                if command is None:
                    # Alignment padding at the end of the bank
                    parsed = [ParsedItem(self.base_offset + pos, self.data[pos:])]
                else:
                    parsed = [command]
                    if command.targets_animation and self._is_animation(command.target):
                        anim_targets.add(command.target)

            items += parsed
            pos += sum(len(item.raw_bytes) for item in parsed)

        return items

    def _u16(self, pos: int) -> int:
        return int.from_bytes(self.data[pos:pos + 2], 'big')

    def _contains(self, offset: int) -> bool:
        return self.base_offset <= offset < self.base_offset + len(self.data)

    def _parse_command(self, pos: int) -> Optional[ParsedCommand]:
        """Parse the command at a position. Returns None if the bank ends before the command does."""
        size = COMMAND_SPECS[self._u16(pos)][1]
        if pos + size > len(self.data):
            return None
        return ParsedCommand(self.base_offset + pos, self.data[pos:pos + size])

    def _parse_animation(self, pos: int) -> List[ParsedAnimationEntry]:
        """Parse an animation sequence, up to its terminator or the end of the bank"""
        entries = []
        while True:
            is_terminator = self._u16(pos) in (ANIM_END, ANIM_LOOP)
            size = ANIM_TERMINATOR_SIZE if is_terminator else ANIM_FRAME_SIZE
            if pos + size > len(self.data):
                return entries
            entries.append(ParsedAnimationEntry(self.base_offset + pos, self.data[pos:pos + size]))
            if is_terminator:
                return entries
            pos += size

    def _parse_padding(self, pos: int) -> ParsedItem:
        """Parse data that isn't a command: 4 bytes for an ANIM_END or a padded terminator, or 2"""
        is_terminator = self.data[pos:pos + 4] in (b'\xFF\xFF\0\0', b'\xFE\0\0\0')
        return ParsedItem(self.base_offset + pos, self.data[pos:pos + (4 if is_terminator else 2)])

    def _find_targets(self, code_start: int) -> Set[int]:
        """Return the possible animation targets, and fill in code_target_sources"""
        anim_targets = set()

        pos = code_start
        while pos + 2 <= len(self.data):
            if self._u16(pos) not in COMMAND_SPECS:
                pos += 2
                continue

            command = self._parse_command(pos)
            if command is None:
                break

            target = command.target
            if command.targets_animation:
                if self._contains(target):
                    anim_targets.add(target)
            # Commands are always at even offsets, so an odd target is a false one
            elif target is not None and target % 2 == 0:
                self.code_target_sources.setdefault(target, set()).add(command.offset)

            pos += len(command.raw_bytes)

        return anim_targets

    def _follow_animation_loops(self, anim_targets: Set[int]) -> Set[int]:
        """Add the targets of the loops in the animations, and in the animations those lead to"""
        found = set(anim_targets)
        queue = deque(anim_targets)
        while queue:
            for entry in self._parse_animation(queue.popleft() - self.base_offset):
                if entry.target is not None and entry.target not in found and self._contains(entry.target):
                    found.add(entry.target)
                    queue.append(entry.target)
        return found

    def _is_animation(self, target: int) -> bool:
        """
        Check whether a target really is animation data.

        A real animation has a terminator on its 8-byte grid, and no code before it. If a false
        target were kept, the frames read from it would run over real code and drop its labels.

        Code inside the animation only counts if a command outside it points there. If all the
        commands that do are inside it too, they're animation frames that were read as commands.
        """
        if not self._contains(target):
            return False

        entries = self._parse_animation(target - self.base_offset)
        if not entries or entries[-1].u16(0) not in (ANIM_END, ANIM_LOOP):
            return False

        end = entries[-1].offset
        return not any(
            target < code_target <= end and any(source < target or source > end for source in sources)
            for code_target, sources in self.code_target_sources.items()
        )


# =============================================================================
# ASSEMBLY OUTPUT
# =============================================================================

def format_rom_address(addr: int, use_symbols: bool, is_end: bool = False) -> str:
    """
    Format a ROM address, using the name of the segment that starts there if there is one,
    or that ends there if is_end is set.
    """
    if use_symbols:
        symbols = ROM_SEGMENT_END_SYMBOLS if is_end else ROM_SEGMENT_START_SYMBOLS
        if addr in symbols:
            return symbols[addr]
    return f"0x{addr:08X}"


def format_data(raw_bytes: bytes) -> str:
    """Format raw data as a .byte directive"""
    return f"    .byte   {', '.join(f'0x{b:02X}' for b in raw_bytes)}"


def format_animation_entry(entry: ParsedAnimationEntry) -> List[str]:
    """Format an animation frame or its end or loop marker"""
    anim_id = entry.u16(0)
    if anim_id == ANIM_END:
        return ["    .half   0xFFFF", "    .half   0"]
    if anim_id == ANIM_LOOP:
        return ["    .half   0xFFFE", f"    .half   {entry.s16(2)}"]

    flag, *vec, wait, flip = entry.raw_bytes[2:]
    x, y, z = (v - 0x100 if v >= 0x80 else v for v in vec)
    return [
        f"    .half   0x{anim_id:04X}",
        f"    .byte   0x{flag:02X}",
        f"    .byte   {x}, {y}, {z}",
        f"    .byte   {wait}",
        f"    .byte   0x{flip:02X}",
    ]


def format_command(command: ParsedCommand, use_symbols: bool) -> List[str]:
    """Format a command, with a directive for each operand"""
    lines = [f"    .half   0x{command.opcode:04X}  # {command.name}"]

    pos = 2
    for operand_type in command.operand_types:
        size = OPERAND_SIZES[operand_type]
        raw_value = command.raw_bytes[pos:pos + size]

        if operand_type == 'rel16':
            value = str(command.s16(pos))
        elif operand_type in ('addr32', 'rom_start32', 'rom_end32'):
            value = format_rom_address(int.from_bytes(raw_value, 'big'), use_symbols, operand_type == 'rom_end32')
        else:
            value = f"0x{raw_value.hex().upper()}"

        lines.append(f"    {DATA_DIRECTIVES[size]}   {value}")
        pos += size

    return lines


def format_asm(items: List[ParsedItem], bank_name: str, use_symbols: bool = True) -> str:
    """
    Format a parsed bank as GNU assembly.

    Args:
        items: Contents of the bank
        bank_name: Name for the bank (used in labels)
        use_symbols: Use symbolic names for ROM addresses when available
    """
    lines = [
        f"# {bank_name} - Cutscene Data",
        "# Auto-generated by libhm64.cutscenes.extractor",
        "",
        ".section .data",
        ".balign 4",
        f".global {bank_name}_start",
        f"{bank_name}_start:",
        "",
    ]

    # The first item that points to an offset names it
    labels: Dict[int, str] = {}
    for item in items:
        if isinstance(item, (ParsedCommand, ParsedAnimationEntry)) and item.target is not None:
            labels.setdefault(item.target, item.target_label)

    # The markers tell asm_to_dsl where the animation data is, so that it doesn't have to work it
    # out again
    in_animation = False
    for item in items:
        is_animation = isinstance(item, ParsedAnimationEntry)

        if in_animation and not is_animation:
            lines.append("    # @anim_end")
        if item.offset in labels:
            lines.append(f"{labels[item.offset]}:")
        if is_animation and not in_animation:
            lines.append("    # @anim_begin")
        in_animation = is_animation

        if is_animation:
            lines += format_animation_entry(item)
        elif isinstance(item, ParsedCommand):
            lines += format_command(item, use_symbols)
        else:
            lines.append(format_data(item.raw_bytes))

    if in_animation:
        lines.append("    # @anim_end")

    lines += ["", f".global {bank_name}_end", f"{bank_name}_end:"]

    return "\n".join(lines)


# =============================================================================
# CSV LOADING
# =============================================================================

def load_cutscene_addresses(csv_path: Path) -> List[Dict]:
    """Load cutscene bank addresses from CSV"""
    banks = []
    if not csv_path.exists():
        return banks

    with open(csv_path, 'r', newline='', encoding='utf-8') as f:
        reader = csv.reader(f)
        for row in reader:
            if len(row) < 3:
                continue
            try:
                banks.append({
                    'start': int(row[0], 16),
                    'end': int(row[1], 16),
                    'name': row[2].strip() if len(row) > 2 else f"bank_{len(banks)}",
                })
            except ValueError:
                continue

    return banks


# =============================================================================
# MAIN
# =============================================================================

def extract_bank(bank: Dict, output_dir: Path, use_symbols: bool = True, code_start: int = 0) -> bool:
    """Extract a single cutscene bank to assembly.

    Args:
        bank: Bank info dict with 'start', 'end', 'name' keys
        output_dir: Directory to write output files
        use_symbols: Use symbolic names for ROM addresses
        code_start: Byte offset where code begins (size of leading local buffer)

    Returns:
        True if extraction succeeded
    """
    print(f"  Extracting: {bank['name']}")

    try:
        rom_data = rom.get_rom()
        data = rom_data[bank['start']:bank['end']]

        items = CutsceneBytecodeParser(data, base_offset=bank['start']).parse(code_start)
        output = format_asm(items, bank['name'], use_symbols)

        output_path = output_dir / f"{bank['name']}.s"
        with open(output_path, 'w', encoding='utf-8') as f:
            f.write(output)
            f.write('\n')

        print(f"    Wrote {output_path.name} ({len(items)} commands)")
        return True

    except Exception as e:
        print(f"    Error: {e}")
        traceback.print_exc()
        return False


def extract_all(output_dir: Path, use_symbols: bool = True):
    """Extract all cutscene banks."""
    output_dir.mkdir(parents=True, exist_ok=True)

    banks = load_cutscene_addresses(ACTIVE_CUTSCENE_CSV)
    if not banks:
        print(f"No banks found in {ACTIVE_CUTSCENE_CSV}")
        return

    print(f"Found {len(banks)} cutscene banks")

    success = 0
    for bank in banks:
        if extract_bank(bank, output_dir, use_symbols=use_symbols):
            success += 1

    print(f"\nExtracted {success}/{len(banks)} banks")


def extract_one(name: str, output_dir: Path, use_symbols: bool = True):
    """Extract a single bank by name."""
    output_dir.mkdir(parents=True, exist_ok=True)

    banks = load_cutscene_addresses(ACTIVE_CUTSCENE_CSV)
    bank = next((b for b in banks if b['name'] == name), None)

    if bank is None:
        print(f"Bank not found: {name}")
        print("Available banks:")
        for b in banks:
            print(f"  - {b['name']}")
        return

    extract_bank(bank, output_dir, use_symbols=use_symbols)


def list_banks():
    """List all available cutscene banks"""
    banks = load_cutscene_addresses(ACTIVE_CUTSCENE_CSV)
    if not banks:
        print(f"No banks found in {ACTIVE_CUTSCENE_CSV}")
        return

    print(f"Cutscene banks ({len(banks)} total):")
    for i, bank in enumerate(banks):
        size = bank['end'] - bank['start']
        print(f"  {i+1:2d}. {bank['name']:30s} 0x{bank['start']:06X}-0x{bank['end']:06X} ({size} bytes)")


def main():
    parser = argparse.ArgumentParser(
        description='Extract HM64 cutscene bytecode to GNU assembly'
    )

    source_group = parser.add_mutually_exclusive_group(required=True)
    source_group.add_argument('--all', '-a', action='store_true',
                              help='Extract all banks from CSV')
    source_group.add_argument('--bank', '-b', type=str,
                              help='Extract a single bank by name')
    source_group.add_argument('--list', '-l', action='store_true',
                              help='List available banks')
    source_group.add_argument('--offset', '-o', type=lambda x: int(x, 0),
                              help='Extract from offset (requires --length)')

    parser.add_argument('--length', type=lambda x: int(x, 0),
                        help='Length in bytes (required with --offset)')
    parser.add_argument('--output-dir', '-d', type=str, default='assets/cutscenes/extracted',
                        help='Output directory')
    parser.add_argument('--name', '-n', type=str, default='cutscene_bank',
                        help='Bank name (for --offset mode)')
    parser.add_argument('--symbols', dest='use_symbols', action='store_true', default=True,
                        help='Use symbolic names for ROM addresses (default)')
    parser.add_argument('--no-symbols', dest='use_symbols', action='store_false',
                        help='Use raw hex for ROM addresses')
    parser.add_argument('--region', choices=REGIONS, default='us',
                        help='ROM region: selects the address CSV and default baserom (default: us)')
    parser.add_argument('--rom', type=str, default=None,
                        help='Override the ROM path (defaults to baserom.<region>.z64 at repo root)')

    args = parser.parse_args()

    set_region(args.region)
    rom.set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    if args.list:
        list_banks()
        return

    output_dir = Path(args.output_dir)

    if args.all:
        extract_all(output_dir, use_symbols=args.use_symbols)
    elif args.bank:
        extract_one(args.bank, output_dir, use_symbols=args.use_symbols)
    elif args.offset is not None:
        if args.length is None:
            print("Error: --length required with --offset")
            sys.exit(1)
        output_dir.mkdir(parents=True, exist_ok=True)
        bank = {
            'start': args.offset,
            'end': args.offset + args.length,
            'name': args.name,
        }
        extract_bank(bank, output_dir, use_symbols=args.use_symbols)


if __name__ == '__main__':
    main()
