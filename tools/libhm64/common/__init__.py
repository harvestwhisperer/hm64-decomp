"""
Common utilities shared across all asset types.

Modules:
    paths      - Repo root, ROM regions, and baserom paths
    rom        - ROM reading and caching
    c_headers  - Named values from the game's C headers
    dsl_parser - Line parser for the cutscene and dialogue DSLs
    colors     - N64 color format conversion
    binary     - Byte packing/unpacking utilities
    textures   - CI4/CI8 texture to PNG conversion
"""

from .rom import RomReader

__all__ = ['RomReader']
