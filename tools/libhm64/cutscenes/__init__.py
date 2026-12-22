"""
HM64 Cutscenes package.

Provides tools for extracting and transpiling cutscene bytecode.

Modules:
    opcodes: Command layouts, shared by the other modules
    constants: Constants and struct layouts built into the DSL
    transpiler: Transpile DSL to assembly
    extractor: Extract ROM bytecode to assembly
    asm_to_dsl: Convert the extractor's assembly to DSL
"""

from .opcodes import COMMAND_SPECS, COMMAND_SPECS_BY_NAME

__all__ = [
    'COMMAND_SPECS',
    'COMMAND_SPECS_BY_NAME',
]
