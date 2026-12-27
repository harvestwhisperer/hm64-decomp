"""
Cutscene bytecode opcode definitions for HM64.

Shared by the extractor, the ASM-to-DSL converter, and the transpiler.

A command is a big-endian u16 opcode, an index into cutsceneCommandHandlers in
src/system/cutscene.c, followed by its operands.
"""

from typing import Dict, List, Tuple

# Size in bytes of each operand type
OPERAND_SIZES: Dict[str, int] = {
    'u8': 1, 's8': 1, 'pad8': 1,
    'u16': 2, 's16': 2, 'pad16': 2,
    'u32': 4, 's32': 4,
    'rel16': 2,         # signed distance from this operand to its target
    'addr32': 4,        # RAM address
    'rom_start32': 4,   # ROM address of the start of a segment
    'rom_end32': 4,     # ROM address of the end of a segment
}

# Assembler directive for a value of each size
DATA_DIRECTIVES: Dict[int, str] = {1: '.byte', 2: '.half', 4: '.word'}

# Format: opcode -> (name, size in bytes with the opcode, [(operand name, operand type), ...])
COMMAND_SPECS: Dict[int, Tuple[str, int, List[Tuple[str, str]]]] = {
    0: ("CMD_SET_ANIM_DATA_PTR_WITH_FLAG", 4, [('target', 'rel16')]),
    1: ("CMD_SET_ANIM_DATA_PTR", 4, [('target', 'rel16')]),
    2: ("CMD_SET_COORDINATES", 8, [('x', 's16'), ('y', 's16'), ('z', 's16')]),
    3: ("CMD_SET_FRAME_DELTA", 8, [('x', 's8'), ('y', 's8'), ('z', 's8'), ('wait', 'u8'), ('pad', 'pad16')]),
    4: ("CMD_SET_WAIT_FRAMES", 4, [('frames', 'u16')]),
    5: ("CMD_DEACTIVATE_SELF", 4, [('pad', 'pad16')]),
    6: ("CMD_EXECUTE_SUBROUTINE", 4, [('target', 'rel16')]),
    7: ("CMD_RETURN_FROM_SUBROUTINE", 4, [('pad', 'pad16')]),
    8: ("CMD_BRANCH_ON_CURRENT_BUTTON", 12, [('entity', 'u16'), ('button', 'u32'), ('target', 'rel16'), ('pad', 'pad16')]),
    9: ("CMD_BRANCH_ON_BUTTON_PRESSED", 12, [('entity', 'u16'), ('button', 'u32'), ('target', 'rel16'), ('pad', 'pad16')]),
    10: ("CMD_BRANCH_ON_BUTTON_REPEAT", 12, [('entity', 'u16'), ('button', 'u32'), ('target', 'rel16'), ('pad', 'pad16')]),
    11: ("CMD_SPAWN_EXECUTOR", 8, [('executor', 'u16'), ('target', 'rel16'), ('pad', 'pad16')]),
    12: ("CMD_SET_OTHER_EXECUTOR_PTR", 8, [('executor', 'u16'), ('target', 'rel16'), ('pad', 'pad16')]),
    13: ("CMD_DEACTIVATE_EXECUTOR", 4, [('executor', 'u16')]),
    14: ("CMD_DMA_SPRITE", 56, [('sprite', 'u16'), ('asset_type', 'u16'), ('pad', 'pad16'),
         ('rom_tex_start', 'rom_start32'), ('rom_tex_end', 'rom_end32'),
         ('rom_assets_start', 'rom_start32'), ('rom_assets_end', 'rom_end32'),
         ('rom_sheet_start', 'rom_start32'), ('rom_sheet_end', 'rom_end32'),
         ('tex1_vaddr', 'addr32'), ('tex2_vaddr', 'addr32'),
         ('palette_vaddr', 'addr32'), ('anim_vaddr', 'addr32'),
         ('s2p_vaddr', 'addr32'), ('sheet_idx_vaddr', 'addr32')]),
    15: ("CMD_SET_ENTITY_ANIMATIONS", 16, [('entity', 'u16'), ('a0', 'u16'), ('a1', 'u16'), ('a2', 'u16'),
         ('a3', 'u16'), ('a4', 'u16'), ('a5', 'u16')]),
    16: ("CMD_DO_DMA", 16, [('pad', 'pad16'), ('start', 'rom_start32'), ('end', 'rom_end32'), ('dest', 'addr32')]),
    17: ("CMD_SET_U8_VALUE", 8, [('pad', 'pad8'), ('value', 'u8'), ('address', 'addr32')]),
    18: ("CMD_SET_U16_VALUE", 8, [('value', 'u16'), ('address', 'addr32')]),
    19: ("CMD_SET_U32_VALUE", 12, [('pad', 'pad16'), ('value', 'u32'), ('address', 'addr32')]),
    20: ("CMD_BRANCH_U8_VAR_WITHIN_RANGE", 12, [('min', 'u8'), ('max', 'u8'), ('address', 'addr32'), ('target', 'rel16'), ('pad', 'pad16')]),
    21: ("CMD_BRANCH_U16_VAR_WITHIN_RANGE", 16, [('min', 'u16'), ('max', 'u16'), ('pad', 'pad16'), ('address', 'addr32'), ('target', 'rel16'), ('pad2', 'pad16')]),
    22: ("CMD_BRANCH_U32_VAR_WITHIN_RANGE", 20, [('pad', 'pad16'), ('min', 'u32'), ('max', 'u32'), ('address', 'addr32'), ('target', 'rel16'), ('pad2', 'pad16')]),
    23: ("CMD_SET_SPECIAL_BIT", 8, [('bit', 'u16'), ('address', 'addr32')]),
    24: ("CMD_CLEAR_SPECIAL_BIT", 8, [('bit', 'u16'), ('address', 'addr32')]),
    25: ("CMD_BRANCH_ON_SPECIAL_BIT", 12, [('bit', 'u16'), ('address', 'addr32'), ('target', 'rel16'), ('pad', 'pad16')]),
    26: ("CMD_SET_ASSET_ROTATION", 4, [('direction', 'u8'), ('pad', 'pad8')]),
    27: ("CMD_SETUP_MAP_ASSET", 4, [('mapIndex', 'u16')]),
    28: ("CMD_ENTITY_WALK", 8, [('distance', 'u16'), ('direction', 'u8'), ('speed', 'u8'), ('pad', 'pad16')]),
    29: ("CMD_SET_MAP_ROTATION", 8, [('mapIndex', 'u16'), ('arg1', 'u8'), ('rotation', 'u8'), ('pad', 'pad16')]),
    30: ("CMD_SET_BEHAVIOR_FLAGS", 4, [('flags', 'u8'), ('pad', 'pad8')]),
    31: ("CMD_SET_ENTITY_WANDER", 8, [('movement_distance', 'u8'), ('pad', 'pad8'), ('collision_width', 'u16'), ('collision_height', 'u16')]),
    32: ("CMD_INIT_MESSAGE_BOX_TYPE1", 8, [('box', 'u16'), ('bank', 'u16'), ('index', 'u16')]),
    33: ("CMD_WAIT_MESSAGE_BOX_CLOSED", 4, [('box', 'u16')]),
    34: ("CMD_SET_MESSAGE_BOX_VIEW_POSITION", 12, [('box', 'u16'), ('x', 's16'), ('y', 's16'), ('z', 's16'), ('pad', 'pad16')]),
    35: ("CMD_RESET_MESSAGE_BOX_AVATAR", 4, [('box', 'u16')]),
    36: ("CMD_ENTITY_RUN", 8, [('distance', 'u16'), ('direction', 'u8'), ('speed', 'u8'), ('pad', 'pad16')]),
    37: ("CMD_SET_ENTITY_ANIMATION", 4, [('anim', 'u16')]),
    38: ("CMD_SET_ENTITY_DIRECTIONAL_ANIMATION", 4, [('anim', 'u16')]),
    39: ("CMD_SET_CALLBACK_ROUTINE", 8, [('entity', 'u16'), ('button', 'u16'), ('target', 'rel16')]),
    40: ("CMD_PAUSE_ENTITY", 4, [('entity', 'u16')]),
    41: ("CMD_UNPAUSE_ENTITY", 4, [('entity', 'u16')]),
    42: ("CMD_FLIP_ENTITY_DIRECTION", 4, [('entity', 'u16')]),
    43: ("CMD_PAUSE_ENTITIES", 4, [('pad', 'pad16')]),
    44: ("CMD_UNPAUSE_ENTITIES", 4, [('pad', 'pad16')]),
    45: ("CMD_SET_ENTITY_IDLE_ANIMATION", 4, [('pad', 'pad16')]),
    46: ("CMD_SET_ENTITY_NON_COLLIDABLE", 4, [('pad', 'pad16')]),
    47: ("CMD_SETUP_ENTITY", 8, [('entity', 'u16'), ('asset', 'u16'), ('variant', 'u16')]),
    48: ("CMD_SET_ENTITY_MAP_SPACE_INDEPENDENT_FLAG", 4, [('flag', 'u16')]),
    49: ("CMD_LOAD_MAP", 8, [('mapControllerIndex', 'u16'), ('mapIndex', 'u16'), ('pad', 'pad16')]),
    50: ("CMD_SET_ENTITY_MAP_SPACE_INDEPENDENT", 4, [('flag', 'u16')]),
    51: ("CMD_SET_RGBA", 8, [('r', 'u8'), ('g', 'u8'), ('b', 'u8'), ('a', 'u8'), ('pad', 'pad16')]),
    52: ("CMD_UPDATE_RGBA", 8, [('r', 'u8'), ('g', 'u8'), ('b', 'u8'), ('a', 'u8'), ('speed', 's16')]),
    53: ("CMD_UPDATE_U8_VALUE", 12, [('delta', 's16'), ('pad2', 'pad8'), ('max', 'u8'), ('pad3', 'pad16'), ('address', 'addr32')]),
    54: ("CMD_UPDATE_U16_VALUE", 12, [('delta', 's16'), ('max', 'u16'), ('pad', 'pad16'), ('address', 'addr32')]),
    55: ("CMD_UPDATE_U32_VALUE", 16, [('pad', 'pad16'), ('delta', 's32'), ('max', 's32'), ('address', 'addr32')]),
    56: ("CMD_DEACTIVATE_MAP_OBJECTS", 4, [('mapIndex', 'u16')]),
    57: ("CMD_UPDATE_GLOBAL_RGBA", 8, [('r', 'u8'), ('g', 'u8'), ('b', 'u8'), ('a', 'u8'), ('speed', 's16')]),
    58: ("CMD_DEACTIVATE_SPRITES", 4, [('pad', 'pad16')]),
    59: ("CMD_DEACTIVATE_MAP_CONTROLLERS", 4, [('pad', 'pad16')]),
    60: ("CMD_WAIT_RGBA_FINISHED", 4, [('pad', 'pad16')]),
    61: ("CMD_CHECK_ENTITY_COLLISION", 12, [('entity', 'u16'), ('width', 'u16'), ('height', 'u16'), ('target', 'rel16'), ('pad', 'pad16')]),
    62: ("CMD_INIT_DIALOGUE_SESSION", 8, [('box', 'u16'), ('bank', 'u16'), ('index', 'u16')]),
    63: ("CMD_WAIT_FOR_DIALOGUE_INPUT", 4, [('box', 'u16')]),
    64: ("CMD_BRANCH_ON_DIALOGUE", 12, [('dialogue_index', 'u16'), ('unk_17', 'u16'), ('pad', 'pad16'), ('target', 'rel16'), ('pad2', 'pad16')]),
    65: ("CMD_WAIT_ENTITY_ANIMATION", 4, [('pad', 'pad16')]),
    66: ("CMD_SET_MESSAGE_BOX_ASSETS", 8, [('messageBoxIndex', 'u16'), ('dialogueWindowIndex', 'u8'), ('overlayIconIndex', 'u8'), ('characterAvatarIndex', 'u8'), ('pad', 'pad8')]),
    67: ("CMD_SET_ENTITY_TRACKING_TARGET", 12, [('target_sprite', 'u16'), ('x', 's16'), ('y', 's16'), ('z', 's16'), ('tracking_mode', 'u8'), ('pad', 'pad8')]),
    68: ("CMD_SET_HOLDING_ANIMATION_FLAG", 4, [('useAltAnimations', 'u16')]),
    69: ("CMD_WAIT_MAP_ROTATION", 4, [('map', 'u16')]),
    70: ("CMD_BRANCH_ON_ENTITY_DIR", 8, [('entity', 'u16'), ('direction', 'u8'), ('pad', 'pad8'), ('target', 'rel16')]),
    71: ("CMD_SET_ENTITY_PHYSICS_FLAGS", 4, [('flags', 'u16')]),
    72: ("CMD_SET_ENTITY_PALETTE", 4, [('palette', 'u16')]),
    73: ("CMD_SET_ENTITY_DIMENSIONS", 4, [('width', 'u8'), ('height', 'u8')]),
    74: ("CMD_SET_SHADOW_FLAGS", 8, [('entity', 'u16'), ('flags', 'u16'), ('pad', 'pad16')]),
    75: ("CMD_SET_SPRITE_SCALE", 8, [('x', 'u16'), ('y', 'u16'), ('z', 'u16')]),
    76: ("CMD_SET_SPRITE_RENDERING_LAYER", 4, [('layer', 'u16')]),
    77: ("CMD_INIT_MESSAGE_BOX_TYPE2", 8, [('box', 'u16'), ('bank', 'u16'), ('index', 'u16')]),
    78: ("CMD_INIT_MAP_ADDITION", 8, [('mapAdditionIndex', 'u16'), ('flag', 'u16'), ('pad', 'pad16')]),
    79: ("CMD_BRANCH_ON_RANDOM", 8, [('min', 'u16'), ('max', 'u16'), ('target', 'rel16')]),
    80: ("CMD_BRANCH_IF_U16_PTR_IN_RANGE", 20, [('pad', 'pad16'), ('ptr', 'addr32'), ('min_ptr', 'addr32'), ('max_ptr', 'addr32'), ('target', 'rel16'), ('pad2', 'pad16')]),
    81: ("CMD_PAUSE_EXECUTOR", 4, [('executor', 'u16')]),
    82: ("CMD_UNPAUSE_EXECUTOR", 4, [('executor', 'u16')]),
    83: ("CMD_PAUSE_ALL_CHILD_EXECUTORS", 4, [('pad', 'pad16')]),
    84: ("CMD_UNPAUSE_ALL_CHILD_EXECUTORS", 4, [('pad', 'pad16')]),
    85: ("CMD_SET_SPRITE_PALETTE", 4, [('palette', 'u16')]),
    86: ("CMD_BRANCH_IF_U8_PTR_RANGE", 20, [('pad1', 'pad16'), ('ptr', 'addr32'), ('min_ptr', 'addr32'), ('max_ptr', 'addr32'), ('target', 'rel16'), ('pad2', 'pad16')]),
    87: ("CMD_SET_AUDIO_SEQUENCE", 12, [('channel', 'u16'), ('start', 'rom_start32'), ('end', 'rom_end32')]),
    88: ("CMD_STOP_SEQUENCE_WITH_FADE", 8, [('channel', 'u16'), ('speed', 'u16'), ('pad', 'pad16')]),
    89: ("CMD_SET_AUDIO_SEQUENCE_VOLUME", 8, [('songIndex', 'u16'), ('targetVolume', 'u16'), ('volume', 's16')]),
    90: ("CMD_SET_SFX", 8, [('sfx', 'u16'), ('volume', 'u16'), ('pad', 'pad16')]),
    91: ("CMD_IDLE_WHILE_SEQUENCE_PLAYING", 4, [('channel', 'u16')]),
    92: ("CMD_UPDATE_MESSAGE_BOX_RGBA", 12, [('box', 'u16'), ('r', 'u8'), ('g', 'u8'), ('b', 'u8'), ('a', 'u8'), ('speed', 'u16'), ('pad', 'pad16')]),
    93: ("CMD_WAIT_MESSAGE_BOX_READY", 4, [('box', 'u16')]),
    94: ("CMD_SET_SPRITE_BILINEAR", 4, [('flag', 'u16')]),
    95: ("CMD_SET_MAP_ADDITION", 8, [('a', 'u16'), ('b', 'u8'), ('c', 'u8'), ('pad', 'pad16')]),
    96: ("CMD_SET_MAP_GROUND_OBJECT", 8, [('a', 'u16'), ('b', 'u16'), ('c', 'u16')]),
    97: ("CMD_SET_MESSAGE_INTERPOLATION", 8, [('rate', 's16'), ('message_box_index', 'u8'), ('flag', 'u8'), ('pad', 'pad16')]),
}

for _name, _size, _operands in COMMAND_SPECS.values():
    assert _size == 2 + sum(OPERAND_SIZES[_type] for _, _type in _operands), f"{_name}: wrong size"

# Format: name -> (opcode, size, operands), with and without the CMD_ prefix
COMMAND_SPECS_BY_NAME: Dict[str, Tuple[int, int, List[Tuple[str, str]]]] = {}
for _opcode, (_name, _size, _operands) in COMMAND_SPECS.items():
    COMMAND_SPECS_BY_NAME[_name] = (_opcode, _size, _operands)
    COMMAND_SPECS_BY_NAME[_name.removeprefix('CMD_')] = (_opcode, _size, _operands)

# Opcodes the extractor and the ASM-to-DSL converter treat differently
SET_ANIM_DATA_PTR_OPCODES = (0, 1)  # the target is animation data, not commands
EXECUTE_SUBROUTINE_OPCODE = 6
SPAWN_EXECUTOR_OPCODE = 11

# First word of an animation frame that ends the sequence or loops it
ANIM_END = 0xFFFF
ANIM_LOOP = 0xFFFE
