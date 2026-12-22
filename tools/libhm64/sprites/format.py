"""
Binary format of the sprite assets: the layout, and the code to read and pack its parts.

A sprite asset has these sections, back to back:

    textures            an 8-byte header, then CI4/CI8 pixels, for each texture
    palettes            offset table, then a 4-byte header, RGBA5551 colors, and PALETTE_END each
    animations          offset table, then the frames of each animation (see read_animation)
    sprite-to-palette   4-byte header, then one palette number (u8) per texture

The game finds them with two tables:

    assets index        8 x u32: where each section starts, then where the last one ends, then 0s
    spritesheet index   u32 offsets of the textures

The two sprite types differ only in where the spritesheet index is:

    type-1  in its own ROM segment, with offsets relative to the first texture
    type-2  at the start of the asset, in front of the textures, with offsets relative to the asset

festivalFlowers is type-1, but has a second spritesheet index at the start of the asset like
a type-2 sprite (see has_embedded_index).

An offset table has one more entry than it has items, so each item ends where the next one
starts. Two equal offsets in a row mean an empty slot or, for an animation, an alias of the next
one. Tables can have 0s or stray bytes after the last offset.

Tables are big-endian. Texture headers and animations are little-endian.
"""

import struct
from typing import Any, Dict, List

from ..common import rom
from ..common.binary import pack_s16_le, pack_u16_le
from .addresses import SpriteInfo

# Every header starts with this. The 4th byte is a flag in texture and palette headers.
MAGIC = b'46d'
FLAG_CI8 = 0x00
FLAG_CI4 = 0x10

TEXTURE_HEADER_SIZE = 8     # magic, flag, width (s16), height (s16)
PALETTE_HEADER_SIZE = 4     # magic, flag
PALETTE_END = b'\xff' * 4
S2P_HEADER_SIZE = 4         # magic, 0

# Entries of the assets index
ASSETS_INDEX_COUNT = 8
SPRITESHEET = 0
PALETTES = 1
ANIMATIONS = 2
SPRITE_TO_PALETTE = 3
SECTIONS_END = 4

MAX_PALETTES = 256
MAX_TEXTURES = 1024


def has_embedded_index(sprite_type: str, label: str) -> bool:
    """Whether the asset starts with a spritesheet index."""
    return sprite_type == 'type-2' or label == 'festivalFlowers'


# =============================================================================
# Tables
# =============================================================================

def _read_u32_table(start: int, count: int) -> List[int]:
    return [rom.read_u32_be(start + i * 4) for i in range(count)]


def _read_sized_table(start: int, max_count: int, name: str) -> List[int]:
    """Read a table whose items follow it directly, so its first offset is also its size."""
    size = rom.read_u32_be(start)
    if size == 0 or size % 4 != 0 or size > max_count * 4:
        raise ValueError(f"no {name} table at ROM address {start:#x}")
    return _read_u32_table(start, size // 4)


def get_asset_offsets(addr_index: int) -> List[int]:
    """Read the assets index."""
    return _read_u32_table(addr_index, ASSETS_INDEX_COUNT)


def get_spritesheet_index(info: SpriteInfo) -> List[int]:
    """Read the spritesheet index as it is in the ROM."""
    if info.is_type1:
        count = (info.spritesheet_index_end - info.spritesheet_index_base) // 4
        return _read_u32_table(info.spritesheet_index_base, count)
    return _read_sized_table(info.addr_base, MAX_TEXTURES, 'spritesheet')


def get_spritesheet_offsets(info: SpriteInfo) -> List[int]:
    """Get the texture offsets of a sprite, relative to the start of the asset."""
    offsets = get_spritesheet_index(info)

    # A type-1 index is relative to the first texture, which has the embedded index in front of it
    if info.is_type1 and has_embedded_index(info.sprite_type, info.label):
        embedded_index_size = len(offsets) * 4
        used = len(offsets)
        while used > 0 and offsets[used - 1] == 0:
            used -= 1
        offsets = [offset + embedded_index_size for offset in offsets[:used]] + offsets[used:]

    return offsets


def get_palette_offsets(addr_base: int, asset_offsets: List[int]) -> List[int]:
    """Read the palette offset table. The last entry of some tables isn't an offset."""
    return _read_sized_table(addr_base + asset_offsets[PALETTES], MAX_PALETTES, 'palette')


def get_animation_offsets(addr_base: int, asset_offsets: List[int]) -> List[int]:
    """Read the animation offset table."""
    start = addr_base + asset_offsets[ANIMATIONS]
    return _read_u32_table(start, rom.read_u32_be(start) // 4)


def get_sprite_to_palette_map(addr_base: int, asset_offsets: List[int], sprite_count: int) -> List[int]:
    """Read the palette number of each texture."""
    start = addr_base + asset_offsets[SPRITE_TO_PALETTE] + S2P_HEADER_SIZE
    return list(rom.read_bytes(start, start + sprite_count))


# =============================================================================
# Textures and palettes
# =============================================================================

def pack_texture(pixel_data: bytes, width: int, height: int, tex_format: str) -> bytes:
    """Pack a texture: header, then pixels. See textures.extract_texture for the reverse."""
    flag = FLAG_CI4 if tex_format == 'ci4' else FLAG_CI8
    return MAGIC + bytes([flag]) + pack_s16_le(width) + pack_s16_le(height) + pixel_data


def pack_palette(color_data: bytes, pal_format: str) -> bytes:
    """Pack a palette: header, colors, end marker. See textures.extract_palette for the reverse."""
    flag = FLAG_CI4 if pal_format == 'ci4' else FLAG_CI8
    return MAGIC + bytes([flag]) + color_data + PALETTE_END


# =============================================================================
# Animations
# =============================================================================
# An animation is a header, then its frames. A frame is a header, then its sprites:
#
#   animation   magic, 0, frame count (u16), unused (u16)
#   frame       sprite count (u16), duration (u8), has audio (u8)
#   sprite      spritesheet index (u16), unused (u16), anchor x (s16), anchor y (s16)

def read_animation(anim_base: int, anim_offsets: List[int], anim_idx: int) -> Dict[str, Any]:
    """
    Read an animation from the ROM.

    Args:
        anim_base: ROM address of the animation section
        anim_offsets: The section's offset table
        anim_idx: Index of the animation to read

    Returns:
        The frames, as sprites/extractor.py writes them to animations/*.json, or an empty dict
        for an empty slot or an alias
    """
    if anim_idx >= len(anim_offsets) - 1 or anim_offsets[anim_idx] == anim_offsets[anim_idx + 1]:
        return {}

    data = rom.get_rom()
    pos = anim_base + anim_offsets[anim_idx]

    frame_count, unused = struct.unpack_from('<HH', data, pos + 4)
    pos += 8

    frames = []
    for _ in range(frame_count):
        sprite_count, duration, has_audio = struct.unpack_from('<HBB', data, pos)
        pos += 4

        sprites = []
        for _ in range(sprite_count):
            spritesheet_index, _, anchor_x, anchor_y = struct.unpack_from('<HHhh', data, pos)
            pos += 8
            sprites.append({
                'spritesheet_index': spritesheet_index,
                'anchor_x': anchor_x,
                'anchor_y': anchor_y,
            })

        frames.append({'duration': duration, 'has_audio': has_audio, 'sprites': sprites})

    return {'frame_count': frame_count, 'unused': unused, 'frames': frames}


def pack_animation(animation: Dict[str, Any]) -> bytes:
    """Pack an animation in the form read_animation returns."""
    frames = animation.get('frames', [])
    if not frames:
        return b''

    result = bytearray(MAGIC + b'\x00')
    result.extend(pack_u16_le(len(frames)))
    result.extend(pack_u16_le(0))  # Unused

    for frame in frames:
        sprites = frame.get('sprites', [])
        result.extend(pack_u16_le(len(sprites)))
        result.append(frame.get('duration', 1))
        result.append(frame.get('has_audio', 0))

        for sprite in sprites:
            result.extend(pack_u16_le(sprite['spritesheet_index']))
            result.extend(pack_u16_le(0))  # Unused
            result.extend(pack_s16_le(sprite['anchor_x']))
            result.extend(pack_s16_le(sprite['anchor_y']))

    return bytes(result)
