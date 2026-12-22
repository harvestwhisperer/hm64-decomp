"""
Line parser for the cutscene and dialogue DSLs.

Splits each source line into its label, command or directive, parameters, and comment.
What those mean is up to each DSL's transpiler.
"""

import re
from dataclasses import dataclass, field
from typing import List, Optional


@dataclass
class SourceLine:
    """Represents a parsed source line"""
    line_num: int
    raw_text: str
    label: Optional[str] = None
    command: Optional[str] = None
    params: List[str] = field(default_factory=list)
    is_directive: bool = False
    directive_name: Optional[str] = None
    directive_args: List[str] = field(default_factory=list)
    comment: Optional[str] = None


class DSLParser:
    """Parses cutscene and dialogue DSL source into lines"""

    def __init__(self):
        self.lines: List[SourceLine] = []

    def parse_file(self, source: str) -> List[SourceLine]:
        """Parse source text into list of SourceLine objects"""
        self.lines = []

        for line_num, raw_line in enumerate(source.split('\n'), 1):
            parsed = self._parse_line(line_num, raw_line)
            if parsed:
                self.lines.append(parsed)

        return self.lines

    def _parse_line(self, line_num: int, raw_line: str) -> Optional[SourceLine]:
        """Parse a single source line"""
        result = SourceLine(line_num=line_num, raw_text=raw_line)

        # Extract comment
        line = raw_line

        for comment_char in [';', '#', '//']:
            if comment_char in line:
                idx = line.index(comment_char)
                result.comment = line[idx:].strip()
                line = line[:idx]
                break

        line = line.strip()

        if not line:
            return result if result.comment else None

        # Check for label (ends with colon, starts with . or alphanumeric)
        if ':' in line:
            parts = line.split(':', 1)
            label_part = parts[0].strip()

            if label_part and (label_part.startswith('.') or label_part[0].isalpha() or label_part[0] == '_'):
                result.label = label_part
                line = parts[1].strip() if len(parts) > 1 else ''

        if not line:
            return result if result.label or result.comment else None

        # Check for directives
        if line.startswith('.'):
            result.is_directive = True
            parts = line.split(None, 1)
            result.directive_name = parts[0]

            if len(parts) > 1:
                result.directive_args = self._parse_params(parts[1])

            return result

        # Parse command
        match = re.match(r'(\w+)\s*(.*)', line)

        if match:
            result.command = match.group(1)

            if match.group(2):
                result.params = self._parse_params(match.group(2))

        return result

    def _parse_params(self, param_str: str) -> List[str]:
        """Parse comma-separated parameters, handling parentheses and brackets"""
        params = []
        current = ""
        paren_depth = 0
        bracket_depth = 0

        for char in param_str:
            if char == '(':
                paren_depth += 1
                current += char
            elif char == ')':
                paren_depth -= 1
                current += char
            elif char == '[':
                bracket_depth += 1
                current += char
            elif char == ']':
                bracket_depth -= 1
                current += char
            elif char == ',' and paren_depth == 0 and bracket_depth == 0:
                params.append(current.strip())
                current = ""
            else:
                current += char

        if current.strip():
            params.append(current.strip())

        return params
