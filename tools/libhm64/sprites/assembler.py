"""
Sprite Assembler for HM64 Build System.

Rebuilds sprite binary files from extracted/modified assets.
Used during the build process to convert edited sprites back to game format.

Input:  assets/sprites/<subdir>/<name>/manifest.json + textures/ + palettes/
Output: build/assets/sprites/<subdir>/<name>/*.bin

    <name>Texture.bin           all the sections
    <name>AssetsIndex.bin       where each section starts
    <name>SpritesheetIndex.bin  where each texture starts (type-1 only)

See format.py for the binary format and extractor.py for the fields of the manifest.

Usage:
    python -m libhm64.sprites.assembler assemble <input_dir> <output_dir>
    python -m libhm64.sprites.assembler assemble_all <assets_dir> <build_dir>
"""

import argparse
import json
import sys
import traceback
from pathlib import Path
from typing import Dict, List, Optional

from ..common import colors
from ..common.binary import align_to, pack_u16_be, pack_u32_be
from .format import (
    ASSETS_INDEX_COUNT, MAGIC, has_embedded_index, pack_animation, pack_palette, pack_texture,
)
from .textures import load_texture_png


def load_texture(sprite_dir: Path, tex_info: Dict) -> bytes:
    """Load and pack a texture from its .ci file, or from its PNG if there is none."""
    ci_path = sprite_dir / 'textures' / f"{tex_info['index']:03d}.ci"
    png_path = ci_path.with_suffix('.png')

    if ci_path.exists():
        return pack_texture(ci_path.read_bytes(), tex_info['width'], tex_info['height'], tex_info['format'])
    if png_path.exists():
        return pack_texture(*load_texture_png(png_path))
    return b''


def load_palette(sprite_dir: Path, manifest: Dict, pal_idx: int) -> bytes:
    """Load and pack a palette from its .pal file, or from its JSON if there is none."""
    pal_path = sprite_dir / 'palettes' / f'{pal_idx:02d}.pal'
    json_path = pal_path.with_suffix('.json')

    if pal_path.exists():
        pal_info = manifest.get('palettes', {}).get(str(pal_idx), {})
        return pack_palette(pal_path.read_bytes(), pal_info.get('format', 'ci8'))
    if json_path.exists():
        data = _load_json(json_path)
        color_data = b''.join(pack_u16_be(colors.rgba_to_rgba5551(*color['rgba'])) for color in data['colors'])
        return pack_palette(color_data, data.get('format', 'ci8'))
    return b''


def _load_json(path: Path) -> Dict:
    with open(path) as f:
        return json.load(f)


def _pack_table(offsets: List[int], count: Optional[int] = None, end_bytes: Optional[List[int]] = None) -> bytes:
    """
    Pack an offset table.

    Args:
        offsets: The offsets
        count: Number of entries to write, with 0s after the last offset (default: no 0s)
        end_bytes: Raw bytes to write in place of the last entry
    """
    if count is None:
        count = len(offsets)
    table = b''.join(pack_u32_be(offset) for offset in offsets[:count])
    table += bytes(count * 4 - len(table))
    if end_bytes:
        table = table[:-4] + bytes(end_bytes)
    return table


def build_palette_section(manifest: Dict, sprite_dir: Path) -> bytes:
    """Build the palette offset table and palettes."""
    original_offsets = manifest.get('palette_index')
    palette_data = bytearray()

    if original_offsets:
        count = manifest.get('palette_index_count', len(original_offsets))
        table_size = count * 4
        new_offsets = {}

        for pal_idx, (offset, next_offset) in enumerate(zip(original_offsets, original_offsets[1:])):
            new_offsets[offset] = table_size + len(palette_data)
            if next_offset != 0 and offset != next_offset:
                palette_data.extend(load_palette(sprite_dir, manifest, pal_idx))

        end_offset = table_size + len(palette_data)
        new_offsets[original_offsets[-1]] = end_offset
        new_offsets[0] = 0

        # original_offsets leaves out a last entry that isn't an offset: end_bytes has it
        end_bytes = manifest.get('palette_index_end_bytes') if len(original_offsets) < count else None
        table = _pack_table([new_offsets[offset] for offset in original_offsets], count, end_bytes)
    else:
        palette_count = max(manifest.get('sprite_to_palette', []), default=-1) + 1
        table_size = (palette_count + 1) * 4
        offsets = [table_size]

        for pal_idx in range(palette_count):
            palette_data.extend(load_palette(sprite_dir, manifest, pal_idx))
            offsets.append(table_size + len(palette_data))

        table = _pack_table(offsets)

    return table + palette_data


def build_animation_section(manifest: Dict, sprite_dir: Path) -> bytes:
    """Build the animation offset table and animations."""
    original_offsets = manifest.get('animation_index')
    anim_dir = sprite_dir / 'animations'
    animation_data = bytearray()

    if original_offsets:
        table_size = len(original_offsets) * 4
        new_offsets = {}

        for anim_idx, offset in enumerate(original_offsets[:-1]):
            anim_file = anim_dir / f'{anim_idx:02d}.json'
            if offset not in new_offsets and anim_file.exists():
                new_offsets[offset] = table_size + len(animation_data)
                animation_data.extend(pack_animation(_load_json(anim_file)))

        end_offset = table_size + len(animation_data)
        new_offsets[original_offsets[-1]] = end_offset
        table = _pack_table([new_offsets.get(offset, end_offset) for offset in original_offsets])
    else:
        anim_files = sorted(anim_dir.glob('*.json'))
        table_size = (len(anim_files) + 1) * 4
        offsets = [table_size]

        for anim_file in anim_files:
            animation_data.extend(pack_animation(_load_json(anim_file)))
            offsets.append(table_size + len(animation_data))

        table = _pack_table(offsets)

    return table + animation_data


def build_s2p_section(manifest: Dict) -> bytes:
    """Build sprite-to-palette mapping section."""
    s2p_data = MAGIC + b'\x00' + bytes(manifest.get('sprite_to_palette', []))

    if manifest.get('s2p_padding'):
        return s2p_data + bytes(manifest['s2p_padding'])

    asset_offsets = manifest.get('asset_offsets', [])
    if len(asset_offsets) >= 5 and asset_offsets[3] > 0:
        return s2p_data.ljust(asset_offsets[4] - asset_offsets[3], b'\xff')

    return align_to(s2p_data, 4, pad_byte=0xFF)


def build_sprite_binary(manifest: Dict, sprite_dir: Path) -> Dict[str, bytes]:
    """Build a sprite's binaries. Returns the data of each one by the end of its file name."""
    sprite_count = manifest['sprite_count']
    is_type1 = manifest.get('type', 'type-1') == 'type-1'

    # Textures. Offsets are relative to the first one.
    textures_info = {texture['index']: texture for texture in manifest['textures']}
    texture_data = bytearray()
    texture_offsets = [0]
    for sprite_idx in range(sprite_count):
        if sprite_idx in textures_info:
            texture_data.extend(load_texture(sprite_dir, textures_info[sprite_idx]))
        texture_offsets.append(len(texture_data))

    index_count = manifest.get('spritesheet_index_count', sprite_count + 1)
    index_end_bytes = manifest.get('spritesheet_index_end_bytes')

    texture_binary = bytearray()
    if has_embedded_index('type-1' if is_type1 else 'type-2', manifest.get('label', '')):
        texture_binary.extend(_pack_table(
            [index_count * 4 + offset for offset in texture_offsets], index_count,
            None if is_type1 else index_end_bytes,
        ))
    texture_binary.extend(texture_data)

    # The other sections
    section_offsets = [0, len(texture_binary)]
    texture_binary.extend(build_palette_section(manifest, sprite_dir))

    section_offsets.append(len(texture_binary))
    texture_binary.extend(build_animation_section(manifest, sprite_dir))
    if len(texture_binary) % 8 == 4:
        texture_binary.extend(b'\xff' * 4)

    section_offsets.append(len(texture_binary))
    texture_binary.extend(build_s2p_section(manifest))

    section_offsets.append(len(texture_binary))
    texture_binary.extend(bytes(manifest.get('texture_end_padding', [])))

    binaries = {
        'Texture': bytes(texture_binary),
        'AssetsIndex': _pack_table(section_offsets, ASSETS_INDEX_COUNT),
    }
    if is_type1:
        binaries['SpritesheetIndex'] = align_to(_pack_table(texture_offsets, index_count, index_end_bytes), 16)
    return binaries


def assemble_sprite(input_dir: Path, output_dir: Path) -> bool:
    """Assemble sprite binaries from extracted assets."""
    manifest_path = input_dir / 'manifest.json'

    if not manifest_path.exists():
        print(f"Error: manifest.json not found in {input_dir}")
        return False

    manifest = _load_json(manifest_path)
    sprite_type = manifest.get('type', 'type-1')
    label = manifest.get('label', input_dir.name)

    print(f"Assembling: {label} ({sprite_type})")

    try:
        binaries = build_sprite_binary(manifest, input_dir)

        output_dir.mkdir(parents=True, exist_ok=True)

        total_bytes = 0
        for name, data in binaries.items():
            output_file = output_dir / f"{label}{name}.bin"
            output_file.write_bytes(data)
            print(f"  {output_file.name}: {len(data)} bytes")
            total_bytes += len(data)

        print(f"  Total: {total_bytes} bytes in {len(binaries)} files")
        return True

    except Exception as e:
        print(f"  Error: {e}")
        traceback.print_exc()
        return False


def assemble_all_sprites(assets_dir: Path, build_dir: Path) -> bool:
    """Assemble all sprites found in assets directory."""
    manifests = list(assets_dir.rglob('manifest.json'))

    if not manifests:
        print(f"No sprites found in {assets_dir}")
        return True

    print(f"Found {len(manifests)} sprites to assemble")

    success_count = 0
    fail_count = 0

    for manifest_path in sorted(manifests):
        sprite_dir = manifest_path.parent
        rel_path = sprite_dir.relative_to(assets_dir)
        output_dir = build_dir / rel_path

        if assemble_sprite(sprite_dir, output_dir):
            success_count += 1
        else:
            fail_count += 1

    print(f"\nAssembled {success_count} sprites, {fail_count} failures")
    return fail_count == 0


def main():
    parser = argparse.ArgumentParser(description="Assemble sprite binaries from assets")
    subparsers = parser.add_subparsers(dest='command')

    single_parser = subparsers.add_parser('assemble', help='Assemble a single sprite')
    single_parser.add_argument('input_dir', type=Path, help='Input sprite directory')
    single_parser.add_argument('output_dir', type=Path, help='Output directory')

    all_parser = subparsers.add_parser('assemble_all', help='Assemble all sprites')
    all_parser.add_argument('assets_dir', type=Path, help='Root assets/sprites directory')
    all_parser.add_argument('build_dir', type=Path, help='Root build directory')

    args = parser.parse_args()

    if args.command == 'assemble_all':
        success = assemble_all_sprites(args.assets_dir, args.build_dir)
    elif args.command == 'assemble':
        success = assemble_sprite(args.input_dir, args.output_dir)
    else:
        parser.print_help()
        sys.exit(1)

    sys.exit(0 if success else 1)


if __name__ == '__main__':
    main()
