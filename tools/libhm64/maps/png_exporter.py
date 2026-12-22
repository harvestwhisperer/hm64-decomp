"""
Map texture PNG exporter for HM64.

Exports map tile textures and core object textures to PNG files for viewing.
"""

import argparse
from pathlib import Path
from typing import List, Tuple

from ..common.paths import REGIONS, REPO_ROOT, baserom_path
from ..common.rom import read_bytes, read_s16_le, read_u8, read_u32_be, set_rom_path
from ..common.textures import write_texture_png
from .addresses import (
    get_all_map_addresses,
    get_map_area_path,
    is_placeholder_map,
    set_region,
)

# Default paths
DEFAULT_OUTPUT_DIR = REPO_ROOT / "assets" / "maps"


# A map starts with 12 offsets to its assets (0 = not present). These are the entries used here.
ASSET_OFFSET_COUNT = 12
TILE_TEXTURES = 5
TILE_PALETTES = 6
CORE_OBJECT_TEXTURES = 7
CORE_OBJECT_PALETTES = 8


def _read_asset_offsets(map_start: int) -> List[int]:
    """Read the offsets of a map's assets, relative to the start of the map."""
    return [read_u32_be(map_start + i * 4) for i in range(ASSET_OFFSET_COUNT)]


def _read_offset_table(table_start: int) -> List[int]:
    """
    Read the offset table in front of a group of textures or palettes.

    Offsets are relative to the table. The data follows the table directly, so the first
    offset is also the table's size. The last offset is the end of the last entry.
    """
    count = read_u32_be(table_start) // 4
    offsets = [read_u32_be(table_start + i * 4) for i in range(count)]
    # Some tables have 0 padding at the end
    while len(offsets) > 1 and offsets[-1] == 0:
        offsets.pop()
    return offsets


def _get_texture_width_and_height(texture_start: int) -> Tuple[int, int]:
    """Get texture width and height from header."""
    return (read_s16_le(texture_start + 4), read_s16_le(texture_start + 6))


def _get_texture_type(texture_start: int) -> str:
    """Get texture type (ci4 or ci8) from header flags."""
    return 'ci4' if read_u8(texture_start + 3) == 16 else 'ci8'


def _get_texture_data(texture_start: int, texture_end: int) -> bytes:
    """Get raw texture data (skipping 8-byte header)."""
    return read_bytes(texture_start + 8, texture_end)


def _get_palette_data(palette_start: int, palette_end: int) -> bytes:
    """Get raw palette data (skipping 4-byte header, max 255 colors)."""
    palette_bytes = read_bytes(palette_start + 4, palette_end)
    # Slice to 255 u16 entries to handle palettes with bad data
    return palette_bytes[:510]


def _write_textures(output_dir: Path, textures: int, palettes: int,
                    folder: str, prefix: str, description: str) -> None:
    """
    Write one kind of texture for all maps to {area}/{variant}/{folder}/{prefix}-{i}.png.

    Args:
        output_dir: Root of the maps folder
        textures: Which asset offset holds the textures
        palettes: Which asset offset holds their palettes
        folder: Name of the folder to write in each map's folder
        prefix: Start of each file name
        description: What to call these textures in the progress messages
    """
    output_dir = Path(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    rows = get_all_map_addresses()
    for idx, row in enumerate(rows):
        if is_placeholder_map(idx, rows):
            continue

        map_start = int(row[0], 16)
        map_name = row[1]
        asset_offsets = _read_asset_offsets(map_start)

        if asset_offsets[textures] == 0:
            continue

        textures_start = map_start + asset_offsets[textures]
        palettes_start = map_start + asset_offsets[palettes]
        texture_offsets = _read_offset_table(textures_start)
        palette_offsets = _read_offset_table(palettes_start)

        map_dir = output_dir / get_map_area_path(map_name) / folder
        map_dir.mkdir(parents=True, exist_ok=True)

        # The last offset is an end address, not another texture
        for i in range(len(texture_offsets) - 1):
            texture_start = textures_start + texture_offsets[i]
            texture_end = textures_start + texture_offsets[i + 1]
            palette_start = palettes_start + palette_offsets[i]
            palette_end = palettes_start + palette_offsets[i + 1]

            width, height = _get_texture_width_and_height(texture_start)
            write_texture_png(
                _get_texture_data(texture_start, texture_end),
                _get_palette_data(palette_start, palette_end),
                width, height, _get_texture_type(texture_start),
                map_dir / f"{prefix}-{i}.png",
            )

        print(f"Wrote {description} textures for {map_name}")


def write_tile_textures(output_dir: Path = DEFAULT_OUTPUT_DIR) -> None:
    """Write all tile textures for all maps to PNG files."""
    _write_textures(output_dir, TILE_TEXTURES, TILE_PALETTES, "tiles", "tile", "tile")


def write_core_object_textures(output_dir: Path = DEFAULT_OUTPUT_DIR) -> None:
    """Write all core object textures for all maps to PNG files."""
    _write_textures(output_dir, CORE_OBJECT_TEXTURES, CORE_OBJECT_PALETTES,
                    "core_map_objects", "map_object", "core object")


def write_all_textures(output_dir: Path = DEFAULT_OUTPUT_DIR) -> None:
    """Write all tile and core object textures for all maps."""
    write_tile_textures(output_dir)
    write_core_object_textures(output_dir)


def main():
    parser = argparse.ArgumentParser(description="HM64 Map Texture PNG Exporter")
    parser.add_argument(
        "command",
        choices=["tiles", "core_objects", "all"],
        help="What to export: tiles, core_objects, or all"
    )
    parser.add_argument(
        "--output-dir", type=str, default=str(DEFAULT_OUTPUT_DIR),
        help="Output directory for PNG files"
    )
    parser.add_argument(
        "--region", choices=REGIONS, default="us",
        help="ROM region: selects the address CSV and default baserom (default: us)"
    )
    parser.add_argument(
        "--rom", type=str, default=None,
        help="Override the ROM path (defaults to baserom.<region>.z64 at repo root)"
    )

    args = parser.parse_args()
    output_dir = Path(args.output_dir)

    set_region(args.region)
    set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    if args.command == "tiles":
        write_tile_textures(output_dir)
    elif args.command == "core_objects":
        write_core_object_textures(output_dir)
    elif args.command == "all":
        write_all_textures(output_dir)


if __name__ == "__main__":
    main()
