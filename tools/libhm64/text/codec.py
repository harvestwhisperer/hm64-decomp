"""
HM64 text codec: converts between a message's bytes in the ROM and the text in a text file.

A message is a stream of values: characters (CHAR_MAP) and control codes (CONTROL_CODES).
Before every 8 values comes a control byte with a bit for each, first value in the high bit:
set if the value takes 2 bytes (little-endian), clear if it takes 1. A control code's operand
follows it and has no bit of its own.
"""

from __future__ import annotations

import re
from typing import Dict, Iterator, List, NamedTuple, Optional, Tuple

from .charmap import (
    CHAR_MAP,
    CONTROL_CODE_PATTERN,
    CONTROL_CODE_TO_VALUE,
    CONTROL_CODES,
    GAMEVAR_MACRO_TO_INDEX,
    GAMEVAR_MACROS,
    REVERSE_CHAR_MAP,
    get_character_avatar_macro_to_index,
    get_character_avatar_macros,
)
from .layout import convert_newlines, get_message_layout, wrap_text

LINEBREAK = CONTROL_CODE_TO_VALUE['LINEBREAK']
TEXTEND = CONTROL_CODE_TO_VALUE['TEXTEND']
INSERT_GAMEVAR = CONTROL_CODE_TO_VALUE['INSERT_GAMEVAR']
CHARACTER_AVATAR = CONTROL_CODE_TO_VALUE['CHARACTER_AVATAR']

VALUES_PER_BLOCK = 8

# Value of the font's first character
FIRST_CHARACTER = 0x0B

# Values written as numbers: a 1-byte one, optionally with its font index, and a 2-byte one
RAW_CHAR_PATTERN = re.compile(r'\[CHAR:0x([0-9A-Fa-f]{2})(?:→0x[0-9A-Fa-f]{2})?\]')
RAW_WORD_PATTERN = re.compile(r'\[WORD:0x([0-9A-Fa-f]{4})\]')

# A whole segment as it is in the ROM, for data that isn't a well-formed message
RAWBYTES_PATTERN = re.compile(r'\[RAWBYTES:([0-9A-Fa-f]+)\]')

# The values after [TEXTEND], up to the end of the segment. Kept to match the ROM.
BLOCK_END_PATTERN = re.compile(r'\[BLOCK_END:([0-9A-Fa-f]+)\]')

EMPTY_MESSAGE = bytes(4)


def _pad(data: bytes) -> bytes:
    """Pad with zeros to a multiple of 4 bytes."""
    return data + bytes(-len(data) % 4)


class Symbol(NamedTuple):
    """One value of a message."""
    value: int
    operand: Optional[int] = None
    size: int = 1            # bytes the value takes, without its operand
    is_cut_off: bool = False  # a 2-byte value with only its first byte left in the data


def read_symbols(data: bytes) -> Iterator[Symbol]:
    """Unpack a message's bytes."""
    position = 0
    count = 0
    control_byte = 0

    while position < len(data):
        bit = count % VALUES_PER_BLOCK
        if bit == 0:
            control_byte = data[position]
            position += 1
            if position == len(data):
                return

        if not control_byte & (0x80 >> bit):
            value = data[position]
            position += 1

            operand = None
            operand_size = CONTROL_CODES[value].operand_size if value in CONTROL_CODES else 0
            if operand_size and position + operand_size <= len(data):
                operand = int.from_bytes(data[position:position + operand_size], 'little')
                position += operand_size

            yield Symbol(value, operand)

        elif position + 1 == len(data):
            yield Symbol(data[position], size=2, is_cut_off=True)
            return

        else:
            value = int.from_bytes(data[position:position + 2], 'little')
            position += 2
            # Only in data that isn't text. Skipped without counting toward the block.
            if value == 0:
                continue
            yield Symbol(value, size=2)

        count += 1


def pack_symbols(symbols: List[Symbol]) -> bytes:
    """Pack values into a message's bytes. Each takes 2 bytes only if it has to."""
    output = bytearray()

    for start in range(0, len(symbols), VALUES_PER_BLOCK):
        control_byte = 0
        block = bytearray()

        for bit, symbol in enumerate(symbols[start:start + VALUES_PER_BLOCK]):
            if symbol.value >= 0x100:
                control_byte |= 0x80 >> bit
                block += symbol.value.to_bytes(2, 'little')
            else:
                block.append(symbol.value)

            if symbol.operand is not None:
                block += symbol.operand.to_bytes(CONTROL_CODES[symbol.value].operand_size, 'little')

        output.append(control_byte)
        output += block

    return bytes(output)


class TextDecoder:
    """Decodes messages from the ROM into the text of a text file."""

    def __init__(self, modding: bool = False):
        self.modding = modding  # leave out what follows [TEXTEND]

    def decode_text(self, data: bytes) -> str:
        output = []
        block_end = bytearray()
        has_ended = False

        for symbol in read_symbols(data):
            if symbol.size == 2:
                output.append(self._format_two_byte_value(symbol))
            elif symbol.value == TEXTEND:
                has_ended = True
                if self.modding:
                    break
            elif has_ended:
                block_end.append(symbol.value)
            elif symbol.value in CONTROL_CODES:
                output.append(self._format_control_code(symbol))
            elif symbol.value in CHAR_MAP:
                output.append(CHAR_MAP[symbol.value])
            else:
                font_index = symbol.value - FIRST_CHARACTER if symbol.value >= FIRST_CHARACTER else symbol.value
                output.append(f'[CHAR:0x{symbol.value:02X}→0x{font_index:02X}]')

        if block_end:
            output.append(f'[BLOCK_END:{block_end.hex().upper()}]')

        return ''.join(output)

    @staticmethod
    def _format_two_byte_value(symbol: Symbol) -> str:
        if symbol.is_cut_off:
            return f'[CHAR:0x{symbol.value:02X}]'
        return CHAR_MAP.get(symbol.value, f'[WORD:0x{symbol.value:04X}]')

    @staticmethod
    def _format_control_code(symbol: Symbol) -> str:
        code = CONTROL_CODES[symbol.value]

        if symbol.value == LINEBREAK:
            return '\n'
        if symbol.operand is None:
            return f'[{code.name}]'
        if symbol.value == INSERT_GAMEVAR and symbol.operand in GAMEVAR_MACROS:
            return f'[{GAMEVAR_MACROS[symbol.operand]}]'

        operand = f'{symbol.operand:02X}' if code.operand_base == 16 else str(symbol.operand)
        if symbol.value == CHARACTER_AVATAR:
            operand = get_character_avatar_macros().get(symbol.operand, operand)
        return f'[{code.name}:{operand}]'


class TextEncoder:
    """Encodes the text of a text file into a message's bytes."""

    def __init__(self, modding: bool = False, auto_textend: bool = True):
        self.modding = modding  # wrap lines by default, and don't accept [BLOCK_END]
        self.auto_textend = auto_textend

    def encode_text(self, text: str, metadata: Optional[Dict[str, str]] = None) -> bytes:
        """
        Encode a message.

        Args:
            text: Message text, with control codes such as [WAIT_WITH_ICON]
            metadata: Settings from the text file's header (parse_metadata())
        """
        layout = get_message_layout(metadata or {}, self.modding, self.auto_textend)

        raw_bytes = RAWBYTES_PATTERN.match(text.strip())
        if raw_bytes:
            return _pad(bytes.fromhex(raw_bytes.group(1)))

        if not re.sub(r'\[(?:LINEBREAK|SOFTBREAK)\]', '', text).strip():
            return EMPTY_MESSAGE

        if layout.auto_linebreak:
            text = wrap_text(text, layout.line_width)
        else:
            text = convert_newlines(text)

        block_end = b''
        if not self.modding:
            match = BLOCK_END_PATTERN.search(text)
            if match:
                block_end = bytes.fromhex(match.group(1))
                text = text[:match.start()] + text[match.end():]

        if layout.auto_textend and text.strip() and not text.endswith('[TEXTEND]'):
            text += '[TEXTEND]'

        symbols = self._parse_text(text)
        symbols += [Symbol(value) for value in block_end]
        return _pad(pack_symbols(symbols))

    def _parse_text(self, text: str) -> List[Symbol]:
        symbols = []
        position = 0

        while position < len(text):
            match = RAW_CHAR_PATTERN.match(text, position) or RAW_WORD_PATTERN.match(text, position)
            if match:
                symbols.append(Symbol(int(match.group(1), 16)))
                position = match.end()
                continue

            match = CONTROL_CODE_PATTERN.match(text, position)
            if match:
                symbols.append(self._parse_control_code(match.group(1), match.group(2)))
                position = match.end()
                continue

            char = text[position]
            if char in REVERSE_CHAR_MAP:
                symbols.append(Symbol(REVERSE_CHAR_MAP[char]))
            elif char == '\n':
                symbols.append(Symbol(LINEBREAK))
            else:
                raise ValueError(f"Unknown character '{char}' (U+{ord(char):04X})")
            position += 1

        return symbols

    @staticmethod
    def _parse_control_code(name: str, operand: Optional[str]) -> Symbol:
        """Parse [NAME] or [NAME:OPERAND]."""
        # [PLAYER_NAME] is short for [INSERT_GAMEVAR:00]
        if name in GAMEVAR_MACRO_TO_INDEX:
            return Symbol(INSERT_GAMEVAR, GAMEVAR_MACRO_TO_INDEX[name])

        if name not in CONTROL_CODE_TO_VALUE:
            raise ValueError(f"Unknown control code: {name}")

        value = CONTROL_CODE_TO_VALUE[name]
        code = CONTROL_CODES[value]
        if (operand is not None) != (code.operand_size > 0):
            raise ValueError(f"[{name}] {'needs an' if operand is None else 'has no'} operand")
        if operand is None:
            return Symbol(value)

        # A portrait's name in characterAvatars.h without its DIALOGUE_AVATARS_ prefix, or its number
        if value == CHARACTER_AVATAR and operand in get_character_avatar_macro_to_index():
            return Symbol(value, get_character_avatar_macro_to_index()[operand])

        try:
            number = int(operand, code.operand_base)
        except ValueError:
            raise ValueError(f"Bad operand in [{name}:{operand}]") from None
        if number >= 1 << 8 * code.operand_size:
            raise ValueError(f"The operand of [{name}:{operand}] is too large")
        return Symbol(value, number)


METADATA_PATTERN = re.compile(r'^#\s*([A-Z_]+):\s*(.+)$')


def parse_metadata(text: str) -> Tuple[Dict[str, str], str]:
    """Split a text file into its settings (`# KEY: value` lines) and its message (the lines
    that aren't comments)."""
    metadata = {}
    message_lines = []

    for line in text.split('\n'):
        if not line.startswith('#'):
            message_lines.append(line)
            continue
        match = METADATA_PATTERN.match(line)
        if match:
            metadata[match.group(1)] = match.group(2).strip()

    # Newlines at the start and end of the message are kept: they are line breaks
    return metadata, '\n'.join(message_lines)
