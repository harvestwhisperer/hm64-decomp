"""
HM64 Cutscene DSL to GNU as Transpiler.

Converts cutscene DSL source to GNU assembler syntax (.s files) that can be
assembled and linked with the main game.

Usage:
    python -m libhm64.cutscenes.transpiler <input.cutscene> -o <output.s> -n <name>
"""

import argparse
import re
import sys
from dataclasses import dataclass
from typing import Dict, List, Optional, Tuple

from ..common.dsl_parser import DSLParser, SourceLine
from .constants import BUILTIN_CONSTANTS, STRUCT_TYPES
from .opcodes import COMMAND_SPECS_BY_NAME, DATA_DIRECTIVES, OPERAND_SIZES

# Buffer base addresses
BUFFER_BASES = {
    1: 0x802F4000,
    2: 0x802F5000,
}

# Element sizes of the types in .var, .local, .array, and STRUCT_TYPES
TYPE_SIZES = {
    'u8': 1, 's8': 1, 'byte': 1,
    'u16': 2, 's16': 2, 'half': 2, 'short': 2,
    'u32': 4, 's32': 4, 'word': 4, 'long': 4,
    'f32': 4,
}
DECLARABLE_TYPES = TYPE_SIZES.keys() - {'f32'}

# DSL data directives. Unlike the assembler's, .word is 2 bytes; use .long for 4.
DSL_DATA_DIRECTIVES = {
    '.byte': '.byte', '.db': '.byte',
    '.half': '.half', '.hword': '.half', '.short': '.half', '.word': '.half', '.dh': '.half', '.dw': '.half',
    '.long': '.word', '.dl': '.word',
}

# Arguments of .anim_frame, for the ones a script leaves out: id, flag, vector, wait, flip
ANIM_FRAME_DEFAULTS = ['0', '0xFE', '(0, 0, 0)', '255', '0']


@dataclass
class LocalVariable:
    """A variable in the cutscene's buffer"""
    offset: int
    type: str
    value: int = 0


def parse_int(text: str) -> Optional[int]:
    """Parse a decimal or 0x number. Returns None if it's neither."""
    try:
        return int(text, 16 if text.lower().startswith('0x') else 10)
    except ValueError:
        return None


class CutsceneTranspiler:
    """Transpiles one cutscene script to GNU as syntax"""

    def __init__(self, bank_name: str = "cutscene_bank"):
        self.bank_name = bank_name
        self.output_lines: List[str] = []
        self.errors: List[str] = []
        self.warnings: List[str] = []
        self.current_line = 0
        self.arrays: Dict[str, int] = {}  # name -> element size in bytes
        self.variables: List[Tuple[str, str, List[str]]] = []  # (name, type, initial values)
        self.buffer_base: Optional[int] = None  # set by .buffer
        self.locals: Dict[str, LocalVariable] = {}
        self.next_local_offset = 0
        self.structs: Dict[str, str] = {}  # instance name -> type name

    def transpile(self, source: str) -> str:
        """Transpile DSL source to GNU as syntax"""

        declarations = {
            '.buffer': self._collect_buffer,
            '.var': self._collect_variable,
            '.array': self._collect_array,
            '.local': self._collect_local,
            '.struct': self._collect_struct,
        }

        # First pass: collect the declarations, which can come after the code that uses them
        code_lines = []
        for line in DSLParser().parse_file(source):
            self.current_line = line.line_num
            if line.directive_name in declarations:
                declarations[line.directive_name](line.directive_args)
            else:
                code_lines.append(line)

        self._emit_header()
        if self.variables:
            self._emit_variables()
        if self.locals:
            self._emit_locals()

        for line in code_lines:
            self.current_line = line.line_num
            self._process_line(line)

        self._emit_footer()

        return '\n'.join(self.output_lines) + '\n'

    def _error(self, message: str):
        self.errors.append(f"Line {self.current_line}: {message}")

    def _warn(self, message: str):
        self.warnings.append(f"Line {self.current_line}: {message}")

    # --- Declarations ---

    def _collect_variable(self, args: List[str]):
        """.var name, type [, initial values]"""

        if len(args) < 2:
            self._error(".var requires name and type (e.g., .var myCounter, u8, 0)")
            return

        name, var_type = args[0], args[1].lower()

        if var_type not in DECLARABLE_TYPES:
            self._error(f"Unknown variable type '{var_type}'")
            return

        # With a buffer, the variable goes in it. Without one, it's a symbol for the linker.
        if self.buffer_base is not None:
            self._add_local(name, var_type)
        else:
            self.variables.append((name, var_type, args[2:] or ['0']))

        # So that it can be indexed
        self.arrays[name] = TYPE_SIZES[var_type]

    def _collect_buffer(self, args: List[str]):
        """.buffer number, or .buffer 0xaddress: where the script's local variables are"""

        if not args:
            self._error(".buffer requires buffer number (1 or 2) or hex address")
            return

        value = parse_int(args[0])

        if value is None:
            self._error(f"Invalid buffer argument '{args[0]}' (use 1, 2, or hex address)")
        elif args[0].lower().startswith('0x'):
            self.buffer_base = value
        elif value in BUFFER_BASES:
            self.buffer_base = BUFFER_BASES[value]
        else:
            self._error(f"Invalid buffer number '{value}' (use 1 or 2)")

    def _collect_local(self, args: List[str]):
        """
        .local name, type [, initial value]

        Commands can use the name for the variable's address in the buffer.
        """

        if len(args) < 2:
            self._error(".local requires name and type (e.g., .local flags, u32)")
            return

        name, var_type = args[0], args[1].lower()
        value = parse_int(args[2]) if len(args) > 2 else 0

        if value is None:
            self._error(f"Invalid initial value '{args[2]}' in .local")
        elif var_type not in DECLARABLE_TYPES:
            self._error(f"Unknown type '{var_type}' in .local")
        else:
            self._add_local(name, var_type, value)

    def _add_local(self, name: str, var_type: str, value: int = 0):
        self.locals[name] = LocalVariable(self.next_local_offset, var_type, value)
        self.next_local_offset += TYPE_SIZES[var_type]

    def _collect_array(self, args: List[str]):
        """.array name, element type"""

        if len(args) < 2:
            self._error(".array requires name and type (e.g., .array npcAffection, u8)")
        elif args[1].lower() not in DECLARABLE_TYPES:
            self._error(f"Unknown array element type '{args[1]}'")
        else:
            self.arrays[args[0]] = TYPE_SIZES[args[1].lower()]

    def _collect_struct(self, args: List[str]):
        """.struct instance, type (one of STRUCT_TYPES), to allow gPlayer.currentStamina or horseInfo.name[2]"""

        if len(args) < 2:
            self._error(".struct requires instance and type (e.g., .struct gPlayer, Player)")
        elif args[1] not in STRUCT_TYPES:
            self._error(f"Unknown struct type '{args[1]}'")
        else:
            self.structs[args[0]] = args[1]

    # --- Output ---

    def _emit(self, text: str = ""):
        """Emit a line to output"""
        self.output_lines.append(text)

    def _emit_header(self):
        """Emit file header"""

        self._emit("# Auto-generated from cutscene DSL")
        self._emit()
        # Use .data section for linker compatibility with binary object replacement
        self._emit('.section .data')
        self._emit('.balign 4')
        self._emit()
        self._emit(f'.global {self.bank_name}_start')
        self._emit(f'{self.bank_name}_start:')
        self._emit()

    def _emit_footer(self):
        """Emit file footer"""

        self._emit()
        self._emit(f'.global {self.bank_name}_end')
        self._emit(f'{self.bank_name}_end:')
        self._emit()
        self._emit('.balign 4')

    def _emit_code_start(self):
        """Emit the end of the variables"""

        self._emit()
        self._emit(".balign 4")
        self._emit("# --- Code ---")
        self._emit()

    def _emit_variables(self):
        """Emit variable declarations at start of section"""

        self._emit("# --- Variable Space ---")

        for name, var_type, values in self.variables:
            directive = DATA_DIRECTIVES[TYPE_SIZES[var_type]]
            resolved_values = ', '.join(self._resolve_value(v) for v in values)
            self._emit(f"{name}:")
            self._emit(f"    {directive}   {resolved_values}")

        self._emit_code_start()

    def _emit_locals(self):
        """Emit the buffer's variables, without labels, at the start of the section"""

        self._emit("# --- Local Buffer Space ---")

        current_offset = 0
        for name, local in sorted(self.locals.items(), key=lambda item: item[1].offset):
            # Declaring a name again leaves a gap where it was before
            if local.offset > current_offset:
                self._emit(f"    .space  {local.offset - current_offset}          # padding")

            size = TYPE_SIZES[local.type]
            self._emit(f"    {DATA_DIRECTIVES[size]}   {local.value}          # {name} @ buffer+0x{local.offset:X}")
            current_offset = local.offset + size

        self._emit_code_start()

    def _process_line(self, line: SourceLine):
        """Process a single source line"""

        if line.label:
            self._emit()
            self._emit(f'{self._transform_label(line.label)}:')

        if line.is_directive:
            self._process_directive(line)
        elif line.command:
            self._process_command(line)
        elif line.comment and not line.label:
            comment = re.sub(r'^(;|//|#)\s*', '', line.comment)
            self._emit(f"    # {comment}")

    def _process_directive(self, line: SourceLine):
        """Process every directive that isn't a declaration"""

        directive = line.directive_name
        args = line.directive_args

        if directive in DSL_DATA_DIRECTIVES:
            values = ', '.join(self._resolve_value(a) for a in args)
            self._emit(f'    {DSL_DATA_DIRECTIVES[directive]}   {values}')

        elif directive in ('.align', '.balign'):
            self._emit(f"    .balign {args[0] if args else '4'}")

        elif directive == '.anim_frame':
            self._emit_anim_frame(args)

        elif directive == '.anim_end':
            self._emit('    .half   0xFFFF              # ANIM_END')
            self._emit('    .half   0')

        elif directive == '.anim_loop':
            target = self._transform_label(args[0] if args else '.')
            self._emit('    .half   0xFFFE              # ANIM_LOOP')
            self._emit(f'    .half   {target} - .')

        elif directive == '.section':
            if args:
                self._emit(f'.section .{args[0]}, "a"')

        elif directive == '.include':
            if args:
                self._emit(f'.include "{args[0]}"')

        elif directive == '.extern':
            if args:
                self._emit(f'.extern {args[0]}')

        else:
            self._warn(f"Unknown directive {directive}")

    def _emit_anim_frame(self, args: List[str]):
        """.anim_frame id, flag, (x, y, z), wait, flip"""

        args = args + ANIM_FRAME_DEFAULTS[len(args):]
        vec = [self._resolve_value(v) for v in args[2].strip('()').split(',')]

        if len(vec) != 3:
            self._error(f"Expected (x, y, z) in .anim_frame, but got '{args[2]}'")
            return

        anim_id, flag, wait, flip = (self._resolve_value(args[i]) for i in (0, 1, 3, 4))

        self._emit(f'    .half   {anim_id}             # anim_id')
        self._emit(f'    .byte   {flag}                # flag')
        self._emit(f'    .byte   {vec[0]}, {vec[1]}, {vec[2]}  # vec')
        self._emit(f'    .byte   {wait}                # wait')
        self._emit(f'    .byte   {flip}                # flip')

    def _process_command(self, line: SourceLine):
        """Process a command and emit GNU as data directives"""

        params = line.params

        if line.command not in COMMAND_SPECS_BY_NAME:
            self._error(f"Unknown command '{line.command}'")
            return

        opcode, _, operands = COMMAND_SPECS_BY_NAME[line.command]
        names = [name for name, operand_type in operands if not operand_type.startswith('pad')]

        if len(params) != len(names):
            self._error(f"{line.command} expects {len(names)} parameter(s) ({', '.join(names)}), "
                        f"but got {len(params)}")
            return

        comment = f"# {line.command}"
        if params:
            comment += f"({', '.join(params)})"

        self._emit(f'    .half   0x{opcode:04X}          {comment}')

        remaining_params = iter(params)
        for _, operand_type in operands:
            if operand_type.startswith('pad'):
                value = '0'
            else:
                value = self._resolve_value(next(remaining_params))
                if operand_type == 'rel16':
                    value += ' - .'
            self._emit(f'    {DATA_DIRECTIVES[OPERAND_SIZES[operand_type]]}   {value}')

    # --- Values ---

    def _transform_label(self, label: str) -> str:
        """
        Give labels that start with '.' the assembler's local label prefix, .L_, so that they
        can't be taken for directives: .end -> .L_end. Other labels are unchanged.
        """
        if label.startswith('.'):
            return '.L_' + label[1:]
        return label

    def _resolve_value(self, s: str) -> str:
        """
        Resolve a value to a string for GNU as.

        Constants become numbers, and names in the buffer become addresses. Array elements and
        struct members become symbol + offset. Numbers and other symbols are passed through.
        """

        s = s.strip()

        if s in self.locals:
            return self._resolve_local_var(s)

        if s == 'buffer' or s.startswith('buffer+'):
            return self._resolve_buffer_ref(s)

        # Before arrays, because a member can be one
        if s.split('.')[0].strip() in self.structs and '.' in s:
            return self._resolve_struct_access(s)

        if '[' in s and s.endswith(']'):
            return self._resolve_array_access(s)

        if s in BUILTIN_CONSTANTS:
            return str(BUILTIN_CONSTANTS[s])

        if s.lower().startswith('0b'):
            return str(int(s, 2))

        return self._transform_label(s)

    def _resolve_buffer_ref(self, s: str) -> str:
        """Resolve buffer or buffer+offset: buffer+0x4 -> 0x802F4004 with .buffer 1"""

        if self.buffer_base is None:
            self._error("'buffer' used but no .buffer directive found")
            return "0x00000000"

        offset_str = s[len('buffer+'):].strip()
        offset = parse_int(offset_str) if offset_str else 0

        if offset is None:
            self._error(f"Invalid buffer offset '{offset_str}'")
            offset = 0

        return f"0x{self.buffer_base + offset:08X}"

    def _resolve_local_var(self, name: str) -> str:
        """Resolve a local variable to its address in the buffer"""

        if self.buffer_base is None:
            self._error(f"Local variable '{name}' used but no .buffer directive found")
            return "0x00000000"

        return f"0x{self.buffer_base + self.locals[name].offset:08X}"

    def _resolve_index(self, index: str) -> int:
        """Resolve an array index, which can be a built-in constant"""

        index = index.strip()
        value = BUILTIN_CONSTANTS[index] if index in BUILTIN_CONSTANTS else parse_int(index)

        if value is None:
            self._warn(f"Unknown array index '{index}', using 0")
            return 0

        return value

    def _format_symbol(self, symbol: str, offset: int) -> str:
        return f"{symbol} + {offset}" if offset else symbol

    def _resolve_array_access(self, s: str) -> str:
        """Resolve name[index]: npcAffection[POPURI] -> npcAffection + 1"""

        name, index = s[:-1].split('[', 1)
        name = name.strip()
        index = self._resolve_index(index)

        if name not in self.arrays:
            self._warn(f"Array '{name}' not declared with .array directive, assuming u8")

        return self._format_symbol(name, index * self.arrays.get(name, 1))

    def _resolve_struct_access(self, s: str) -> str:
        """
        Resolve instance.member, with an index for each dimension if the member is an array:
        gRacingContext.racerOdds[1][2] -> gRacingContext + 74
        """

        instance, member = (part.strip() for part in s.split('.', 1))
        type_name = self.structs[instance]

        indices = [self._resolve_index(index) for index in re.findall(r'\[(.*?)\]', member)]
        member = re.sub(r'\[.*?\]', '', member).strip()

        if member not in STRUCT_TYPES[type_name]:
            self._error(f"Unknown member '{member}' in struct type '{type_name}'")
            return s

        offset, element_type, *dimensions = STRUCT_TYPES[type_name][member]

        if len(indices) > max(len(dimensions), 1):
            self._error(f"Too many indices for '{member}' in struct type '{type_name}'")
            return s
        if indices and not dimensions:
            self._warn(f"Indexing non-array member '{member}'")

        # One index counts single elements, even in a two-dimensional array
        if len(indices) == 2:
            element = indices[0] * dimensions[1] + indices[1]
        else:
            element = indices[0] if indices else 0

        return self._format_symbol(instance, offset + element * TYPE_SIZES[element_type])


# =============================================================================
# MAIN
# =============================================================================

def main():
    parser = argparse.ArgumentParser(
        description='HM64 Cutscene DSL to GNU as Transpiler',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Example:
  %(prog)s cutsceneBank1.cutscene -o cutsceneBank1.s -n bank1
  
"""
    )
    
    parser.add_argument('input', help='Input DSL source file')
    parser.add_argument('-o', '--output', help='Output assembly file (default: stdout)')
    parser.add_argument('-n', '--name', default='cutscene_bank',
                        help='Bank name for section and symbols (default: cutscene_bank)')
    
    args = parser.parse_args()

    # Support reading from stdin with '-'
    if args.input == '-':
        source = sys.stdin.read()
    else:
        with open(args.input, 'r') as f:
            source = f.read()
    
    transpiler = CutsceneTranspiler(bank_name=args.name)
    output = transpiler.transpile(source)
    
    for warning in transpiler.warnings:
        print(f"WARNING: {warning}", file=sys.stderr)
        
    for error in transpiler.errors:
        print(f"ERROR: {error}", file=sys.stderr)
        
    if transpiler.errors:
        sys.exit(1)
        
    if args.output:
        with open(args.output, 'w') as f:
            f.write(output)
        print(f"Transpiled to {args.output}", file=sys.stderr)
    else:
        print(output)


if __name__ == '__main__':
    main()