"""
HM64 Font Asset Extractor

Extracts font texture and palette data directly from ROM to editable formats:
- fontTexture.ci2: Raw CI2 packed character data (44800 bytes, 700 characters)
- fontPaletteN.pal: Raw RGBA5551 color data (32 bytes, 16 colors)
"""

import argparse
from pathlib import Path

from ..common.paths import REGIONS, REPO_ROOT, baserom_path, check_region
from ..common.rom import set_rom_path, read_bytes

FONT_ROM_RANGES = {
    'us': {
        'texture':  (0xE08870, 0xE13770),
        'palette1': (0xE13770, 0xE137A0),
        'palette2': (0xE137A0, 0xE137D0),
        'palette3': (0xE137D0, 0xE13800),
    },
    'jp': {
        'texture':  (0xE18930, 0xE23830),
        'palette1': (0xE23830, 0xE23860),
        'palette2': (0xE23860, 0xE23890),
        'palette3': (0xE23890, 0xE238C0),
    },
}

# Selected region (set via set_region); defaults to US.
_ranges = FONT_ROM_RANGES['us']


def set_region(region: str) -> None:
    """Select the font ROM address set for the given region ('us' or 'jp')."""
    global _ranges
    _ranges = FONT_ROM_RANGES[check_region(region)]


# Font parameters
BYTES_PER_CHARACTER = 0x40  # 64 bytes
CHARACTER_WIDTH = 14
CHARACTER_HEIGHT = 14
PALETTE_HEADER_SIZE = 4  # "46d" magic + color count byte
PALETTE_COLOR_COUNT = 16
PALETTE_COLOR_DATA_SIZE = PALETTE_COLOR_COUNT * 2  # 32 bytes

# Default paths
DEFAULT_OUTPUT_DIR = REPO_ROOT / "assets" / "font"


def read_font_texture() -> bytes:
    """Read the font texture (all characters, CI2) from ROM."""
    return read_bytes(*_ranges['texture'])


def read_font_palette(palette_index: int) -> bytes:
    """Read a font palette (1, 2, or 3) from ROM, with its header and padding."""
    return read_bytes(*_ranges[f'palette{palette_index}'])


def extract_font_texture(output_path: Path):
    """Extract font texture from ROM to raw CI2 file."""
    output_path.write_bytes(read_font_texture())


def extract_font_palette(output_path: Path, palette_index: int):
    """Extract font palette from ROM to raw .pal file."""
    data = read_font_palette(palette_index)

    # Palette format in ROM:
    # - 4 bytes: header ("46d" magic + color count 0x10)
    # - 32 bytes: 16 colors x 2 bytes RGBA5551
    # - 12 bytes: alignment padding to 16-byte boundary

    color_data = data[PALETTE_HEADER_SIZE:PALETTE_HEADER_SIZE + PALETTE_COLOR_DATA_SIZE]
    output_path.write_bytes(color_data)


def extract_all(output_dir: Path = DEFAULT_OUTPUT_DIR):
    """Extract all font assets from ROM."""
    output_dir = Path(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    # Extract texture
    texture_ci2 = output_dir / "fontTexture.ci2"
    print(f"Extracting fontTexture from ROM -> {texture_ci2.name}")
    extract_font_texture(texture_ci2)

    # Extract palettes
    for i in range(1, 4):
        palette_pal = output_dir / f"fontPalette{i}.pal"
        print(f"Extracting fontPalette{i} from ROM -> {palette_pal.name}")
        extract_font_palette(palette_pal, i)


def main():
    parser = argparse.ArgumentParser(description="HM64 Font Asset Extractor")
    parser.add_argument("--output-dir", type=str, default=str(DEFAULT_OUTPUT_DIR),
                        help="Output directory for extracted assets")
    parser.add_argument("--region", choices=REGIONS, default='us',
                        help="ROM region: selects the font addresses and default baserom (default: us)")
    parser.add_argument("--rom", type=str, default=None,
                        help="Override the ROM path (defaults to baserom.<region>.z64 at repo root)")

    args = parser.parse_args()

    set_region(args.region)
    set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    extract_all(Path(args.output_dir))


if __name__ == "__main__":
    main()
