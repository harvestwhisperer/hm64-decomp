"""
HM64 data files package.

Contains CSV address files and other data used by the extraction tools.
"""

from pathlib import Path

from ..common.paths import check_region
from .symbols import ROM_SEGMENT_START_SYMBOLS, ROM_SEGMENT_END_SYMBOLS

DATA_DIR = Path(__file__).parent

CHARACTER_AVATARS_CSV = DATA_DIR / "character_avatars.csv"
CUTSCENE_ENTRY_POINTS_CSV = DATA_DIR / "cutscene_entry_points.csv"
TEXT_SELECTION_SEGMENTS_CSV = DATA_DIR / "text_selection_segments.csv"


def address_csv(name: str, region: str) -> Path:
    """
    Path of a region's ROM address table.

    Args:
        name: 'animation_scripts', 'cutscene', 'dialogue_bytecode', 'map', 'sprite', or 'text'
        region: 'us' (<name>_addresses.csv) or 'jp' (<name>_addresses.jp.csv)
    """
    suffix = '.jp' if check_region(region) == 'jp' else ''
    return DATA_DIR / f"{name}_addresses{suffix}.csv"
