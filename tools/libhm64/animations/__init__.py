"""
Animation asset handling for HM64.

Animations consist of:
- Metadata: Frame counts, durations, sprite references, anchor positions. These are part of
  the sprite assets: see sprites/format.py and sprites/extractor.py
- Scripts: Animation type flags and metadata offsets for sprite directions
- Frame textures: Individual sprite images composited into animation frames

Modules:
    extractor    - Animation scripts and avatar table, ROM to JSON
    exporter     - The same data, JSON to C source and headers
    gif_builder  - GIF composition from extracted textures and frame metadata
"""
