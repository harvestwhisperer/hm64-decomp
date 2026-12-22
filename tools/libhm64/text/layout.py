"""
Message layout for HM64 text: box types, line widths and automatic line breaks.
"""

from __future__ import annotations

import re
from typing import Dict, Iterator, List, NamedTuple, Tuple

from .charmap import CONTROL_CODE_PATTERN, GAMEVAR_WIDTHS

# Characters on a line, by box type (`# MESSAGE_BOX_TYPE:` in a text file)
MESSAGE_BOX_TYPES = {
    'DEFAULT': 16,       # Main dialogue box
    'MENU': 10,          # Overlay menus, lists
    'NAMING_SCREEN': 6,  # Naming screen input
    'SELECTION': 16,     # Pink dialogue selection boxes
}

# Box types whose line breaks are always kept as written
PRESERVE_LAYOUT_TYPES = {'SELECTION'}


class MessageLayout(NamedTuple):
    """How to lay out one message."""
    line_width: int
    auto_linebreak: bool  # wrap at line_width; if not, a newline in the file is a line break
    auto_textend: bool    # add [TEXTEND] if the message doesn't end with one


def _is_true(value: str) -> bool:
    return value.lower() in ('true', 'yes', '1')


def get_message_layout(metadata: Dict[str, str], modding: bool, auto_textend: bool) -> MessageLayout:
    """The layout a text file's metadata asks for. Messages wrap by default in modding builds only."""
    line_width = MESSAGE_BOX_TYPES['DEFAULT']
    auto_linebreak = modding

    # MESSAGE_BOX_TYPE takes precedence over LINE_WIDTH
    if 'MESSAGE_BOX_TYPE' in metadata:
        box_type = metadata['MESSAGE_BOX_TYPE'].upper().strip()
        if box_type not in MESSAGE_BOX_TYPES:
            raise ValueError(f"Unknown MESSAGE_BOX_TYPE: {box_type}. Valid types: {', '.join(MESSAGE_BOX_TYPES)}")
        line_width = MESSAGE_BOX_TYPES[box_type]
        if box_type in PRESERVE_LAYOUT_TYPES:
            auto_linebreak = False
    elif 'LINE_WIDTH' in metadata:
        line_width = int(metadata['LINE_WIDTH'])

    # An explicit setting overrides the box type's
    if 'AUTO_LINEBREAK' in metadata:
        auto_linebreak = _is_true(metadata['AUTO_LINEBREAK'])
    if 'AUTO_TEXTEND' in metadata:
        auto_textend = _is_true(metadata['AUTO_TEXTEND'])

    return MessageLayout(line_width, auto_linebreak, auto_textend)


def convert_newlines(text: str) -> str:
    """Turn each newline into a [LINEBREAK], for text that keeps its line breaks as written."""
    # Nothing after [TEXTEND] is part of the message
    message, textend, _ = text.partition('[TEXTEND]')
    text = message + textend

    # A newline right after a break code is only there for readability
    text = re.sub(r'(\[(?:LINEBREAK|SOFTBREAK)\])\n', r'\1', text)

    return text.replace('\n', '[LINEBREAK]')


# A word is a list of (text, width) units: one per character, or a game variable at its width
Word = List[Tuple[str, int]]


def _split_tokens(text: str) -> Iterator[Tuple[str, str | Word]]:
    """Split text into ('word', Word), ('space', str) and ('control', str) tokens."""
    word: Word = []
    position = 0

    while position < len(text):
        match = CONTROL_CODE_PATTERN.match(text, position)
        char = text[position]

        # Game variable: part of the word it touches
        if match and match.group(1) in GAMEVAR_WIDTHS and match.group(2) is None:
            word.append((match.group(0), GAMEVAR_WIDTHS[match.group(1)]))
            position = match.end()
            continue

        if not match and char not in ' \t\n':
            word.append((char, 1))
            position += 1
            continue

        if word:
            yield 'word', word
            word = []

        if match:
            yield 'control', match.group(0)
            position = match.end()
        else:
            # Newlines are only there for readability: the line breaks are generated
            yield 'space', ' ' if char == '\n' else char
            position += 1

    if word:
        yield 'word', word


def wrap_text(text: str, line_width: int) -> str:
    """
    Add a [LINEBREAK] wherever a line would run past line_width, between words if possible.

    Control codes are kept and take no room. A game variable ([PLAYER_NAME], [PRICE], ...)
    counts at the most characters its slot prints (GAMEVAR_WIDTHS) and belongs to the word it
    touches, so "[PLAYER_NAME]!" is never split across two lines.
    """
    output: List[str] = []
    length = 0

    for kind, token in _split_tokens(text):
        if kind == 'control':
            output.append(token)
            if token in ('[LINEBREAK]', '[SOFTBREAK]'):
                length = 0

        elif kind == 'space':
            # A space that doesn't fit is dropped: the next word starts a new line
            if length + 1 <= line_width:
                output.append(token)
                length += 1

        else:
            word_width = sum(width for _, width in token)

            if length + word_width > line_width and word_width <= line_width:
                output.append('[LINEBREAK]')
                length = 0

            # A word longer than a line fills the current one, then breaks between units
            # (never inside a game variable)
            for unit, width in token:
                if length > 0 and length + width > line_width:
                    output.append('[LINEBREAK]')
                    length = 0
                output.append(unit)
                length += width

    return ''.join(output)


def _infer_line_width(text: str) -> int:
    """Length of the longest line of an extracted message."""
    # FIXME: codes with a name after the colon, e.g. [CHARACTER_AVATAR:MARIA_1], are counted as text
    text = re.sub(r'\[[A-Z_0-9]+(?::[0-9]+)?\]', '', text.replace('[SOFTBREAK]', '\n'))
    return max(len(line) for line in text.split('\n')) or MESSAGE_BOX_TYPES['DEFAULT']


def infer_message_box_type(text: str) -> str:
    """Guess an extracted message's box type from its longest line."""
    line_width = _infer_line_width(text)

    if line_width <= MESSAGE_BOX_TYPES['NAMING_SCREEN']:
        return 'NAMING_SCREEN'
    if line_width <= MESSAGE_BOX_TYPES['MENU']:
        return 'MENU'
    # FIXME: DEFAULT is as wide, so main box messages with a full line are labeled SELECTION too
    if line_width == MESSAGE_BOX_TYPES['SELECTION']:
        return 'SELECTION'
    return 'DEFAULT'
