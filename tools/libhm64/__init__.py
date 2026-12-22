"""
HM64 Asset Tools

A library for extracting, viewing, and assembling Harvest Moon 64 game assets.

Submodules:
    common     - Shared utilities (ROM reading, color conversion, binary packing)
    data       - ROM address tables (CSV) and segment symbols
    animations - Animation scripts, frame metadata, and GIFs
    audio      - Sound effects and the instrument wavetable
    cutscenes  - Cutscene bytecode extractor and DSL transpiler
    dialogues  - Dialogue DSL transpiler
    fonts      - Font extraction, assembly, and PNG previews
    maps       - Map texture PNG export
    sprites    - Sprite extraction and assembly
    text       - Text extraction and transpiler

tests/compare_outputs.py checks that a change leaves every tool's output identical.
"""

__version__ = "0.1.0"
