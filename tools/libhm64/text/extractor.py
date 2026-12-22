"""
Text Extractor for HM64 Build System.

Extracts text data from ROM into editable text files that can be
reassembled during the build process.

Extracted format:
    assets/text/<bank_name>/
        _metadata.txt           # Bank metadata (addresses, terminators)
        text000.txt             # Decoded text segment 0
        text001.txt             # Decoded text segment 1
        ...

Usage:
    python -m libhm64.text.extractor extract_all
    python -m libhm64.text.extractor extract <bank_name>
    python -m libhm64.text.extractor list_banks
"""

import argparse
import re
import struct
import sys
import traceback
from pathlib import Path
from typing import List, NamedTuple

from ..common import rom
from ..common.paths import REGIONS, REPO_ROOT, baserom_path
from . import addresses
from .charmap import get_character_avatar_macros
from .codec import TextDecoder, TextEncoder
from .layout import infer_message_box_type


# Default output directory
DEFAULT_OUTPUT_DIR = REPO_ROOT / "assets" / "text"

# Segments up to this size are encoded again to check that they are really text
MAX_JUNK_SEGMENT_SIZE = 16


class Segment(NamedTuple):
    """One entry of a bank's index table, and the data it points to."""
    index: int
    address: int
    data: bytes
    is_terminator: bool  # points to the end of the text data

    @property
    def is_padding(self) -> bool:
        return len(self.data) > 0 and not any(self.data)


def read_segments(bank: addresses.TextBankInfo) -> List[Segment]:
    """Read a bank's segments from the ROM."""
    rom_data = rom.get_rom()
    text_size = bank.text_end - bank.text_start

    offsets = list(struct.unpack_from(f'>{bank.index_count}I', rom_data, bank.index_start))
    # Zeros at the end pad the table
    while len(offsets) > 1 and offsets[-1] == 0:
        offsets.pop()

    segments = []
    for index, offset in enumerate(offsets):
        next_offset = offsets[index + 1] if index + 1 < len(offsets) else text_size
        start = bank.text_start + offset
        end = bank.text_start + min(next_offset, text_size)
        segments.append(Segment(index, start, bytes(rom_data[start:end]), offset >= text_size))

    return segments


def decode_segment(data: bytes, modding: bool = False) -> str:
    """Decode a segment, or keep its bytes as [RAWBYTES:...] if it isn't a well-formed message."""
    text = TextDecoder(modding).decode_text(data)

    is_raw = re.search(r'\[CHAR:0x[0-9A-F]{2}\]|\[WORD:0x[0-9A-F]{4}\]', text) is not None

    # Short junk can decode to characters but not encode back to the same bytes. Modding
    # builds don't need the same bytes.
    if not is_raw and not modding and len(data) <= MAX_JUNK_SEGMENT_SIZE:
        is_raw = TextEncoder().encode_text(text).rstrip(b'\x00') != data.rstrip(b'\x00')

    if is_raw:
        return f'[RAWBYTES:{data.hex()}]\n# Decoded interpretation: {text}'
    return text


def write_segment(path: Path, bank_name: str, segment: Segment, modding: bool) -> None:
    text = decode_segment(segment.data, modding)

    if addresses.is_selection_segment(bank_name, segment.index):
        box_type = 'SELECTION'
    else:
        box_type = infer_message_box_type(text)

    with open(path, 'w', encoding='utf-8') as f:
        f.write(f"# MESSAGE_BOX_TYPE: {box_type}\n")
        # The original text already has its line breaks. Without this, a
        # modding build re-wraps it (auto line breaks are on by default
        # there) and moves them. New messages leave it out and still wrap.
        f.write("# AUTO_LINEBREAK: false\n")
        f.write(f"# Text Segment {segment.index}\n")
        f.write(f"# Address: 0x{segment.address:08X}\n")
        f.write(f"# Size: {len(segment.data)} bytes\n")
        f.write(text)


def write_metadata(path: Path, bank: addresses.TextBankInfo, segments: List[Segment]) -> None:
    """Write what the text files don't hold but the index table needs (read by the transpiler)."""
    terminators = [segment for segment in segments if segment.is_terminator]
    padding = [segment for segment in segments if segment.is_padding]

    with open(path, 'w', encoding='utf-8') as f:
        f.write("# Text Bank Metadata\n")
        f.write(f"# INDEX_START: 0x{bank.index_start:08X}\n")
        f.write(f"# INDEX_END: 0x{bank.index_end:08X}\n")
        f.write(f"# TEXT_START: 0x{bank.text_start:08X}\n")
        f.write(f"# TOTAL_SEGMENTS: {len(segments)}\n")
        f.write("\n")

        if terminators:
            f.write("# Terminator segments:\n")
            for segment in terminators:
                f.write(f"TERMINATOR: {segment.index}\n")
            f.write("\n")

        if padding:
            f.write("# Padding segments:\n")
            for segment in padding:
                f.write(f"PADDING: {segment.index} SIZE: {len(segment.data)}\n")


def extract_text_bank(bank: addresses.TextBankInfo, output_base: Path,
                      modding: bool = False) -> bool:
    """
    Extract a text bank to output directory.

    Args:
        bank: TextBankInfo with addresses
        output_base: Base output directory
        modding: Enable modding mode (skip junk data, no metadata)

    Returns:
        True if successful
    """
    print(f"  Extracting: {bank.name}")

    # A missing or broken characterAvatars.h stops the whole extraction
    get_character_avatar_macros()

    output_path = output_base / bank.name
    output_path.mkdir(parents=True, exist_ok=True)

    try:
        segments = read_segments(bank)
        files_written = 0

        for segment in segments:
            path = output_path / f"text{segment.index:03d}.txt"

            if segment.is_terminator:
                continue

            if segment.is_padding:
                # The metadata file lists padding; modding mode has none
                if modding:
                    path.write_text("# PLACEHOLDER: Empty segment for index alignment\n", encoding='utf-8')
                    files_written += 1
                continue

            if modding and bank.name in addresses.JUNK_DATA_BANKS and segment.index == segments[-1].index:
                print(f"    Skipping junk data segment {segment.index}")
                continue

            write_segment(path, bank.name, segment, modding)
            files_written += 1

        if not modding:
            write_metadata(output_path / "_metadata.txt", bank, segments)

        print(f"    Extracted: {files_written} text files")
        return True

    except Exception as e:
        print(f"    Error: {e}")
        traceback.print_exc()
        return False


def extract_all(output_dir: Path = DEFAULT_OUTPUT_DIR, modding: bool = False) -> bool:
    """Extract all text banks. Returns True if every bank succeeds."""
    banks = addresses.get_all_text_banks()
    print(f"Found {len(banks)} text banks to extract")

    success = 0
    for bank in banks:
        if extract_text_bank(bank, output_dir, modding=modding):
            success += 1

    print(f"\nExtracted {success}/{len(banks)} text banks")
    return success == len(banks)


def extract_one(name: str, output_dir: Path = DEFAULT_OUTPUT_DIR,
                modding: bool = False) -> bool:
    """Extract a single text bank by name. Returns True on success."""
    bank = addresses.get_text_bank_by_name(name)

    if bank is None:
        print(f"Text bank not found: {name}")
        print("Available banks:")
        for b in addresses.get_all_text_banks():
            print(f"  - {b.name}")
        return False

    return extract_text_bank(bank, output_dir, modding=modding)


def list_banks():
    """List all available text banks."""
    banks = addresses.get_all_text_banks()

    if not banks:
        print("No text banks found in CSV file.")
        return

    print(f"Text banks ({len(banks)} total):")
    for i, bank in enumerate(banks):
        print(f"  {i+1:2d}. {bank.name:25s} game:{bank.game_index:02X} "
              f"Index: 0x{bank.index_start:08X}-0x{bank.index_end:08X} "
              f"Text: 0x{bank.text_start:08X}")


def main():
    parser = argparse.ArgumentParser(description="Extract text assets for HM64")
    parser.add_argument('command', choices=['extract_all', 'extract', 'list_banks'],
                        help='Command to run')
    parser.add_argument('name', nargs='?', help='Bank name (for extract command)')
    parser.add_argument('--output', '-o', type=str, default=str(DEFAULT_OUTPUT_DIR),
                        help='Output directory')
    parser.add_argument('--modding', action='store_true',
                        help='Enable modding mode: skip junk data, no metadata, human-readable output')
    parser.add_argument('--region', choices=REGIONS, default='us',
                        help='ROM region: selects the address CSV and default baserom (default: us)')
    parser.add_argument('--rom', type=str, default=None,
                        help='Override the ROM path (defaults to baserom.<region>.z64 at repo root)')

    args = parser.parse_args()
    output_dir = Path(args.output)

    addresses.set_region(args.region)
    rom.set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    ok = True
    if args.command == 'extract_all':
        ok = extract_all(output_dir, modding=args.modding)
    elif args.command == 'extract':
        if not args.name:
            print("Error: extract requires a bank name")
            list_banks()
            ok = False
        else:
            ok = extract_one(args.name, output_dir, modding=args.modding)
    elif args.command == 'list_banks':
        list_banks()

    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
