"""
Sprite Extractor for HM64 Build System.

Extracts sprite assets from ROM into an editable format that can be
reassembled during the build process.

Extracted format:
    assets/sprites/<subdir>/<name>/
        manifest.json       # Master manifest with all metadata
        textures/
            000.ci          # Raw CI texture data
            000.png         # Viewable PNG (for development)
            ...
        palettes/
            00.json         # Palette with readable colors
            00.pal          # Raw RGBA5551 binary
            ...
        animations/
            00.json         # Animation metadata
            ...

The assembler uses the .ci and .pal files. It reads a PNG or a palette JSON only if they're missing.

manifest.json (sprite_editor reads and writes it too: see Manifest in its src/model/sprite.rs):
    label, subdir, kind, type       as in the address CSV (see SpriteInfo in addresses.py)
    sprite_count                    textures, counting empty slots
    textures                        index, size, format and palette of each texture
    palettes                        color count and format of each palette
    sprite_to_palette               palette number of each texture
    palette_count, animation_count  how many of each were extracted

  To rebuild the same tables as the ROM (see format.py for the layout):
    spritesheet_index_count         entries in the spritesheet index
    palette_index_count             entries in the palette offset table
    palette_index, animation_index  the original offset tables. These are byte offsets, not palette
                                    or animation numbers: the assembler computes new ones, and
                                    uses these to tell which slots are empty or aliases
    asset_offsets                   the original assets index
    spritesheet_index_end_bytes     raw last entry of the spritesheet index
    palette_index_end_bytes         raw last entry of the palette offset table
    s2p_padding                     bytes after the sprite-to-palette section
    texture_end_padding             bytes after the last section

Usage:
    python -m libhm64.sprites.extractor extract_all
    python -m libhm64.sprites.extractor extract player
"""

import argparse
import itertools
import json
import traceback
from pathlib import Path
from typing import Dict, List

from ..common import rom
from ..common.binary import pack_u32_be
from ..common.paths import REGIONS, REPO_ROOT, baserom_path
from . import addresses, format
from .textures import extract_palette, extract_texture, palette_to_rgba_list, save_texture_png


# Default output directory
DEFAULT_OUTPUT_DIR = REPO_ROOT / "assets" / "sprites"

# Larger values in a palette offset table are stray bytes, not offsets
MAX_PALETTE_OFFSET = 0x100000
MAX_PALETTE_SIZE = 512


def palette_to_json(pal_data: bytes) -> Dict:
    """Convert palette bytes to JSON format."""
    color_list = [
        {
            'index': i,
            'hex': f'#{r:02X}{g:02X}{b:02X}',
            'alpha': a,
            'rgba': [r, g, b, a]
        }
        for i, (r, g, b, a) in enumerate(palette_to_rgba_list(pal_data))
    ]

    return {
        'color_count': len(color_list),
        'format': 'ci4' if len(color_list) <= 16 else 'ci8',
        'colors': color_list
    }


def _write_json(path: Path, data: Dict) -> None:
    with open(path, 'w') as f:
        json.dump(data, f, indent=2)


def _count_sprites(spritesheet_offsets: List[int], asset_offsets: List[int]) -> int:
    """Count the textures, without the 0s that some tables have at the end."""
    count = len(spritesheet_offsets) - 1
    while count > 0 and spritesheet_offsets[count] == 0:
        count -= 1

    # The sprite-to-palette section can have fewer entries than the spritesheet index
    s2p_size = asset_offsets[format.SECTIONS_END] - asset_offsets[format.SPRITE_TO_PALETTE]
    if s2p_size > format.S2P_HEADER_SIZE:
        count = min(count, s2p_size - format.S2P_HEADER_SIZE)

    return count


def _extract_palettes(palettes_base: int, palette_offsets: List[int], out_dir: Path) -> Dict[int, bytes]:
    """Write each palette as raw colors and as JSON. Returns the raw colors by palette number."""
    palettes = {}
    for pal_idx in range(len(palette_offsets) - 1):
        pal_data = extract_palette(palettes_base, palette_offsets, pal_idx)
        if not 0 < len(pal_data) <= MAX_PALETTE_SIZE:
            continue

        (out_dir / f'{pal_idx:02d}.pal').write_bytes(pal_data)
        _write_json(out_dir / f'{pal_idx:02d}.json', {**palette_to_json(pal_data), 'palette_index': pal_idx})
        palettes[pal_idx] = pal_data

    return palettes


def _extract_textures(addr_base: int, spritesheet_offsets: List[int], sprite_to_palette: List[int],
                      palettes: Dict[int, bytes], out_dir: Path) -> List[Dict]:
    """Write each texture as raw pixels and as an indexed PNG. Returns their manifest entries."""
    textures = []
    for sprite_idx, pal_idx in enumerate(sprite_to_palette):
        tex_data, width, height, tex_format = extract_texture(addr_base, spritesheet_offsets, sprite_idx)
        if len(tex_data) == 0 or width <= 0 or height <= 0:
            continue

        (out_dir / f'{sprite_idx:03d}.ci').write_bytes(tex_data)

        # Indexed, so sprite_editor can import it again
        if pal_idx in palettes:
            save_texture_png(tex_data, width, height, tex_format, palette_to_rgba_list(palettes[pal_idx]),
                             out_dir / f'{sprite_idx:03d}.png')

        textures.append({
            'index': sprite_idx,
            'width': width,
            'height': height,
            'format': tex_format,
            'palette_index': pal_idx
        })

    return textures


def _extract_animations(animations_base: int, animation_offsets: List[int], out_dir: Path) -> int:
    """Write each animation as JSON. Returns how many there are."""
    count = 0
    for anim_idx in range(len(animation_offsets) - 1):
        animation = format.read_animation(animations_base, animation_offsets, anim_idx)
        if animation:
            _write_json(out_dir / f'{anim_idx:02d}.json', {**animation, 'index': anim_idx})
            count += 1

    return count


def extract_sprite(info: addresses.SpriteInfo, output_base: Path) -> bool:
    """Extract a single sprite to the output directory."""
    print(f"  Extracting: {info.label} ({info.sprite_type})")

    out_dir = output_base / info.subdir / info.label
    for name in ('textures', 'palettes', 'animations'):
        (out_dir / name).mkdir(parents=True, exist_ok=True)

    try:
        addr_base = info.addr_base
        asset_offsets = format.get_asset_offsets(info.addr_index)
        spritesheet_index = format.get_spritesheet_index(info)
        spritesheet_offsets = format.get_spritesheet_offsets(info)
        palette_index = format.get_palette_offsets(addr_base, asset_offsets)
        animation_offsets = format.get_animation_offsets(addr_base, asset_offsets)

        palette_offsets = list(itertools.takewhile(lambda offset: offset <= MAX_PALETTE_OFFSET, palette_index))
        sprite_count = _count_sprites(spritesheet_offsets, asset_offsets)
        if sprite_count <= 0:
            raise ValueError("no textures")
        sprite_to_palette = format.get_sprite_to_palette_map(addr_base, asset_offsets, sprite_count)

        palettes = _extract_palettes(addr_base + asset_offsets[format.PALETTES], palette_offsets,
                                     out_dir / 'palettes')
        textures = _extract_textures(addr_base, spritesheet_offsets, sprite_to_palette, palettes,
                                     out_dir / 'textures')
        animation_count = _extract_animations(addr_base + asset_offsets[format.ANIMATIONS], animation_offsets,
                                              out_dir / 'animations')

        # What's left after the last palette number, and after the last section
        s2p_end = asset_offsets[format.SPRITE_TO_PALETTE] + format.S2P_HEADER_SIZE + sprite_count
        sections_end = asset_offsets[format.SECTIONS_END]
        s2p_padding = rom.read_bytes(addr_base + s2p_end, addr_base + sections_end)
        texture_end_padding = rom.read_bytes(addr_base + sections_end, info.addr_index)

        _write_json(out_dir / 'manifest.json', {
            'label': info.label,
            'subdir': info.subdir,
            'kind': info.kind,
            'type': info.sprite_type,
            'sprite_count': sprite_count,
            'spritesheet_index_count': len(spritesheet_index),
            'palette_count': len(palettes),
            'palette_index_count': len(palette_index),
            'animation_count': animation_count,
            'animation_index': animation_offsets,
            'palette_index': palette_offsets,
            'palette_index_end_bytes': list(pack_u32_be(palette_index[-1])),
            's2p_padding': list(s2p_padding),
            'texture_end_padding': list(texture_end_padding),
            'spritesheet_index_end_bytes': list(pack_u32_be(spritesheet_index[-1])),
            'textures': textures,
            'palettes': {
                pal_idx: {key: value for key, value in palette_to_json(pal_data).items() if key != 'colors'}
                for pal_idx, pal_data in palettes.items()
            },
            'sprite_to_palette': sprite_to_palette,
            'asset_offsets': asset_offsets
        })

        print(f"    Extracted: {len(textures)} textures, {len(palettes)} palettes, {animation_count} animations")
        return True

    except Exception as e:
        print(f"    Error: {e}")
        traceback.print_exc()
        return False


def extract_all(output_dir: Path = DEFAULT_OUTPUT_DIR):
    """Extract all sprites."""
    sprites = addresses.get_all_sprites()
    print(f"Found {len(sprites)} sprites to extract")

    success = 0
    for info in sprites:
        if extract_sprite(info, output_dir):
            success += 1

    print(f"\nExtracted {success}/{len(sprites)} sprites")


def extract_one(label: str, output_dir: Path = DEFAULT_OUTPUT_DIR):
    """Extract a single sprite by label."""
    info = addresses.get_sprite_by_label(label)

    if info is None:
        print(f"Sprite not found: {label}")
        return

    extract_sprite(info, output_dir)


def main():
    parser = argparse.ArgumentParser(description="Extract sprite assets for HM64")
    parser.add_argument('command', choices=['extract_all', 'extract'],
                        help='Command to run')
    parser.add_argument('label', nargs='?', help='Sprite label (for extract command)')
    parser.add_argument('--output', '-o', type=str, default=str(DEFAULT_OUTPUT_DIR),
                        help='Output directory')
    parser.add_argument('--region', choices=REGIONS, default='us',
                        help='ROM region: selects the address CSV and default baserom (default: us)')
    parser.add_argument('--rom', type=str, default=None,
                        help='Override the ROM path (defaults to baserom.<region>.z64 at repo root)')

    args = parser.parse_args()
    output_dir = Path(args.output)

    addresses.set_region(args.region)
    rom.set_rom_path(Path(args.rom) if args.rom else baserom_path(args.region))

    if args.command == 'extract_all':
        extract_all(output_dir)
    elif args.command == 'extract':
        if not args.label:
            print("Error: extract requires a sprite label")
        else:
            extract_one(args.label, output_dir)


if __name__ == '__main__':
    main()
