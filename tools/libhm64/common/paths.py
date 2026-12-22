"""
Repo locations and ROM regions shared by all the tools.
"""

from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[3]

REGIONS = ('us', 'jp')


def check_region(region: str) -> str:
    """Return the region in lower case, or raise ValueError if the tools don't support it."""
    region = region.lower()
    if region not in REGIONS:
        raise ValueError(f"Unknown region: {region!r} (expected 'us' or 'jp')")
    return region


def baserom_path(region: str) -> Path:
    """Path of a region's original ROM: baserom.<region>.z64 at the repo root."""
    return REPO_ROOT / f"baserom.{check_region(region)}.z64"
