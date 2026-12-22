"""
Sprite address parsing and lookup utilities.

Parses the sprite_addresses.csv file and provides cached lookup of sprite info.
"""

import csv
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Optional

from ..data import address_csv

# Active sprite-addresses CSV. Defaults to US; switch via set_region().
_active_csv: Path = address_csv('sprite', 'us')

# Cached data
_sprites: Optional[List['SpriteInfo']] = None
_label_index: Optional[Dict[str, 'SpriteInfo']] = None


def set_region(region: str) -> None:
    """Select which region's sprite-address CSV the loaders use ('us' or 'jp')."""
    global _active_csv
    _active_csv = address_csv('sprite', region)
    clear_cache()


@dataclass
class SpriteInfo:
    """Information about a sprite asset from the CSV."""
    sprite_type: str  # 'type-1' or 'type-2'
    addr_base: int
    addr_index: int
    label: str
    subdir: str
    # One of 'entity' (referenced by at least one entity animation script),
    # 'avatar' (the characterAvatars sprite), or 'standalone' (no script).
    kind: str = "standalone"
    # Type-1 specific
    spritesheet_index_base: Optional[int] = None
    spritesheet_index_end: Optional[int] = None
    # Type-2 specific
    addr_extra: Optional[int] = None

    @property
    def is_type1(self) -> bool:
        return self.sprite_type == 'type-1'


def _load_sprites() -> None:
    """Load and cache sprite data from CSV."""
    global _sprites, _label_index

    _sprites = []
    _label_index = {}

    with open(_active_csv, newline='', encoding='utf-8') as f:
        reader = csv.reader(f)
        for row in reader:
            row = [c.strip() for c in row]

            if len(row) == 7:
                # Type-1: base, index, spritesheet_index_base, spritesheet_index_end, label, subdir, kind
                info = SpriteInfo(
                    sprite_type='type-1',
                    addr_base=int(row[0], 16),
                    addr_index=int(row[1], 16),
                    spritesheet_index_base=int(row[2], 16),
                    spritesheet_index_end=int(row[3], 16),
                    label=row[4],
                    subdir=row[5],
                    kind=row[6],
                )
            elif len(row) == 6:
                # Type-2: base, index, extra, label, subdir, kind
                info = SpriteInfo(
                    sprite_type='type-2',
                    addr_base=int(row[0], 16),
                    addr_index=int(row[1], 16),
                    addr_extra=int(row[2], 16),
                    label=row[3],
                    subdir=row[4],
                    kind=row[5],
                )
            else:
                continue

            _sprites.append(info)
            _label_index[info.label] = info


def get_all_sprites() -> List[SpriteInfo]:
    """Get list of all sprite info from CSV."""
    if _sprites is None:
        _load_sprites()
    return _sprites


def get_sprite_by_label(label: str) -> Optional[SpriteInfo]:
    """Get sprite info by label name."""
    if _label_index is None:
        _load_sprites()
    return _label_index.get(label)


def clear_cache() -> None:
    """Clear cached sprite data."""
    global _sprites, _label_index
    _sprites = None
    _label_index = None
