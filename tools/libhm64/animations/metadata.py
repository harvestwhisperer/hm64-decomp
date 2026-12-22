"""
Animation metadata decoder for HM64.

Reads the frame data stored in a sprite asset: frame timing, audio flags, and which
textures make up each frame. sprites/extractor.py writes the result to
assets/sprites/<subdir>/<name>/animations/*.json.
"""

from typing import Dict, Any, List

import numpy as np

from ..common.rom import get_rom

# NumPy dtypes for animation structures
ANIM_DT = np.dtype([
    ("sprite_count", "<u2"),
    ("frame_duration", "u1"),
    ("has_audio", "u1"),
])

BMP_DT = np.dtype([
    ("spritesheet_index", "<u2"),
    ("unused", "<u2"),
    ("anchor_x", "<i2"),
    ("anchor_y", "<i2"),
])


def read_metadata(meta_addr: int) -> Dict[str, Any]:
    """
    Read animation metadata from ROM address.

    Args:
        meta_addr: ROM address of the animation data

    Returns:
        Animation metadata dict
    """
    rom = get_rom()

    num_frames = np.frombuffer(
        rom, dtype=np.dtype("<u2"), count=1, offset=(meta_addr + 4)
    )[0].item()
    unused_header_value = np.frombuffer(
        rom, dtype=np.dtype("<u2"), count=1, offset=(meta_addr + 6)
    )[0].item()

    p = meta_addr + 8
    frames = []

    for _ in range(num_frames):
        animation_metadata = np.frombuffer(rom, dtype=ANIM_DT, count=1, offset=p)[0]
        p += ANIM_DT.itemsize

        n_bmps = int(animation_metadata["sprite_count"])
        bmps_arr = np.frombuffer(rom, dtype=BMP_DT, count=n_bmps, offset=p)
        p += n_bmps * BMP_DT.itemsize

        frames.append({
            "duration": int(animation_metadata["frame_duration"]),
            "has_audio": int(animation_metadata["has_audio"]),
            "sprites": [
                {
                    "spritesheet_index": int(b["spritesheet_index"]),
                    "anchor_x": int(b["anchor_x"]),
                    "anchor_y": int(b["anchor_y"]),
                }
                for b in bmps_arr
            ]
        })

    return {
        "frame_count": int(num_frames),
        "unused": int(unused_header_value),
        "frames": frames
    }


def read_animation_from_offsets(
    anim_base: int,
    anim_offsets: List[int],
    anim_idx: int
) -> Dict[str, Any]:
    """
    Read animation metadata using an offset table.

    This is the interface used by the sprite extractor.

    Args:
        anim_base: Base address of the animation section
        anim_offsets: List of offsets from animation index table
        anim_idx: Index of animation to read

    Returns:
        Animation metadata dict, or empty dict if invalid
    """
    if anim_idx >= len(anim_offsets) - 1:
        return {}

    offset = anim_offsets[anim_idx]
    next_offset = anim_offsets[anim_idx + 1]

    if offset == next_offset:
        return {}

    anim_addr = anim_base + offset
    return read_metadata(anim_addr)
