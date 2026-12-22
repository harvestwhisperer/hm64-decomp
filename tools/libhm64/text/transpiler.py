#!/usr/bin/env python3
"""
HM64 Text Transpiler

Compiles text files to GNU assembler syntax (.s files) that can be
assembled and linked with the main game.

Generates two files for each text bank:
  - <bank_name>.s       (text data)
  - <bank_name>Index.s  (offset table)

"""

import argparse
import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

from .charmap import get_character_avatar_macro_to_index
from .codec import TextEncoder, parse_metadata

BYTES_PER_LINE = 16

# A bank with no text still takes up this much
EMPTY_BANK_SIZE = 16


class TextBankError(Exception):
    """Raised when a bank can't be compiled. The message has one problem per line."""


@dataclass
class TextBank:
    """A compiled text bank."""
    segments: Dict[int, bytes] = field(default_factory=dict)
    # Segments that are only zeros and have no text file
    padding: Set[int] = field(default_factory=set)
    # Index table entries that point to the end of the data
    end_entries: Set[int] = field(default_factory=set)

    @property
    def data(self) -> bytes:
        return b''.join(self.segments[index] for index in sorted(self.segments)) or bytes(EMPTY_BANK_SIZE)

    def get_offsets(self) -> List[Optional[int]]:
        """The index table. None for an index with no segment."""
        offsets = {}
        position = 0
        for index in sorted(self.segments):
            offsets[index] = position
            position += len(self.segments[index])

        for index in self.end_entries:
            offsets[index] = len(self.data)

        return [offsets.get(index) for index in range(max(offsets) + 1)]


def read_bank_metadata(path: Path) -> Tuple[Set[int], Dict[int, int]]:
    """Read the terminators, and the size of each padding segment, from a _metadata.txt."""
    if not path.exists():
        return set(), {}

    text = path.read_text(encoding='utf-8')
    terminators = re.findall(r'^TERMINATOR:\s*(\d+)', text, re.MULTILINE)
    padding = re.findall(r'^PADDING:\s*(\d+)\s+SIZE:\s*(\d+)', text, re.MULTILINE)
    return {int(index) for index in terminators}, {int(index): int(size) for index, size in padding}


def compile_text_bank(input_dir: Path, auto_textend: bool = True, modding: bool = False,
                      verbose: bool = False) -> TextBank:
    """
    Encode a directory of text files (text000.txt, text001.txt, ...).

    Args:
        input_dir: Directory containing text files
        auto_textend: Automatically add [TEXTEND] if missing
        modding: Ignore _metadata.txt, and end the index table with an entry for the end of the data
        verbose: Print the size of each segment
    """
    if not input_dir.is_dir():
        raise TextBankError(f"Input directory does not exist: {input_dir}")

    bank = TextBank()
    padding: Dict[int, int] = {}
    if not modding:
        bank.end_entries, padding = read_bank_metadata(input_dir / "_metadata.txt")

    # Read characterAvatars.h up front: if it can't be read, the build has to stop,
    # not report an error for each file
    get_character_avatar_macro_to_index()

    encoder = TextEncoder(modding=modding, auto_textend=auto_textend)
    errors = []

    for path in sorted(input_dir.glob("text*.txt")):
        number = path.stem.removeprefix('text')
        if not number.isdecimal():
            print(f"WARNING: Cannot parse index from filename: {path.name}", file=sys.stderr)
            continue

        index = int(number)
        if index in bank.segments:
            errors.append(f"{path.name}: there is already a file for text {index}")
            continue

        metadata, message = parse_metadata(path.read_text(encoding='utf-8'))
        try:
            bank.segments[index] = encoder.encode_text(message, metadata)
        except Exception as e:
            errors.append(f"Error compiling {path.name}: {e}")
            continue

        if verbose:
            print(f"  {path.name}: {len(bank.segments[index])} bytes")

    # Padding replaces a text file with the same index: a placeholder left from a modding extraction
    for index, size in padding.items():
        bank.segments[index] = bytes(size)
        bank.padding.add(index)
        if verbose:
            print(f"  padding segment {index}: {size} bytes (zeros)")

    if errors:
        raise TextBankError('\n'.join(errors))
    if not bank.segments and not bank.end_entries:
        raise TextBankError(f"No text files or metadata found in {input_dir}")

    if modding:
        bank.end_entries = {max(bank.segments) + 1}

    return bank


def generate_data_asm(bank: TextBank, bank_name: str) -> str:
    """Generate the assembly of a bank's text data."""
    lines = [
        f"# Auto-generated text data: {bank_name}",
        "",
        ".section .data",
        "",
        f".global {bank_name}",
        f"{bank_name}:",
        "",
    ]

    if not bank.segments:
        lines += [
            "# Empty text bank - 16-byte aligned padding",
            "    .balign 16",
            f"    .space  {EMPTY_BANK_SIZE}",
            "",
        ]

    offsets = bank.get_offsets()
    for index in sorted(bank.segments):
        data = bank.segments[index]
        is_padding = index in bank.padding

        lines.append(f"# {'Padding' if is_padding else 'Text'} segment {index} (offset 0x{offsets[index]:04X})")
        lines.append(f"{bank_name}_text_{index}:")
        if is_padding:
            lines.append(f"    .space  {len(data)}")
        else:
            for start in range(0, len(data), BYTES_PER_LINE):
                values = ', '.join(f'0x{value:02X}' for value in data[start:start + BYTES_PER_LINE])
                lines.append(f"    .byte   {values}")
        lines.append("")

    lines += [
        f"# End of {bank_name}",
        f"# Total size: {len(bank.data)} bytes",
    ]
    return '\n'.join(lines) + '\n'


def generate_index_asm(bank: TextBank, index_name: str, modding: bool = False) -> str:
    """Generate the assembly of a bank's index table: 4-byte offsets into its text data."""
    lines = [f"# Auto-generated text index: {index_name}"]
    if modding:
        lines.append("# MODDING MODE: Index built from text files only (no metadata)")
    lines += [
        "# Offsets are pre-computed at transpile time (big-endian)",
        "",
        ".section .data",
        "",
        f".global {index_name}",
        f"{index_name}:",
    ]

    for index, offset in enumerate(bank.get_offsets()):
        note = ""
        if offset is None:
            offset = 0
            note = " (undefined)"
        elif index in bank.end_entries:
            note = " (end of text data)" if modding else " (terminator)"
        elif index in bank.padding:
            note = " (padding)"
        lines.append(f"    .word   {offset}  # text {index}{note}")

    lines += ["", f"# End of {index_name}"]
    return '\n'.join(lines) + '\n'


def transpile_text_bank(input_dir: Path, output_dir: Optional[Path] = None,
                        bank_name: Optional[str] = None, verbose: bool = False,
                        auto_textend: bool = True, modding: bool = False) -> bool:
    """
    Transpile a text bank directory to assembly files.

    Args:
        input_dir: Directory containing text files
        output_dir: Output directory for .s files (default: same as input)
        bank_name: Name for the bank symbols (default: derived from directory)
        verbose: Enable verbose output
        auto_textend: Automatically add [TEXTEND] if missing
        modding: Enable modding mode (ignore metadata, add end-of-data index entry)

    Returns:
        True if successful
    """
    bank_name = bank_name or input_dir.name.replace('-', '_').replace(' ', '_')
    index_name = f"{bank_name}Index"

    output_dir = output_dir or input_dir
    output_dir.mkdir(parents=True, exist_ok=True)

    try:
        bank = compile_text_bank(input_dir, auto_textend, modding, verbose)
    except TextBankError as e:
        for error in str(e).splitlines():
            print(f"ERROR: {error}", file=sys.stderr)
        return False

    data_path = output_dir / f"{bank_name}.s"
    data_path.write_text(generate_data_asm(bank, bank_name))
    print(f"Wrote text data to {data_path}", file=sys.stderr)

    index_path = output_dir / f"{index_name}.s"
    index_path.write_text(generate_index_asm(bank, index_name, modding))
    print(f"Wrote text index to {index_path}", file=sys.stderr)

    return True


def verify_roundtrip(input_dir: Path, rom_path: Path,
                     index_start: int, index_end: int, text_start: int,
                     verbose: bool = False) -> bool:
    """
    Verify that recompiled text matches original ROM data.

    Args:
        input_dir: Directory containing text files
        rom_path: Path to the base ROM
        index_start: ROM address of index table start
        index_end: ROM address of index table end
        text_start: ROM address of text data start
        verbose: Enable verbose output

    Returns:
        True if data matches, False otherwise
    """
    try:
        bank = compile_text_bank(input_dir)
    except TextBankError as e:
        print(e)
        return False

    rom_data = rom_path.read_bytes()
    offsets = [offset or 0 for offset in bank.get_offsets()]

    matches = True
    for name, original, compiled in (
        ("Text", rom_data[text_start:index_start], bank.data),
        ("Index", rom_data[index_start:index_end], struct.pack(f'>{len(offsets)}I', *offsets)),
    ):
        if verbose:
            print(f"Original {name.lower()} size: {len(original)} bytes")
            print(f"Compiled {name.lower()} size: {len(compiled)} bytes")

        # The linker pads both with zeros
        padded = compiled.ljust(len(original), b'\x00')
        if padded == original:
            continue

        matches = False
        print(f"{name} data MISMATCH!")
        if len(padded) > len(original):
            print(f"  {len(padded) - len(original)} bytes too long")
        for i, (original_byte, compiled_byte) in enumerate(zip(original, padded)):
            if original_byte != compiled_byte:
                context = slice(max(0, i - 8), i + 8)
                print(f"  First difference at offset 0x{i:04X}:")
                print(f"    Original: {original[context].hex(' ')}")
                print(f"    Compiled: {padded[context].hex(' ')}")
                break

    if matches:
        print("MATCH: Compiled data matches original ROM data")
    return matches


def main():
    parser = argparse.ArgumentParser(
        description='HM64 Text Transpiler - Compile text files to GNU assembler',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Commands:
  transpile  - Convert text files to GNU assembler syntax (two files)
  verify     - Verify compiled output matches original ROM data

Examples:
  # Transpile text files to assembly
  %(prog)s transpile assets/text/libraryText -n libraryText -o src/text/

  This generates two files:
    - libraryText.s       (text data)
    - libraryTextIndex.s  (offset table)

"""
    )

    subparsers = parser.add_subparsers(dest='command', help='Command to execute')

    transpile_parser = subparsers.add_parser('transpile',
                                              help='Compile text to assembly')
    transpile_parser.add_argument('input', type=Path,
                                   help='Input directory containing text files')
    transpile_parser.add_argument('-o', '--output', type=Path,
                                   help='Output directory (default: same as input)')
    transpile_parser.add_argument('-n', '--name',
                                   help='Bank name for symbols (default: derived from directory)')
    transpile_parser.add_argument('-v', '--verbose', action='store_true',
                                   help='Enable verbose output')
    transpile_parser.add_argument('--no-auto-textend', action='store_true',
                                   help='Disable automatic [TEXTEND] insertion')
    transpile_parser.add_argument('--modding', action='store_true',
                                   help='Enable modding mode: ignore _metadata.txt, build index from text files only, add end-of-data entry')

    verify_parser = subparsers.add_parser('verify',
                                           help='Verify compiled output matches ROM')
    verify_parser.add_argument('input', type=Path,
                                help='Input directory containing text files')
    verify_parser.add_argument('--rom', type=Path, required=True,
                                help='Path to base ROM')
    verify_parser.add_argument('--index-start', type=str, required=True,
                                help='Index table start address (hex)')
    verify_parser.add_argument('--index-end', type=str, required=True,
                                help='Index table end address (hex)')
    verify_parser.add_argument('--text-start', type=str, required=True,
                                help='Text data start address (hex)')
    verify_parser.add_argument('-v', '--verbose', action='store_true',
                                help='Enable verbose output')

    args = parser.parse_args()

    if args.command == 'transpile':
        auto_textend = not args.no_auto_textend

        success = transpile_text_bank(
            args.input,
            output_dir=args.output,
            bank_name=args.name,
            verbose=args.verbose,
            auto_textend=auto_textend,
            modding=args.modding
        )
        sys.exit(0 if success else 1)

    elif args.command == 'verify':
        index_start = int(args.index_start, 16)
        index_end = int(args.index_end, 16)
        text_start = int(args.text_start, 16)

        success = verify_roundtrip(
            args.input,
            args.rom,
            index_start,
            index_end,
            text_start,
            verbose=args.verbose
        )

        sys.exit(0 if success else 1)

    else:
        parser.print_help()
        sys.exit(1)


if __name__ == '__main__':
    main()
