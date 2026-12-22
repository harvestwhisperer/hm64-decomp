"""
HM64 Font PNG Exporter

Generates viewable PNG images of font sheets and individual characters.
This is useful for inspecting font textures in a human-readable format.

The font format is CI2 (2-bit color indexed), unpacked like unpackFontCI2Data in
src/system/message.c.
"""

import argparse
import struct
from pathlib import Path
from PIL import Image
from typing import List, Tuple

from ..common.colors import rgba5551_to_rgba_normalized
from ..common.paths import REGIONS, REPO_ROOT, baserom_path
from ..common.rom import set_rom_path
from .extractor import (
    BYTES_PER_CHARACTER, CHARACTER_HEIGHT, CHARACTER_WIDTH,
    read_font_palette, read_font_texture, set_region,
)

# A character uses 2 bits per pixel, so only 4 of a palette's 16 colors
COLORS_PER_PALETTE = 4

# Character mappings from message.h
CHAR_NAMES = {
    0xA1: 'A', 0xA2: 'B', 0xA3: 'C', 0xA4: 'D', 0xA5: 'E',
    0xA6: 'F', 0xA7: 'G', 0xA8: 'H', 0xA9: 'I', 0xAA: 'J',
    0xAB: 'K', 0xAC: 'L', 0xAD: 'M', 0xAE: 'N', 0xAF: 'O',
    0xB0: 'P', 0xB1: 'Q', 0xB2: 'R', 0xB3: 'S', 0xB4: 'T',
    0xB5: 'U', 0xB6: 'V', 0xB7: 'W', 0xB8: 'X', 0xB9: 'Y',
    0xBA: 'Z',
    0xBB: 'a', 0xBC: 'b', 0xBD: 'c', 0xBE: 'd', 0xBF: 'e',
    0xC0: 'f', 0xC1: 'g', 0xC2: 'h', 0xC3: 'i', 0xC4: 'j',
    0xC5: 'k', 0xC6: 'l', 0xC7: 'm', 0xC8: 'n', 0xC9: 'o',
    0xCA: 'p', 0xCB: 'q', 0xCC: 'r', 0xCD: 's', 0xCE: 't',
    0xCF: 'u', 0xD0: 'v', 0xD1: 'w', 0xD2: 'x', 0xD3: 'y',
    0xD4: 'z',
    0xD5: '1', 0xD6: '2', 0xD7: '3', 0xD8: '4', 0xD9: '5',
    0xDA: '6', 0xDB: '7', 0xDC: '8', 0xDD: '9', 0xDE: '0',
    0xDF: 'question', 0xE0: 'exclamation', 0xE1: 'dash',
    0xE2: 'tilde', 0xE3: 'period', 0xE4: 'comma', 0xE5: 'dot',
    0xE6: 'slash', 0xE7: 'star1', 0xE8: 'star2', 0xE9: 'ampersand',
    0xEA: 'heart1', 0xEB: 'heart2', 0xEC: 'drop', 0xED: 'paw',
    0xEE: 'space',
}

# Default paths
DEFAULT_OUTPUT_DIR = REPO_ROOT / "assets" / "font" / "sprites"


def get_palette(palette_index: int) -> List[Tuple[int, int, int, int]]:
    """
    Get a font palette (1, 2, or 3) as RGBA8888 colors.

    Args:
        palette_index: Palette number (1, 2, or 3)

    Returns:
        List of 4 RGBA tuples
    """
    # FIXME: the palette starts with a 4-byte header (see PALETTE_HEADER_SIZE in extractor.py)
    # that isn't skipped here, so the first two colors are wrong.
    colors = struct.unpack_from(f'>{COLORS_PER_PALETTE}H', read_font_palette(palette_index))
    return [rgba5551_to_rgba_normalized(color) for color in colors]


def unpack_character(character_index: int, font_data: bytes) -> List[int]:
    """
    Unpack a character's pixels.

    Each row is a little-endian u32 that holds 2 bits per pixel, from the top bits down.
    The last 4 bits of each row are unused.

    Args:
        character_index: Character index in the font
        font_data: Raw font texture data from ROM

    Returns:
        Palette indices (0-3) of the 14x14 pixels, row by row
    """
    rows = struct.unpack_from(f'<{CHARACTER_HEIGHT}I', font_data, character_index * BYTES_PER_CHARACTER)
    return [(row >> (30 - 2 * x)) & 3 for row in rows for x in range(CHARACTER_WIDTH)]


def create_character_image(character_index: int, palette_index: int, font_data: bytes) -> Image.Image:
    """
    Create a PIL Image for a character using the specified palette.

    Args:
        character_index: Character index in the font
        palette_index: Palette number (1, 2, or 3)
        font_data: Raw font texture data from ROM

    Returns:
        PIL Image (RGBA, 14x14)
    """
    palette = get_palette(palette_index)

    img = Image.new('RGBA', (CHARACTER_WIDTH, CHARACTER_HEIGHT))
    img.putdata([palette[pixel] for pixel in unpack_character(character_index, font_data)])
    return img


def create_font_sheet(palette_index: int, chars_per_row: int = 16) -> Image.Image:
    """
    Create a sprite sheet of all font characters.

    Args:
        palette_index: Palette number (1, 2, or 3)
        chars_per_row: Number of characters per row in the sheet

    Returns:
        PIL Image containing all characters
    """
    # Load font data from ROM
    font_data = read_font_texture()

    # Calculate number of characters
    num_characters = len(font_data) // BYTES_PER_CHARACTER

    # Calculate sheet dimensions
    num_rows = (num_characters + chars_per_row - 1) // chars_per_row
    sheet_width = chars_per_row * CHARACTER_WIDTH
    sheet_height = num_rows * CHARACTER_HEIGHT

    # Create the sheet
    sheet = Image.new('RGBA', (sheet_width, sheet_height), (0, 0, 0, 0))

    for char_idx in range(num_characters):
        row = char_idx // chars_per_row
        col = char_idx % chars_per_row

        char_img = create_character_image(char_idx, palette_index, font_data)
        sheet.paste(char_img, (col * CHARACTER_WIDTH, row * CHARACTER_HEIGHT))

    return sheet


def write_all_characters(output_dir: Path, palette_index: int = 1):
    """
    Extract all font characters to individual PNG files.

    Args:
        output_dir: Directory to save character PNGs
        palette_index: Palette number (1, 2, or 3)
    """
    output_dir = Path(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    # Load font data from ROM
    font_data = read_font_texture()
    num_characters = len(font_data) // BYTES_PER_CHARACTER

    print(f"Extracting {num_characters} characters to {output_dir}...")

    for char_idx in range(num_characters):
        char_img = create_character_image(char_idx, palette_index, font_data)

        # Use character name if available, otherwise use index
        if char_idx in CHAR_NAMES:
            filename = f"char_{char_idx:03d}_{CHAR_NAMES[char_idx]}.png"
        else:
            filename = f"char_{char_idx:03d}.png"

        char_img.save(output_dir / filename)

    print(f"Done! Characters saved to {output_dir}")


def write_font_sheet(output_path: Path, palette_index: int = 1, chars_per_row: int = 16):
    """
    Create and save a font sprite sheet.

    Args:
        output_path: Path to save the PNG file
        palette_index: Palette number (1, 2, or 3)
        chars_per_row: Number of characters per row in the sheet
    """
    output_path = Path(output_path)
    output_path.parent.mkdir(parents=True, exist_ok=True)

    sheet = create_font_sheet(palette_index, chars_per_row)
    sheet.save(output_path)
    print(f"Font sheet saved to {output_path}")


def write_all_palettes(output_dir: Path):
    """
    Write font sheets for all three palettes.

    Args:
        output_dir: Directory to save the font sheets
    """
    output_dir = Path(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    print(f"Generating font sheets for all palettes...")
    for palette_idx in range(1, 4):
        output_path = output_dir / f"font_sheet_palette{palette_idx}.png"
        write_font_sheet(output_path, palette_idx)

    print(f"Done! Font sheets saved to {output_dir}")


def main():
    """Command-line interface for font PNG export."""
    parser = argparse.ArgumentParser(
        description="Generate viewable PNG images of HM64 font sheets and characters"
    )

    parser.add_argument(
        "command",
        choices=["extract_all", "extract_sheet", "extract_all_palettes"],
        help="Command to execute"
    )

    parser.add_argument(
        "--palette",
        type=int,
        default=1,
        choices=[1, 2, 3],
        help="Palette to use (1, 2, or 3)"
    )

    parser.add_argument(
        "--output",
        type=str,
        default=None,
        help="Output path or directory"
    )

    parser.add_argument(
        "--chars-per-row",
        type=int,
        default=16,
        help="Characters per row in sprite sheet"
    )

    parser.add_argument(
        "--region",
        choices=REGIONS,
        default='us',
        help="ROM region: selects the font addresses and default baserom (default: us)"
    )

    parser.add_argument(
        "--rom",
        type=str,
        default=None,
        help="Override the ROM path (defaults to baserom.<region>.z64 at repo root)"
    )

    args = parser.parse_args()

    set_region(args.region)
    set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    # Execute command
    if args.command == "extract_all":
        output_dir = Path(args.output) if args.output else DEFAULT_OUTPUT_DIR
        write_all_characters(output_dir, args.palette)

    elif args.command == "extract_sheet":
        if args.output:
            output_path = Path(args.output)
        else:
            output_path = DEFAULT_OUTPUT_DIR / f"font_sheet_palette{args.palette}.png"
        write_font_sheet(output_path, args.palette, args.chars_per_row)

    elif args.command == "extract_all_palettes":
        output_dir = Path(args.output) if args.output else DEFAULT_OUTPUT_DIR
        write_all_palettes(output_dir)


if __name__ == "__main__":
    main()
