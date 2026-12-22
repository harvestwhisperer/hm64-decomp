"""
Read named values out of the game's C headers.

Some lists live in a game header and are read by the tools too, so the header stays the
only copy. The tools read a whole header (read_defines), e.g. the text label headers in
src/assetIndices/textLabels/, or a list in part of one: the header marks the list with
two comment lines (sentinels), e.g. `/* dialogue variables */` and
`/* end dialogue variables */` in src/system/dialogue.h, and the tools read the
`#define NAME VALUE` lines between them.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Dict, List, Optional, Tuple

DEFINE_RE = re.compile(r'^\s*#define\s+(\w+)\s+(\S+)(.*)$')


def _parse_int(raw_value: str) -> Optional[int]:
    try:
        return int(raw_value, 0)
    except ValueError:
        return None


def read_define_block(header_path: Path, start_sentinel: str, end_sentinel: str) -> List[Tuple[str, int, str]]:
    """`(name, value, rest of the line)` for each `#define NAME VALUE` in a sentinel-delimited
    block, in order. The rest of the line keeps any trailing comment.

    Defines whose value isn't an integer literal are skipped. Blank lines and comments
    inside the block don't end it; the end sentinel does. An empty list if the header or
    the block is missing.
    """
    if not header_path.is_file():
        return []

    entries: List[Tuple[str, int, str]] = []
    in_block = False

    for line in header_path.read_text(encoding='utf-8').splitlines():
        if not in_block:
            if start_sentinel in line:
                in_block = True
            continue

        if end_sentinel in line:
            break

        match = DEFINE_RE.match(line)
        if not match:
            continue

        value = _parse_int(match.group(2))
        if value is not None:
            entries.append((match.group(1), value, match.group(3)))

    return entries


def load_define_block(header_path: Path, start_sentinel: str, end_sentinel: str) -> Dict[str, int]:
    """`{name: value}` for each `#define NAME VALUE` in a sentinel-delimited block."""
    return {name: value for name, value, _ in read_define_block(header_path, start_sentinel, end_sentinel)}


def read_defines(header_path: Path) -> List[Tuple[str, int, str]]:
    """`(name, value, rest of the line)` for each `#define NAME VALUE` in a whole header, in
    order. Defines whose value isn't an integer literal are skipped. An empty list if the
    header is missing.
    """
    if not header_path.is_file():
        return []

    entries: List[Tuple[str, int, str]] = []

    for line in header_path.read_text(encoding='utf-8').splitlines():
        match = DEFINE_RE.match(line)
        if not match:
            continue

        value = _parse_int(match.group(2))
        if value is not None:
            entries.append((match.group(1), value, match.group(3)))

    return entries


def read_define(header_path: Path, name: str) -> Optional[int]:
    """The integer value of `#define name VALUE` anywhere in a header, or None."""
    if not header_path.is_file():
        return None

    for line in header_path.read_text(encoding='utf-8').splitlines():
        match = DEFINE_RE.match(line)
        if match and match.group(1) == name:
            return _parse_int(match.group(2))

    return None
