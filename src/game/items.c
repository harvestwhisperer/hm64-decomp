#include "common.h"

#include "game/items.h"

#include "system/controller.h"
#include "system/entity.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/message.h"

#include "game/animals.h"
#include "game/cutscenes.h"
#include "game/groundObjects.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameFile.h"
#include "game/gameStatus.h"
#include "game/level.h"
#include "game/levelInteractions.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/time.h"

#include "assetIndices/cutscenes.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/sprites.h"
#include "assetIndices/texts.h"

// bss
ToolUse toolUse;
ItemContext itemInfo[MAX_ITEM_CONTEXTS];

// shared bss (load game screen)
u32 totalStrawberriesShipped;
u32 totalTomatoesShipped;
u32 totalCabbageShipped;
u32 totalCornShipped;
u32 totalEggplantsShipped;
u32 totalPotatoesShipped;

u8 tomatoSeedsQuantity;
u8 cabbageSeedsQuantity;
u8 grassSeedsQuantity;
u8 moondropSeedsQuantity;
u8 cornSeedsQuantity;
u8 turnipSeedsQuantity;
u8 potatoSeedsQuantity;
u8 pinkCatMintSeedsQuantity;
u8 strawberrySeedsQuantity;
u8 eggplantSeedsQuantity;

u32 totalTurnipsShipped;

// consumable tool counters (seeds, feed)
u8 blueMistSeedsQuantity;
u16 chickenFeedQuantity;
u16 fodderQuantity;
u8 wateringCanUses;

u8 upgradedToolIndex;
u8 upgradedToolLevelIndex;

// data
// offsets for tool sweeping effects (sickle and watering can)
u8 toolSweepOffsetsLeft[] = { 8, 0, 7, 6, 5, 4, 3, 2, 1, 0, 0, 0 };
u8 toolSweepOffsetsRight[] = { 8, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0 }; 

u8 unused[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

u16 itemSpriteAnimations[96][4] = {
    { 0xFFFF,  0xFFFF,  0xFFFF,  0xFFFF }, /* 0 */
    {      0,      61,      62,      62 }, /* WEED_HELD_ITEM */
    {      1,       1,       1,      66 }, /* ROCK_HELD_ITEM */
    {      2,       2,       2,       2 }, /* LOG_HELD_ITEM */
    {      3,       3,       3,       3 }, /* MOONDROP_FLOWER_HELD_ITEM */
    {      4,       4,       4,       4 }, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
    {      5,       5,       5,       5 }, /* BLUE_MIST_FLOWER_HELD_ITEM */
    {      6,       6,       6,       6 }, /* CAKE_HELD_ITEM */
    {      7,       7,       7,       7 }, /* PIE_HELD_ITEM */
    {      8,       8,       8,       8 }, /* COOKIES_HELD_ITEM */
    {      9,       9,       9,       9 }, /* BLUE_FEATHER_HELD_ITEM */
    {     10,      10,      10,      10 }, /* DOOR_TO_HEAVEN_HELD_ITEM */
    {     11,      11,      11,      11 }, /* 12 */
    {     12,      12,      12,      12 }, /* TURNIP_HELD_ITEM */
    {     13,      13,      13,      13 }, /* POTATO_HELD_ITEM */
    {     14,      14,      14,      14 }, /* CABBAGE_HELD_ITEM */
    {     15,      15,      15,      15 }, /* TOMATO_HELD_ITEM */
    {     16,      16,      16,      16 }, /* CORN_HELD_ITEM */
    {     17,      17,      17,      17 }, /* EGGPLANT_HELD_ITEM */
    {     18,      18,      18,      18 }, /* STRAWBERRY_HELD_ITEM */
    {     19,      19,      19,      19 }, /* EGG_HELD_ITEM */
    {     20,      20,      20,      20 }, /* SMALL_MILK_HELD_ITEM */
    {     21,      21,      21,      21 }, /* MEDIUM_MILK_HELD_ITEM */
    {     22,      22,      22,      22 }, /* LARGE_MILK_HELD_ITEM */
    {     23,      23,      23,      23 }, /* GOLDEN_MILK_HELD_ITEM */
    {     24,      24,      24,      24 }, /* WOOL_HELD_ITEM */
    {     25,      25,      25,      25 }, /* HIGH_QUALITY_WOOL_HELD_ITEM */
    {     26,      26,      26,      26 }, /* WILD_GRAPES_HELD_ITEM */
    {     27,      27,      27,      27 }, /* VERYBERRY_HELD_ITEM */
    {     28,      28,      28,      28 }, /* TROPICAL_FRUIT_HELD_ITEM */
    {     29,      29,      29,      29 }, /* WALNUT_HELD_ITEM */
    {     30,      30,      30,      30 }, /* MUSHROOM_HELD_ITEM */
    {     31,      31,      31,      31 }, /* POISONOUS_MUSHROOM_HELD_ITEM */
    {     32,      32,      32,      32 }, /* BOOK_HELD_ITEM */
    {     33,      33,      33,      33 }, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
    {     34,      34,      34,      34 }, /* MEDICINAL_HERB_HELD_ITEM */
    {     35,      35,      35,      35 }, /* EDIBLE_HERB_HELD_ITEM */
    {     36,      36,      36,      36 }, /* SMALL_FISH_HELD_ITEM */
    {     37,      37,      37,      37 }, /* MEDIUM_FISH_HELD_ITEM */
    {     38,      38,      38,      38 }, /* LARGE_FISH_HELD_ITEM */
    {     39,      39,      39,      39 }, /* DUMPLING_HELD_ITEM */
    {     40,      40,      40,      40 }, /* COTTON_CANDY_HELD_ITEM */
    {     41,      41,      41,      41 }, /* FRIED_OCTOPUS_HELD_ITEM */
    {     42,      42,      42,      42 }, /* ROASTED_CORN_HELD_ITEM */
    {     43,      43,      43,      43 }, /* CANDY_HELD_ITEM */
    {     44,      44,      44,      44 }, /* CHOCOLATE_HELD_ITEM */
    {     45,      45,      45,      45 }, /* IRON_ORE_HELD_ITEM */
    {     46,      46,      46,      46 }, /* BLUE_ROCK_HELD_ITEM */
    {     47,      47,      47,      47 }, /* RARE_METAL_HELD_ITEM */
    {     48,      48,      48,      48 }, /* MOONLIGHT_STONE_HELD_ITEM */
    {     49,      49,      49,      49 }, /* PONTATA_ROOT_HELD_ITEM */
    {     50,      50,      50,      50 }, /* 51 */
    {     51,      51,      51,      51 }, /* 52 */
    {     52,      52,      52,      52 }, /* 53 */
    {     53,      53,      53,      53 }, /* 54 */
    {     54,      54,      54,      54 }, /* 55 */
    {     55,      55,      55,      55 }, /* 56 */
    {     56,      56,      56,      56 }, /* FODDER_HELD_ITEM */
    {     57,      57,      57,      57 }, /* 58 */
    {     58,      58,      58,      58 }, /* 59 */
    {     59,      59,      59,      67 }, /* 60 */
    {     60,      60,      60,      68 }, /* 61 */
    {     63,      64,      65,       0 }, /* 62 */
    {      0,       0,       0,       0 }, /* 63 */
    {      0,       0,       0,       0 }, /* SEEDS_HELD_ITEM */
    {      0,       0,       0,       0 }, /* 65 */
    {      0,       0,       0,       0 }, /* 66 */
    {      0,       0,       0,       0 }, /* 67 */
    {      0,       0,       0,       0 }, /* 68 */
    {      0,       0,       0,       0 }, /* 69 */
    {      0,       0,       0,       0 }, /* 70 */
    {      0,       0,       0,       0 }, /* 71 */
    {      0,       0,       0,       0 }, /* MEDICINE_HELD_ITEM */
    {      0,       0,       0,       0 }, /* SHEARS_HELD_ITEM */
    {      0,       0,       0,       0 }, /* 74 */
    {      0,       0,       0,       0 }, /* 75 */
    {      0,       0,       0,       0 }, /* 76 */
    {      0,       0,       0,       0 }, /* 77 */
    {      0,       0,       0,       0 }, /* 78 */
    {      0,       0,       0,       0 }, /* 79 */
    {      0,       0,       0,       0 }, /* RICE_CAKE_HELD_ITEM */
    {      0,       0,       0,       0 }, /* BREAD_HELD_ITEM */
    {      0,       0,       0,       0 }, /* EGGS_HELD_ITEM */
    {      0,       0,       0,       0 }, /* 83 */
    {      0,       0,       0,       0 }, /* 84 */
    {      0,       0,       0,       0 }, /* 85 */
    {      0,       0,       0,       0 }, /* 86 */
    {      0,       0,       0,       0 }, /* POWER_NUT_HELD_ITEM */
    {      0,       0,       0,       0 }, /* DOG_HELD_ITEM */
    {      0,       0,       0,       0 }, /* 89 */
    {      0,       0,       0,       0 }, /* 90 */
    {      0,       0,       0,       0 }, /* 91 */
    {      0,       0,       0,       0 }, /* 92 */
    {      0,       0,       0,       0 }, /* 93 */
    {      0,       0,       0,       0 }, /* 94 */
    {      0,       0,       0,       0 }, /* 95 */
};

// entity metadata struct
//   entity asset index
//   animation index per season
u16 itemEntityMetadata[224][5] = {
    { ENTITY_ASSET_STATIC_ITEM, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF }, /* 0 */
    { ENTITY_ASSET_STATIC_ITEM,     0,   139,   140,   140 }, /* WEED_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     1,     1,     1,     1 }, /* ROCK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     2,     2,     2,     2 }, /* LOG_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     3,     3,     3,     3 }, /* MOONDROP_FLOWER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     4,     4,     4,     4 }, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     5,     5,     5,     5 }, /* BLUE_MIST_FLOWER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     6,     6,     6,     6 }, /* CAKE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     7,     7,     7,     7 }, /* PIE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     8,     8,     8,     8 }, /* COOKIES_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,     9,     9,     9,     9 }, /* BLUE_FEATHER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    10,    10,    10,    10 }, /* DOOR_TO_HEAVEN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    11,    11,    11,    11 }, /* 12 */
    { ENTITY_ASSET_STATIC_ITEM,    12,    12,    12,    12 }, /* TURNIP_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    13,    13,    13,    13 }, /* POTATO_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    14,    14,    14,    14 }, /* CABBAGE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    15,    15,    15,    15 }, /* TOMATO_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    16,    16,    16,    16 }, /* CORN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    17,    17,    17,    17 }, /* EGGPLANT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    18,    18,    18,    18 }, /* STRAWBERRY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    19,    19,    19,    19 }, /* EGG_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    20,    20,    20,    20 }, /* SMALL_MILK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    21,    21,    21,    21 }, /* MEDIUM_MILK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    22,    22,    22,    22 }, /* LARGE_MILK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    23,    23,    23,    23 }, /* GOLDEN_MILK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    24,    24,    24,    24 }, /* WOOL_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    25,    25,    25,    25 }, /* HIGH_QUALITY_WOOL_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    26,    26,    26,    26 }, /* WILD_GRAPES_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    27,    27,    27,    27 }, /* VERYBERRY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    28,    28,    28,    28 }, /* TROPICAL_FRUIT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    29,    29,    29,    29 }, /* WALNUT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    30,    30,    30,    30 }, /* MUSHROOM_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    31,    31,    31,    31 }, /* POISONOUS_MUSHROOM_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    32,    32,    32,    32 }, /* BOOK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    33,    33,    33,    33 }, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    34,    34,    34,    34 }, /* MEDICINAL_HERB_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    35,    35,    35,    35 }, /* EDIBLE_HERB_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    36,    36,    36,    36 }, /* SMALL_FISH_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    37,    37,    37,    37 }, /* MEDIUM_FISH_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    38,    38,    38,    38 }, /* LARGE_FISH_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    39,    39,    39,    39 }, /* DUMPLING_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    40,    40,    40,    40 }, /* COTTON_CANDY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    41,    41,    41,    41 }, /* FRIED_OCTOPUS_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    42,    42,    42,    42 }, /* ROASTED_CORN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    43,    43,    43,    43 }, /* CANDY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    44,    44,    44,    44 }, /* CHOCOLATE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    45,    45,    45,    45 }, /* IRON_ORE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    46,    46,    46,    46 }, /* BLUE_ROCK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    47,    47,    47,    47 }, /* RARE_METAL_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    48,    48,    48,    48 }, /* MOONLIGHT_STONE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    49,    49,    49,    49 }, /* PONTATA_ROOT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    50,    50,    50,    50 }, /* 51 */
    { ENTITY_ASSET_STATIC_ITEM,    51,    51,    51,    51 }, /* 52 */
    { ENTITY_ASSET_STATIC_ITEM,    52,    52,    52,    52 }, /* 53 */
    { ENTITY_ASSET_STATIC_ITEM,    53,    53,    53,    53 }, /* 54 */
    { ENTITY_ASSET_STATIC_ITEM,    54,    54,    54,    54 }, /* 55 */
    { ENTITY_ASSET_STATIC_ITEM,    55,    55,    55,    55 }, /* 56 */
    { ENTITY_ASSET_STATIC_ITEM,    56,    56,    56,    56 }, /* FODDER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    96,    96,    96,    96 }, /* 58 */
    { ENTITY_ASSET_STATIC_ITEM,    97,    97,    97,    97 }, /* 59 */
    { ENTITY_ASSET_STATIC_ITEM,    98,    98,    98,    98 }, /* 60 */
    { ENTITY_ASSET_STATIC_ITEM,    99,    99,    99,    99 }, /* 61 */
    { ENTITY_ASSET_STATIC_ITEM,   100,   100,   100,   100 }, /* 62 */
    { ENTITY_ASSET_STATIC_ITEM,   101,   101,   101,   101 }, /* 63 */
    { ENTITY_ASSET_STATIC_ITEM,   102,   102,   102,   102 }, /* SEEDS_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   103,   103,   103,   103 }, /* 65 */
    { ENTITY_ASSET_STATIC_ITEM,   104,   104,   104,   104 }, /* 66 */
    { ENTITY_ASSET_STATIC_ITEM,   105,   105,   105,   105 }, /* 67 */
    { ENTITY_ASSET_STATIC_ITEM,   106,   106,   106,   106 }, /* 68 */
    { ENTITY_ASSET_STATIC_ITEM,   130,   130,   130,   130 }, /* 69 */
    { ENTITY_ASSET_STATIC_ITEM,   131,   131,   131,   131 }, /* 70 */
    { ENTITY_ASSET_STATIC_ITEM,   132,   132,   132,   132 }, /* 71 */
    { ENTITY_ASSET_STATIC_ITEM,   133,   133,   133,   133 }, /* MEDICINE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   134,   134,   134,   134 }, /* SHEARS_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   135,   135,   135,   135 }, /* 74 */
    { ENTITY_ASSET_STATIC_ITEM,   136,   136,   136,   136 }, /* 75 */
    { ENTITY_ASSET_STATIC_ITEM,   137,   137,   137,   137 }, /* 76 */
    { ENTITY_ASSET_STATIC_ITEM,   138,   138,   138,   138 }, /* 77 */
    { ENTITY_ASSET_STATIC_ITEM,   155,   155,   155,   155 }, /* 78 */
    { ENTITY_ASSET_STATIC_ITEM,   156,   156,   156,   156 }, /* 79 */
    { ENTITY_ASSET_STATIC_ITEM,    57,    57,    57,    57 }, /* RICE_CAKE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    58,    58,    58,    58 }, /* BREAD_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    59,    59,    59,    59 }, /* EGGS_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    60,    60,    60,    60 }, /* 83 */
    { ENTITY_ASSET_STATIC_ITEM,    61,    61,    61,    61 }, /* 84 */
    { ENTITY_ASSET_STATIC_ITEM,    62,    62,    62,    62 }, /* 85 */
    { ENTITY_ASSET_STATIC_ITEM,    63,    63,    63,    63 }, /* 86 */
    { ENTITY_ASSET_STATIC_ITEM,   210,   210,   210,   210 }, /* POWER_NUT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    64,    64,    64,    64 }, /* DOG_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    65,    65,    65,    65 }, /* 89 */
    { ENTITY_ASSET_STATIC_ITEM,    66,    66,    66,    66 }, /* 90 */
    { ENTITY_ASSET_STATIC_ITEM,    67,    67,    67,    67 }, /* 91 */
    { ENTITY_ASSET_STATIC_ITEM,    68,    68,    68,    68 }, /* 92 */
    { ENTITY_ASSET_STATIC_ITEM,    69,    69,    69,    69 }, /* 93 */
    { ENTITY_ASSET_STATIC_ITEM,    70,    70,    70,    70 }, /* 94 */
    { ENTITY_ASSET_STATIC_ITEM,    71,    71,    71,    71 }, /* 95 */
    { ENTITY_ASSET_STATIC_ITEM,    80,    80,    80,    80 }, /* CHICKEN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    81,    81,    81,    81 }, /* 97 */
    { ENTITY_ASSET_STATIC_ITEM,    82,    82,    82,    82 }, /* 98 */
    { ENTITY_ASSET_STATIC_ITEM,    83,    83,    83,    83 }, /* 99 */
    { ENTITY_ASSET_STATIC_ITEM,    84,    84,    84,    84 }, /* 100 */
    { ENTITY_ASSET_STATIC_ITEM,    85,    85,    85,    85 }, /* 101 */
    { ENTITY_ASSET_STATIC_ITEM,    86,    86,    86,    86 }, /* 102 */
    { ENTITY_ASSET_STATIC_ITEM,    87,    87,    87,    87 }, /* 103 */
    { ENTITY_ASSET_STATIC_ITEM,    88,    88,    88,    88 }, /* CHICK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    89,    89,    89,    89 }, /* 105 */
    { ENTITY_ASSET_STATIC_ITEM,    90,    90,    90,    90 }, /* 106 */
    { ENTITY_ASSET_STATIC_ITEM,    91,    91,    91,    91 }, /* 107 */
    { ENTITY_ASSET_STATIC_ITEM,    92,    92,    92,    92 }, /* 108 */
    { ENTITY_ASSET_STATIC_ITEM,    93,    93,    93,    93 }, /* 109 */
    { ENTITY_ASSET_STATIC_ITEM,    94,    94,    94,    94 }, /* 110 */
    { ENTITY_ASSET_STATIC_ITEM,    95,    95,    95,    95 }, /* 111 */
    { ENTITY_ASSET_STATIC_ITEM,   112,   112,   112,   112 }, /* EMPTY_BOTTLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   141,   141,   141,   141 }, /* BOTTLE_WITH_WATER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   109,   109,   109,   109 }, /* BOTTLE_WITH_WINE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   111,   111,   111,   111 }, /* 115 */
    { ENTITY_ASSET_STATIC_ITEM,   110,   110,   110,   110 }, /* 116 */
    { ENTITY_ASSET_STATIC_ITEM,   110,   110,   110,   110 }, /* 117 */
    { ENTITY_ASSET_STATIC_ITEM,   113,   113,   113,   113 }, /* BOTTLE_WITH_MILK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   110,   110,   110,   110 }, /* 119 */
    { ENTITY_ASSET_STATIC_ITEM,   109,   109,   109,   109 }, /* BOTTLE_WITH_TEA_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   109,   109,   109,   109 }, /* 121 */
    { ENTITY_ASSET_STATIC_ITEM,   110,   110,   110,   110 }, /* 122 */
    { ENTITY_ASSET_STATIC_ITEM,    72,    72,    72,    72 }, /* PUPPY_1_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    73,    73,    73,    73 }, /* 124 */
    { ENTITY_ASSET_STATIC_ITEM,    74,    74,    74,    74 }, /* 125 */
    { ENTITY_ASSET_STATIC_ITEM,    75,    75,    75,    75 }, /* 126 */
    { ENTITY_ASSET_STATIC_ITEM,    76,    76,    76,    76 }, /* 127 */
    { ENTITY_ASSET_STATIC_ITEM,    77,    77,    77,    77 }, /* 128 */
    { ENTITY_ASSET_STATIC_ITEM,    78,    78,    78,    78 }, /* 129 */
    { ENTITY_ASSET_STATIC_ITEM,    79,    79,    79,    79 }, /* 130 */
    { ENTITY_ASSET_STATIC_ITEM,   195,   195,   195,   195 }, /* CAT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   196,   196,   196,   196 }, /* 132 */
    { ENTITY_ASSET_STATIC_ITEM,   197,   197,   197,   197 }, /* 133 */
    { ENTITY_ASSET_STATIC_ITEM,   198,   198,   198,   198 }, /* 134 */
    { ENTITY_ASSET_STATIC_ITEM,   199,   199,   199,   199 }, /* 135 */
    { ENTITY_ASSET_STATIC_ITEM,   200,   200,   200,   200 }, /* 136 */
    { ENTITY_ASSET_STATIC_ITEM,   201,   201,   201,   201 }, /* 137 */
    { ENTITY_ASSET_STATIC_ITEM,   202,   202,   202,   202 }, /* 138 */
    { ENTITY_ASSET_STATIC_ITEM,   163,   163,   163,   163 }, /* FOX_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   164,   164,   164,   164 }, /* 140 */
    { ENTITY_ASSET_STATIC_ITEM,   165,   165,   165,   165 }, /* 141 */
    { ENTITY_ASSET_STATIC_ITEM,   166,   166,   166,   166 }, /* 142 */
    { ENTITY_ASSET_STATIC_ITEM,   167,   167,   167,   167 }, /* 143 */
    { ENTITY_ASSET_STATIC_ITEM,   168,   168,   168,   168 }, /* 144 */
    { ENTITY_ASSET_STATIC_ITEM,   169,   169,   169,   169 }, /* 145 */
    { ENTITY_ASSET_STATIC_ITEM,   170,   170,   170,   170 }, /* 146 */
    { ENTITY_ASSET_STATIC_ITEM,   171,   171,   171,   171 }, /* SQUIRREL_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   172,   172,   172,   172 }, /* 148 */
    { ENTITY_ASSET_STATIC_ITEM,   173,   173,   173,   173 }, /* 149 */
    { ENTITY_ASSET_STATIC_ITEM,   174,   174,   174,   174 }, /* 150 */
    { ENTITY_ASSET_STATIC_ITEM,   175,   175,   175,   175 }, /* 151 */
    { ENTITY_ASSET_STATIC_ITEM,   176,   176,   176,   176 }, /* 152 */
    { ENTITY_ASSET_STATIC_ITEM,   177,   177,   177,   177 }, /* 153 */
    { ENTITY_ASSET_STATIC_ITEM,   178,   178,   178,   178 }, /* 154 */
    { ENTITY_ASSET_STATIC_ITEM,   179,   179,   179,   179 }, /* RABBIT_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   180,   180,   180,   180 }, /* 156 */
    { ENTITY_ASSET_STATIC_ITEM,   181,   181,   181,   181 }, /* 157 */
    { ENTITY_ASSET_STATIC_ITEM,   182,   182,   182,   182 }, /* 158 */
    { ENTITY_ASSET_STATIC_ITEM,   183,   183,   183,   183 }, /* 159 */
    { ENTITY_ASSET_STATIC_ITEM,   184,   184,   184,   184 }, /* 160 */
    { ENTITY_ASSET_STATIC_ITEM,   185,   185,   185,   185 }, /* 161 */
    { ENTITY_ASSET_STATIC_ITEM,   186,   186,   186,   186 }, /* 162 */
    { ENTITY_ASSET_STATIC_ITEM,   187,   187,   187,   187 }, /* MONKEY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   188,   188,   188,   188 }, /* 164 */
    { ENTITY_ASSET_STATIC_ITEM,   189,   189,   189,   189 }, /* 165 */
    { ENTITY_ASSET_STATIC_ITEM,   190,   190,   190,   190 }, /* 166 */
    { ENTITY_ASSET_STATIC_ITEM,   191,   191,   191,   191 }, /* 167 */
    { ENTITY_ASSET_STATIC_ITEM,   192,   192,   192,   192 }, /* 168 */
    { ENTITY_ASSET_STATIC_ITEM,   193,   193,   193,   193 }, /* 169 */
    { ENTITY_ASSET_STATIC_ITEM,   194,   194,   194,   194 }, /* 170 */
    { ENTITY_ASSET_STATIC_ITEM,    64,    64,    64,    64 }, /* DOG_2_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,    65,    65,    65,    65 }, /* 172 */
    { ENTITY_ASSET_STATIC_ITEM,    66,    66,    66,    66 }, /* 173 */
    { ENTITY_ASSET_STATIC_ITEM,    67,    67,    67,    67 }, /* 174 */
    { ENTITY_ASSET_STATIC_ITEM,    68,    68,    68,    68 }, /* 175 */
    { ENTITY_ASSET_STATIC_ITEM,    69,    69,    69,    69 }, /* 176 */
    { ENTITY_ASSET_STATIC_ITEM,    70,    70,    70,    70 }, /* 177 */
    { ENTITY_ASSET_STATIC_ITEM,    71,    71,    71,    71 }, /* 178 */
    { ENTITY_ASSET_STATIC_ITEM,   203,   203,   203,   203 }, /* BUTTERFLY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   204,   204,   204,   204 }, /* LADYBUG_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   205,   205,   205,   205 }, /* CICADA_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   206,   206,   206,   206 }, /* HORNED_BEETLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   207,   207,   207,   207 }, /* STAG_BEETLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   208,   208,   208,   208 }, /* RED_DRAGONFLY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   209,   209,   209,   209 }, /* CRICKET_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   213,   213,   213,   213 }, /* BABY_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   214,   214,   214,   214 }, /* 187 */
    { ENTITY_ASSET_STATIC_ITEM,   215,   215,   215,   215 }, /* 188 */
    { ENTITY_ASSET_STATIC_ITEM,   216,   216,   216,   216 }, /* 189 */
    { ENTITY_ASSET_STATIC_ITEM,   217,   217,   217,   217 }, /* 190 */
    { ENTITY_ASSET_STATIC_ITEM,   218,   218,   218,   218 }, /* 191 */
    { ENTITY_ASSET_STATIC_ITEM,   219,   219,   219,   219 }, /* 192 */
    { ENTITY_ASSET_STATIC_ITEM,   220,   220,   220,   220 }, /* 193 */
    { ENTITY_ASSET_STATIC_ITEM,   221,   221,   221,   221 }, /* BABY_GROWN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   222,   222,   222,   222 }, /* 195 */
    { ENTITY_ASSET_STATIC_ITEM,   223,   223,   223,   223 }, /* 196 */
    { ENTITY_ASSET_STATIC_ITEM,   224,   224,   224,   224 }, /* 197 */
    { ENTITY_ASSET_STATIC_ITEM,   225,   225,   225,   225 }, /* 198 */
    { ENTITY_ASSET_STATIC_ITEM,   226,   226,   226,   226 }, /* 199 */
    { ENTITY_ASSET_STATIC_ITEM,   227,   227,   227,   227 }, /* 200 */
    { ENTITY_ASSET_STATIC_ITEM,   228,   228,   228,   228 }, /* 201 */
    { ENTITY_ASSET_STATIC_ITEM,   231,   231,   231,   231 }, /* LIBRARY_BOOK_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   234,   234,   234,   234 }, /* SICKLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   235,   235,   235,   235 }, /* SILVER_SICKLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   236,   236,   236,   236 }, /* GOLDEN_SICKLE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   237,   237,   237,   237 }, /* HOE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   238,   238,   238,   238 }, /* SILVER_HOE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   239,   239,   239,   239 }, /* GOLDEN_HOE_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   240,   240,   240,   240 }, /* AX_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   241,   241,   241,   241 }, /* SILVER_AX_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   242,   242,   242,   242 }, /* GOLDEN_AX_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   243,   243,   243,   243 }, /* HAMMER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   244,   244,   244,   244 }, /* SILVER_HAMMER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   245,   245,   245,   245 }, /* GOLDEN_HAMMER_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   246,   246,   246,   246 }, /* WATERING_CAN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   247,   247,   247,   247 }, /* SILVER_WATERING_CAN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   248,   248,   248,   248 }, /* GOLDEN_WATERING_CAN_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   144,   144,   144,   144 }, /* BROKEN_MUSIC_BOX_HELD_ITEM */
    { ENTITY_ASSET_STATIC_ITEM,   149,   149,   149,   149 }, /* 219 */
    { ENTITY_ASSET_STATIC_ITEM,   147,   147,   147,   147 }, /* 220 */
    { 0, 0, 0, 0, 0 }, /* 221 */
    { 0, 0, 0, 0, 0 }, /* 222 */
    { 0, 0, 0, 0, 0 }, /* 223 */
};

// entity palette index overrides (0xFFFF = use default)
u16 itemPaletteOverrides[] = {
    0xFFFF, /* 0 */
    0xFFFF, /* WEED_HELD_ITEM */
    0xFFFF, /* ROCK_HELD_ITEM */
    0xFFFF, /* LOG_HELD_ITEM */
    0xFFFF, /* MOONDROP_FLOWER_HELD_ITEM */
    0xFFFF, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
    0xFFFF, /* BLUE_MIST_FLOWER_HELD_ITEM */
    0xFFFF, /* CAKE_HELD_ITEM */
    0xFFFF, /* PIE_HELD_ITEM */
    0xFFFF, /* COOKIES_HELD_ITEM */
    0xFFFF, /* BLUE_FEATHER_HELD_ITEM */
    0xFFFF, /* DOOR_TO_HEAVEN_HELD_ITEM */
    0xFFFF, /* 12 */
    0xFFFF, /* TURNIP_HELD_ITEM */
    0xFFFF, /* POTATO_HELD_ITEM */
    0xFFFF, /* CABBAGE_HELD_ITEM */
    0xFFFF, /* TOMATO_HELD_ITEM */
    0xFFFF, /* CORN_HELD_ITEM */
    0xFFFF, /* EGGPLANT_HELD_ITEM */
    0xFFFF, /* STRAWBERRY_HELD_ITEM */
    0xFFFF, /* EGG_HELD_ITEM */
    0xFFFF, /* SMALL_MILK_HELD_ITEM */
    0xFFFF, /* MEDIUM_MILK_HELD_ITEM */
    0xFFFF, /* LARGE_MILK_HELD_ITEM */
    0xFFFF, /* GOLDEN_MILK_HELD_ITEM */
    0xFFFF, /* WOOL_HELD_ITEM */
    0xFFFF, /* HIGH_QUALITY_WOOL_HELD_ITEM */
    0xFFFF, /* WILD_GRAPES_HELD_ITEM */
    0xFFFF, /* VERYBERRY_HELD_ITEM */
    0xFFFF, /* TROPICAL_FRUIT_HELD_ITEM */
    0xFFFF, /* WALNUT_HELD_ITEM */
    0xFFFF, /* MUSHROOM_HELD_ITEM */
    0xFFFF, /* POISONOUS_MUSHROOM_HELD_ITEM */
    0xFFFF, /* BOOK_HELD_ITEM */
    0xFFFF, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
    0xFFFF, /* MEDICINAL_HERB_HELD_ITEM */
    0xFFFF, /* EDIBLE_HERB_HELD_ITEM */
    0xFFFF, /* SMALL_FISH_HELD_ITEM */
    0xFFFF, /* MEDIUM_FISH_HELD_ITEM */
    0xFFFF, /* LARGE_FISH_HELD_ITEM */
    0xFFFF, /* DUMPLING_HELD_ITEM */
    0xFFFF, /* COTTON_CANDY_HELD_ITEM */
    0xFFFF, /* FRIED_OCTOPUS_HELD_ITEM */
    0xFFFF, /* ROASTED_CORN_HELD_ITEM */
    0xFFFF, /* CANDY_HELD_ITEM */
    0xFFFF, /* CHOCOLATE_HELD_ITEM */
    0xFFFF, /* IRON_ORE_HELD_ITEM */
    0xFFFF, /* BLUE_ROCK_HELD_ITEM */
    0xFFFF, /* RARE_METAL_HELD_ITEM */
    0xFFFF, /* MOONLIGHT_STONE_HELD_ITEM */
    0xFFFF, /* PONTATA_ROOT_HELD_ITEM */
    0xFFFF, /* 51 */
    0xFFFF, /* 52 */
    0xFFFF, /* 53 */
    0xFFFF, /* 54 */
    0xFFFF, /* 55 */
    0xFFFF, /* 56 */
    0xFFFF, /* FODDER_HELD_ITEM */
    0xFFFF, /* 58 */
    0xFFFF, /* 59 */
    0xFFFF, /* 60 */
    0xFFFF, /* 61 */
    0xFFFF, /* 62 */
    0xFFFF, /* 63 */
    0xFFFF, /* SEEDS_HELD_ITEM */
    0xFFFF, /* 65 */
    0xFFFF, /* 66 */
    0xFFFF, /* 67 */
    0xFFFF, /* 68 */
    0xFFFF, /* 69 */
    0xFFFF, /* 70 */
    0xFFFF, /* 71 */
    0xFFFF, /* MEDICINE_HELD_ITEM */
    0xFFFF, /* SHEARS_HELD_ITEM */
    0xFFFF, /* 74 */
    0xFFFF, /* 75 */
    0xFFFF, /* 76 */
    0xFFFF, /* 77 */
    0xFFFF, /* 78 */
    0xFFFF, /* 79 */
    0xFFFF, /* RICE_CAKE_HELD_ITEM */
    0xFFFF, /* BREAD_HELD_ITEM */
    0xFFFF, /* EGGS_HELD_ITEM */
    0xFFFF, /* 83 */
    0xFFFF, /* 84 */
    0xFFFF, /* 85 */
    0xFFFF, /* 86 */
    0xFFFF, /* POWER_NUT_HELD_ITEM */
    0xFFFF, /* DOG_HELD_ITEM */
    0xFFFF, /* 89 */
    0xFFFF, /* 90 */
    0xFFFF, /* 91 */
    0xFFFF, /* 92 */
    0xFFFF, /* 93 */
    0xFFFF, /* 94 */
    0xFFFF, /* 95 */
    0xFFFF, /* CHICKEN_HELD_ITEM */
    0xFFFF, /* 97 */
    0xFFFF, /* 98 */
    0xFFFF, /* 99 */
    0xFFFF, /* 100 */
    0xFFFF, /* 101 */
    0xFFFF, /* 102 */
    0xFFFF, /* 103 */
    0xFFFF, /* CHICK_HELD_ITEM */
    0xFFFF, /* 105 */
    0xFFFF, /* 106 */
    0xFFFF, /* 107 */
    0xFFFF, /* 108 */
    0xFFFF, /* 109 */
    0xFFFF, /* 110 */
    0xFFFF, /* 111 */
    0xFFFF, /* EMPTY_BOTTLE_HELD_ITEM */
    0xFFFF, /* BOTTLE_WITH_WATER_HELD_ITEM */
    0xFFFF, /* BOTTLE_WITH_WINE_HELD_ITEM */
    0xFFFF, /* 115 */
    0xFFFF, /* 116 */
    0xFFFF, /* 117 */
    0xFFFF, /* BOTTLE_WITH_MILK_HELD_ITEM */
    0xFFFF, /* 119 */
    0xFFFF, /* BOTTLE_WITH_TEA_HELD_ITEM */
    0xFFFF, /* 121 */
    0xFFFF, /* 122 */
    0xFFFF, /* PUPPY_1_HELD_ITEM */
    0xFFFF, /* 124 */
    0xFFFF, /* 125 */
    0xFFFF, /* 126 */
    0xFFFF, /* 127 */
    0xFFFF, /* 128 */
    0xFFFF, /* 129 */
    0xFFFF, /* 130 */
    0xFFFF, /* CAT_HELD_ITEM */
    0xFFFF, /* 132 */
    0xFFFF, /* 133 */
    0xFFFF, /* 134 */
    0xFFFF, /* 135 */
    0xFFFF, /* 136 */
    0xFFFF, /* 137 */
    0xFFFF, /* 138 */
    0xFFFF, /* FOX_HELD_ITEM */
    0xFFFF, /* 140 */
    0xFFFF, /* 141 */
    0xFFFF, /* 142 */
    0xFFFF, /* 143 */
    0xFFFF, /* 144 */
    0xFFFF, /* 145 */
    0xFFFF, /* 146 */
    0xFFFF, /* SQUIRREL_HELD_ITEM */
    0xFFFF, /* 148 */
    0xFFFF, /* 149 */
    0xFFFF, /* 150 */
    0xFFFF, /* 151 */
    0xFFFF, /* 152 */
    0xFFFF, /* 153 */
    0xFFFF, /* 154 */
    0xFFFF, /* RABBIT_HELD_ITEM */
    0xFFFF, /* 156 */
    0xFFFF, /* 157 */
    0xFFFF, /* 158 */
    0xFFFF, /* 159 */
    0xFFFF, /* 160 */
    0xFFFF, /* 161 */
    0xFFFF, /* 162 */
    0xFFFF, /* MONKEY_HELD_ITEM */
    0xFFFF, /* 164 */
    0xFFFF, /* 165 */
    0xFFFF, /* 166 */
    0xFFFF, /* 167 */
    0xFFFF, /* 168 */
    0xFFFF, /* 169 */
    0xFFFF, /* 170 */
       150, /* DOG_2_HELD_ITEM */
       150, /* 172 */
       150, /* 173 */
       150, /* 174 */
       150, /* 175 */
       150, /* 176 */
       150, /* 177 */
       150, /* 178 */
    0xFFFF, /* BUTTERFLY_HELD_ITEM */
    0xFFFF, /* LADYBUG_HELD_ITEM */
    0xFFFF, /* CICADA_HELD_ITEM */
    0xFFFF, /* HORNED_BEETLE_HELD_ITEM */
    0xFFFF, /* STAG_BEETLE_HELD_ITEM */
    0xFFFF, /* RED_DRAGONFLY_HELD_ITEM */
    0xFFFF, /* CRICKET_HELD_ITEM */
    0xFFFF, /* BABY_HELD_ITEM */
    0xFFFF, /* 187 */
    0xFFFF, /* 188 */
    0xFFFF, /* 189 */
    0xFFFF, /* 190 */
    0xFFFF, /* 191 */
    0xFFFF, /* 192 */
    0xFFFF, /* 193 */
    0xFFFF, /* BABY_GROWN_HELD_ITEM */
    0xFFFF, /* 195 */
    0xFFFF, /* 196 */
    0xFFFF, /* 197 */
    0xFFFF, /* 198 */
    0xFFFF, /* 199 */
    0xFFFF, /* 200 */
    0xFFFF, /* 201 */
    0xFFFF, /* LIBRARY_BOOK_HELD_ITEM */
    0xFFFF, /* SICKLE_HELD_ITEM */
    0xFFFF, /* SILVER_SICKLE_HELD_ITEM */
    0xFFFF, /* GOLDEN_SICKLE_HELD_ITEM */
    0xFFFF, /* HOE_HELD_ITEM */
    0xFFFF, /* SILVER_HOE_HELD_ITEM */
    0xFFFF, /* GOLDEN_HOE_HELD_ITEM */
    0xFFFF, /* AX_HELD_ITEM */
    0xFFFF, /* SILVER_AX_HELD_ITEM */
    0xFFFF, /* GOLDEN_AX_HELD_ITEM */
    0xFFFF, /* HAMMER_HELD_ITEM */
    0xFFFF, /* SILVER_HAMMER_HELD_ITEM */
    0xFFFF, /* GOLDEN_HAMMER_HELD_ITEM */
    0xFFFF, /* WATERING_CAN_HELD_ITEM */
    0xFFFF, /* SILVER_WATERING_CAN_HELD_ITEM */
    0xFFFF, /* GOLDEN_WATERING_CAN_HELD_ITEM */
    0xFFFF, /* BROKEN_MUSIC_BOX_HELD_ITEM */
    0xFFFF, /* 219 */
    0xFFFF, /* 220 */
        0, /* 221 */
        0, /* 222 */
        0, /* 223 */
};

u8 heldItemDialogueItemIndices[] = {
     0, /* 0 */
     HELD_ITEM_DIALOGUE_WEED, /* WEED_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ROCK, /* ROCK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_LOG, /* LOG_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MOONDROP_FLOWER, /* MOONDROP_FLOWER_HELD_ITEM */
     HELD_ITEM_DIALOGUE_PINK_CAT_MINT_FLOWER, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
     0, /* BLUE_MIST_FLOWER_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CAKE, /* CAKE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_PIE, /* PIE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_COOKIES, /* COOKIES_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BLUE_FEATHER, /* BLUE_FEATHER_HELD_ITEM */
     0, /* DOOR_TO_HEAVEN_HELD_ITEM */
     0, /* 12 */
     HELD_ITEM_DIALOGUE_TURNIP, /* TURNIP_HELD_ITEM */
     HELD_ITEM_DIALOGUE_POTATO, /* POTATO_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CABBAGE, /* CABBAGE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_TOMATO, /* TOMATO_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CORN, /* CORN_HELD_ITEM */
     HELD_ITEM_DIALOGUE_EGGPLANT, /* EGGPLANT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_STRAWBERRY, /* STRAWBERRY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_EGG, /* EGG_HELD_ITEM */
     HELD_ITEM_DIALOGUE_SMALL_MILK, /* SMALL_MILK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MEDIUM_MILK, /* MEDIUM_MILK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_LARGE_MILK, /* LARGE_MILK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_GOLDEN_MILK, /* GOLDEN_MILK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_WOOL, /* WOOL_HELD_ITEM */
     HELD_ITEM_DIALOGUE_HIGH_QUALITY_WOOL, /* HIGH_QUALITY_WOOL_HELD_ITEM */
     HELD_ITEM_DIALOGUE_WILD_GRAPES, /* WILD_GRAPES_HELD_ITEM */
     HELD_ITEM_DIALOGUE_VERYBERRY, /* VERYBERRY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_TROPICAL_FRUIT, /* TROPICAL_FRUIT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_WALNUT, /* WALNUT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MUSHROOM, /* MUSHROOM_HELD_ITEM */
     HELD_ITEM_DIALOGUE_POISONOUS_MUSHROOM, /* POISONOUS_MUSHROOM_HELD_ITEM */
     0, /* BOOK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BERRY_OF_THE_FULLMOON, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MEDICINAL_HERB, /* MEDICINAL_HERB_HELD_ITEM */
     HELD_ITEM_DIALOGUE_EDIBLE_HERB, /* EDIBLE_HERB_HELD_ITEM */
     HELD_ITEM_DIALOGUE_SMALL_FISH, /* SMALL_FISH_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MEDIUM_FISH, /* MEDIUM_FISH_HELD_ITEM */
     HELD_ITEM_DIALOGUE_LARGE_FISH, /* LARGE_FISH_HELD_ITEM */
     HELD_ITEM_DIALOGUE_DUMPLING, /* DUMPLING_HELD_ITEM */
     HELD_ITEM_DIALOGUE_COTTON_CANDY, /* COTTON_CANDY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_FRIED_OCTUPUS, /* FRIED_OCTOPUS_HELD_ITEM */
     0, /* ROASTED_CORN_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CANDY, /* CANDY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CHOCOLATE, /* CHOCOLATE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_IRON_ORE, /* IRON_ORE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BLUE_ROCK, /* BLUE_ROCK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_RARE_METAL, /* RARE_METAL_HELD_ITEM */
     HELD_ITEM_DIALOGUE_MOONLIGHT_STONE, /* MOONLIGHT_STONE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_PONTATA_ROOT, /* PONTATA_ROOT_HELD_ITEM */
     0, /* 51 */
     0, /* 52 */
     0, /* 53 */
     0, /* 54 */
     0, /* 55 */
     0, /* 56 */
     HELD_ITEM_DIALOGUE_FODDER, /* FODDER_HELD_ITEM */
     0, /* 58 */
     0, /* 59 */
     0, /* 60 */
     0, /* 61 */
     0, /* 62 */
     0, /* 63 */
     0, /* SEEDS_HELD_ITEM */
     0, /* 65 */
     0, /* 66 */
     0, /* 67 */
     0, /* 68 */
     0, /* 69 */
     0, /* 70 */
     0, /* 71 */
     0, /* MEDICINE_HELD_ITEM */
     0, /* SHEARS_HELD_ITEM */
     0, /* 74 */
     0, /* 75 */
     0, /* 76 */
     0, /* 77 */
     0, /* 78 */
     0, /* 79 */
     0, /* RICE_CAKE_HELD_ITEM */
     0, /* BREAD_HELD_ITEM */
     0, /* EGGS_HELD_ITEM */
     0, /* 83 */
     0, /* 84 */
     0, /* 85 */
     0, /* 86 */
     0, /* POWER_NUT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_DOG, /* DOG_HELD_ITEM */
     HELD_ITEM_DIALOGUE_DOG, /* 89 */
     HELD_ITEM_DIALOGUE_DOG, /* 90 */
     HELD_ITEM_DIALOGUE_DOG, /* 91 */
     HELD_ITEM_DIALOGUE_DOG, /* 92 */
     HELD_ITEM_DIALOGUE_DOG, /* 93 */
     HELD_ITEM_DIALOGUE_DOG, /* 94 */
     HELD_ITEM_DIALOGUE_DOG, /* 95 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* CHICKEN_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 97 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 98 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 99 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 100 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 101 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 102 */
     HELD_ITEM_DIALOGUE_CHICKEN, /* 103 */
     HELD_ITEM_DIALOGUE_CHICK, /* CHICK_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CHICK, /* 105 */
     HELD_ITEM_DIALOGUE_CHICK, /* 106 */
     HELD_ITEM_DIALOGUE_CHICK, /* 107 */
     HELD_ITEM_DIALOGUE_CHICK, /* 108 */
     HELD_ITEM_DIALOGUE_CHICK, /* 109 */
     HELD_ITEM_DIALOGUE_CHICK, /* 110 */
     HELD_ITEM_DIALOGUE_CHICK, /* 111 */
     0, /* EMPTY_BOTTLE_HELD_ITEM */
     0, /* BOTTLE_WITH_WATER_HELD_ITEM */
     0, /* BOTTLE_WITH_WINE_HELD_ITEM */
     0, /* 115 */
     0, /* 116 */
     0, /* 117 */
     0, /* BOTTLE_WITH_MILK_HELD_ITEM */
     0, /* 119 */
     0, /* BOTTLE_WITH_TEA_HELD_ITEM */
     0, /* 121 */
     0, /* 122 */
     HELD_ITEM_DIALOGUE_PUPPY, /* PUPPY_1_HELD_ITEM */
     HELD_ITEM_DIALOGUE_PUPPY, /* 124 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 125 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 126 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 127 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 128 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 129 */
     HELD_ITEM_DIALOGUE_PUPPY, /* 130 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* CAT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 132 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 133 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 134 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 135 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 136 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 137 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 138 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* FOX_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 140 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 141 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 142 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 143 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 144 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 145 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 146 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* SQUIRREL_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 148 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 149 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 150 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 151 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 152 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 153 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 154 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* RABBIT_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 156 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 157 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 158 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 159 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 160 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 161 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 162 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* MONKEY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 164 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 165 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 166 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 167 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 168 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 169 */
     HELD_ITEM_DIALOGUE_ANIMAL, /* 170 */
     HELD_ITEM_DIALOGUE_DOG_2, /* DOG_2_HELD_ITEM */
     HELD_ITEM_DIALOGUE_DOG_2, /* 172 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 173 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 174 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 175 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 176 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 177 */
     HELD_ITEM_DIALOGUE_DOG_2, /* 178 */
     HELD_ITEM_DIALOGUE_BUTTERFLY, /* BUTTERFLY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_LADYBUG, /* LADYBUG_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CICADA, /* CICADA_HELD_ITEM */
     HELD_ITEM_DIALOGUE_HORNED_BEETLE, /* HORNED_BEETLE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_STAG_BEETLE, /* STAG_BEETLE_HELD_ITEM */
     HELD_ITEM_DIALOGUE_RED_DRAGONFLY, /* RED_DRAGONFLY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_CRICKET, /* CRICKET_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BABY, /* BABY_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BABY, /* 187 */
     HELD_ITEM_DIALOGUE_BABY, /* 188 */
     HELD_ITEM_DIALOGUE_BABY, /* 189 */
     HELD_ITEM_DIALOGUE_BABY, /* 190 */
     HELD_ITEM_DIALOGUE_BABY, /* 191 */
     HELD_ITEM_DIALOGUE_BABY, /* 192 */
     HELD_ITEM_DIALOGUE_BABY, /* 193 */
     HELD_ITEM_DIALOGUE_BABY, /* BABY_GROWN_HELD_ITEM */
     HELD_ITEM_DIALOGUE_BABY, /* 195 */
     HELD_ITEM_DIALOGUE_BABY, /* 196 */
     HELD_ITEM_DIALOGUE_BABY, /* 197 */
     HELD_ITEM_DIALOGUE_BABY, /* 198 */
     HELD_ITEM_DIALOGUE_BABY, /* 199 */
     HELD_ITEM_DIALOGUE_BABY, /* 200 */
     HELD_ITEM_DIALOGUE_BABY, /* 201 */
     0, /* LIBRARY_BOOK_HELD_ITEM */
     0, /* SICKLE_HELD_ITEM */
     0, /* SILVER_SICKLE_HELD_ITEM */
     0, /* GOLDEN_SICKLE_HELD_ITEM */
     0, /* HOE_HELD_ITEM */
     0, /* SILVER_HOE_HELD_ITEM */
     0, /* GOLDEN_HOE_HELD_ITEM */
     0, /* AX_HELD_ITEM */
     0, /* SILVER_AX_HELD_ITEM */
     0, /* GOLDEN_AX_HELD_ITEM */
     0, /* HAMMER_HELD_ITEM */
     0, /* SILVER_HAMMER_HELD_ITEM */
     0, /* GOLDEN_HAMMER_HELD_ITEM */
     0, /* WATERING_CAN_HELD_ITEM */
     0, /* SILVER_WATERING_CAN_HELD_ITEM */
     0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
     0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
     0, /* 219 */
     0, /* 220 */
     0, /* 221 */
     0, /* 222 */
     0, /* 223 */
};

u16 itemTextIndices[] = {
       0, /* 0 */
     315, /* WEED_HELD_ITEM */
     314, /* ROCK_HELD_ITEM */
     309, /* LOG_HELD_ITEM */
     285, /* MOONDROP_FLOWER_HELD_ITEM */
     286, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
       0, /* BLUE_MIST_FLOWER_HELD_ITEM */
     287, /* CAKE_HELD_ITEM */
     288, /* PIE_HELD_ITEM */
     289, /* COOKIES_HELD_ITEM */
     317, /* BLUE_FEATHER_HELD_ITEM */
       0, /* DOOR_TO_HEAVEN_HELD_ITEM */
       0, /* 12 */
     273, /* TURNIP_HELD_ITEM */
     274, /* POTATO_HELD_ITEM */
     275, /* CABBAGE_HELD_ITEM */
     276, /* TOMATO_HELD_ITEM */
     277, /* CORN_HELD_ITEM */
     278, /* EGGPLANT_HELD_ITEM */
     279, /* STRAWBERRY_HELD_ITEM */
     280, /* EGG_HELD_ITEM */
     281, /* SMALL_MILK_HELD_ITEM */
     282, /* MEDIUM_MILK_HELD_ITEM */
     283, /* LARGE_MILK_HELD_ITEM */
     284, /* GOLDEN_MILK_HELD_ITEM */
     290, /* WOOL_HELD_ITEM */
     291, /* HIGH_QUALITY_WOOL_HELD_ITEM */
     292, /* WILD_GRAPES_HELD_ITEM */
     293, /* VERYBERRY_HELD_ITEM */
     294, /* TROPICAL_FRUIT_HELD_ITEM */
     295, /* WALNUT_HELD_ITEM */
     296, /* MUSHROOM_HELD_ITEM */
     316, /* POISONOUS_MUSHROOM_HELD_ITEM */
       0, /* BOOK_HELD_ITEM */
     297, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
     299, /* MEDICINAL_HERB_HELD_ITEM */
     300, /* EDIBLE_HERB_HELD_ITEM */
     301, /* SMALL_FISH_HELD_ITEM */
     302, /* MEDIUM_FISH_HELD_ITEM */
     303, /* LARGE_FISH_HELD_ITEM */
     298, /* DUMPLING_HELD_ITEM */
     304, /* COTTON_CANDY_HELD_ITEM */
     305, /* FRIED_OCTOPUS_HELD_ITEM */
     334, /* ROASTED_CORN_HELD_ITEM */
     307, /* CANDY_HELD_ITEM */
     306, /* CHOCOLATE_HELD_ITEM */
     310, /* IRON_ORE_HELD_ITEM */
     312, /* BLUE_ROCK_HELD_ITEM */
     311, /* RARE_METAL_HELD_ITEM */
     313, /* MOONLIGHT_STONE_HELD_ITEM */
     333, /* PONTATA_ROOT_HELD_ITEM */
       0, /* 51 */
       0, /* 52 */
     335, /* 53 */
       0, /* 54 */
       0, /* 55 */
       0, /* 56 */
     308, /* FODDER_HELD_ITEM */
       0, /* 58 */
       0, /* 59 */
       0, /* 60 */
       0, /* 61 */
       0, /* 62 */
       0, /* 63 */
       0, /* SEEDS_HELD_ITEM */
       0, /* 65 */
       0, /* 66 */
       0, /* 67 */
       0, /* 68 */
       0, /* 69 */
       0, /* 70 */
       0, /* 71 */
       0, /* MEDICINE_HELD_ITEM */
       0, /* SHEARS_HELD_ITEM */
       0, /* 74 */
       0, /* 75 */
       0, /* 76 */
       0, /* 77 */
       0, /* 78 */
       0, /* 79 */
       0, /* RICE_CAKE_HELD_ITEM */
       0, /* BREAD_HELD_ITEM */
       0, /* EGGS_HELD_ITEM */
       0, /* 83 */
       0, /* 84 */
       0, /* 85 */
       0, /* 86 */
       0, /* POWER_NUT_HELD_ITEM */
     318, /* DOG_HELD_ITEM */
     318, /* 89 */
     318, /* 90 */
     318, /* 91 */
     318, /* 92 */
     318, /* 93 */
     318, /* 94 */
     318, /* 95 */
       0, /* CHICKEN_HELD_ITEM */
       0, /* 97 */
       0, /* 98 */
       0, /* 99 */
       0, /* 100 */
       0, /* 101 */
       0, /* 102 */
       0, /* 103 */
       0, /* CHICK_HELD_ITEM */
       0, /* 105 */
       0, /* 106 */
       0, /* 107 */
       0, /* 108 */
       0, /* 109 */
       0, /* 110 */
       0, /* 111 */
       0, /* EMPTY_BOTTLE_HELD_ITEM */
       0, /* BOTTLE_WITH_WATER_HELD_ITEM */
       0, /* BOTTLE_WITH_WINE_HELD_ITEM */
       0, /* 115 */
       0, /* 116 */
       0, /* 117 */
       0, /* BOTTLE_WITH_MILK_HELD_ITEM */
       0, /* 119 */
       0, /* BOTTLE_WITH_TEA_HELD_ITEM */
       0, /* 121 */
       0, /* 122 */
     336, /* PUPPY_1_HELD_ITEM */
     336, /* 124 */
     336, /* 125 */
     336, /* 126 */
     336, /* 127 */
     336, /* 128 */
     336, /* 129 */
     336, /* 130 */
     330, /* CAT_HELD_ITEM */
     330, /* 132 */
     330, /* 133 */
     330, /* 134 */
     330, /* 135 */
     330, /* 136 */
     330, /* 137 */
     330, /* 138 */
     329, /* FOX_HELD_ITEM */
     329, /* 140 */
     329, /* 141 */
     329, /* 142 */
     329, /* 143 */
     329, /* 144 */
     329, /* 145 */
     329, /* 146 */
     331, /* SQUIRREL_HELD_ITEM */
     331, /* 148 */
     331, /* 149 */
     331, /* 150 */
     331, /* 151 */
     331, /* 152 */
     331, /* 153 */
     331, /* 154 */
     328, /* RABBIT_HELD_ITEM */
     328, /* 156 */
     328, /* 157 */
     328, /* 158 */
     328, /* 159 */
     328, /* 160 */
     328, /* 161 */
     328, /* 162 */
     332, /* MONKEY_HELD_ITEM */
     332, /* 164 */
     332, /* 165 */
     332, /* 166 */
     332, /* 167 */
     332, /* 168 */
     332, /* 169 */
     332, /* 170 */
     337, /* DOG_2_HELD_ITEM */
     337, /* 172 */
     337, /* 173 */
     337, /* 174 */
     337, /* 175 */
     337, /* 176 */
     337, /* 177 */
     337, /* 178 */
     324, /* BUTTERFLY_HELD_ITEM */
     325, /* LADYBUG_HELD_ITEM */
     323, /* CICADA_HELD_ITEM */
     320, /* HORNED_BEETLE_HELD_ITEM */
     321, /* STAG_BEETLE_HELD_ITEM */
     326, /* RED_DRAGONFLY_HELD_ITEM */
     327, /* CRICKET_HELD_ITEM */
     319, /* BABY_HELD_ITEM */
     319, /* 187 */
     319, /* 188 */
     319, /* 189 */
     319, /* 190 */
     319, /* 191 */
     319, /* 192 */
     319, /* 193 */
     319, /* BABY_GROWN_HELD_ITEM */
     319, /* 195 */
     319, /* 196 */
     319, /* 197 */
     319, /* 198 */
     319, /* 199 */
     319, /* 200 */
     319, /* 201 */
       0, /* LIBRARY_BOOK_HELD_ITEM */
       0, /* SICKLE_HELD_ITEM */
       0, /* SILVER_SICKLE_HELD_ITEM */
       0, /* GOLDEN_SICKLE_HELD_ITEM */
       0, /* HOE_HELD_ITEM */
       0, /* SILVER_HOE_HELD_ITEM */
       0, /* GOLDEN_HOE_HELD_ITEM */
       0, /* AX_HELD_ITEM */
       0, /* SILVER_AX_HELD_ITEM */
       0, /* GOLDEN_AX_HELD_ITEM */
       0, /* HAMMER_HELD_ITEM */
       0, /* SILVER_HAMMER_HELD_ITEM */
       0, /* GOLDEN_HAMMER_HELD_ITEM */
       0, /* WATERING_CAN_HELD_ITEM */
       0, /* SILVER_WATERING_CAN_HELD_ITEM */
       0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
       0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
       0, /* 219 */
       0, /* 220 */
       0, /* 221 */
       0, /* 222 */
       0, /* 223 */
};

u16 itemShippingValues[] = {
       0, /* 0 */
       0, /* WEED_HELD_ITEM */
       0, /* ROCK_HELD_ITEM */
       0, /* LOG_HELD_ITEM */
       0, /* MOONDROP_FLOWER_HELD_ITEM */
       0, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
       0, /* BLUE_MIST_FLOWER_HELD_ITEM */
       0, /* CAKE_HELD_ITEM */
       0, /* PIE_HELD_ITEM */
       0, /* COOKIES_HELD_ITEM */
       0, /* BLUE_FEATHER_HELD_ITEM */
       0, /* DOOR_TO_HEAVEN_HELD_ITEM */
       0, /* 12 */
      60, /* TURNIP_HELD_ITEM */
      80, /* POTATO_HELD_ITEM */
      90, /* CABBAGE_HELD_ITEM */
      90, /* TOMATO_HELD_ITEM */
     120, /* CORN_HELD_ITEM */
      60, /* EGGPLANT_HELD_ITEM */
     150, /* STRAWBERRY_HELD_ITEM */
      50, /* EGG_HELD_ITEM */
     100, /* SMALL_MILK_HELD_ITEM */
     150, /* MEDIUM_MILK_HELD_ITEM */
     300, /* LARGE_MILK_HELD_ITEM */
     500, /* GOLDEN_MILK_HELD_ITEM */
     900, /* WOOL_HELD_ITEM */
    1800, /* HIGH_QUALITY_WOOL_HELD_ITEM */
      50, /* WILD_GRAPES_HELD_ITEM */
      40, /* VERYBERRY_HELD_ITEM */
      70, /* TROPICAL_FRUIT_HELD_ITEM */
      40, /* WALNUT_HELD_ITEM */
      60, /* MUSHROOM_HELD_ITEM */
     100, /* POISONOUS_MUSHROOM_HELD_ITEM */
       0, /* BOOK_HELD_ITEM */
     300, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
      70, /* MEDICINAL_HERB_HELD_ITEM */
      30, /* EDIBLE_HERB_HELD_ITEM */
      30, /* SMALL_FISH_HELD_ITEM */
     100, /* MEDIUM_FISH_HELD_ITEM */
     180, /* LARGE_FISH_HELD_ITEM */
       0, /* DUMPLING_HELD_ITEM */
       0, /* COTTON_CANDY_HELD_ITEM */
       0, /* FRIED_OCTOPUS_HELD_ITEM */
       0, /* ROASTED_CORN_HELD_ITEM */
       0, /* CANDY_HELD_ITEM */
       0, /* CHOCOLATE_HELD_ITEM */
     100, /* IRON_ORE_HELD_ITEM */
     700, /* BLUE_ROCK_HELD_ITEM */
    1000, /* RARE_METAL_HELD_ITEM */
     500, /* MOONLIGHT_STONE_HELD_ITEM */
     800, /* PONTATA_ROOT_HELD_ITEM */
       0, /* 51 */
       0, /* 52 */
       0, /* 53 */
       0, /* 54 */
       0, /* 55 */
       0, /* 56 */
       0, /* FODDER_HELD_ITEM */
       0, /* 58 */
       0, /* 59 */
       0, /* 60 */
       0, /* 61 */
       0, /* 62 */
       0, /* 63 */
       0, /* SEEDS_HELD_ITEM */
       0, /* 65 */
       0, /* 66 */
       0, /* 67 */
       0, /* 68 */
       0, /* 69 */
       0, /* 70 */
       0, /* 71 */
       0, /* MEDICINE_HELD_ITEM */
       0, /* SHEARS_HELD_ITEM */
       0, /* 74 */
       0, /* 75 */
       0, /* 76 */
       0, /* 77 */
       0, /* 78 */
       0, /* 79 */
       0, /* RICE_CAKE_HELD_ITEM */
       0, /* BREAD_HELD_ITEM */
       0, /* EGGS_HELD_ITEM */
       0, /* 83 */
       0, /* 84 */
       0, /* 85 */
       0, /* 86 */
       0, /* POWER_NUT_HELD_ITEM */
       0, /* DOG_HELD_ITEM */
       0, /* 89 */
       0, /* 90 */
       0, /* 91 */
       0, /* 92 */
       0, /* 93 */
       0, /* 94 */
       0, /* 95 */
       0, /* CHICKEN_HELD_ITEM */
       0, /* 97 */
       0, /* 98 */
       0, /* 99 */
       0, /* 100 */
       0, /* 101 */
       0, /* 102 */
       0, /* 103 */
       0, /* CHICK_HELD_ITEM */
       0, /* 105 */
       0, /* 106 */
       0, /* 107 */
       0, /* 108 */
       0, /* 109 */
       0, /* 110 */
       0, /* 111 */
       0, /* EMPTY_BOTTLE_HELD_ITEM */
       0, /* BOTTLE_WITH_WATER_HELD_ITEM */
       0, /* BOTTLE_WITH_WINE_HELD_ITEM */
       0, /* 115 */
       0, /* 116 */
       0, /* 117 */
       0, /* BOTTLE_WITH_MILK_HELD_ITEM */
       0, /* 119 */
       0, /* BOTTLE_WITH_TEA_HELD_ITEM */
       0, /* 121 */
       0, /* 122 */
       0, /* PUPPY_1_HELD_ITEM */
       0, /* 124 */
       0, /* 125 */
       0, /* 126 */
       0, /* 127 */
       0, /* 128 */
       0, /* 129 */
       0, /* 130 */
       0, /* CAT_HELD_ITEM */
       0, /* 132 */
       0, /* 133 */
       0, /* 134 */
       0, /* 135 */
       0, /* 136 */
       0, /* 137 */
       0, /* 138 */
       0, /* FOX_HELD_ITEM */
       0, /* 140 */
       0, /* 141 */
       0, /* 142 */
       0, /* 143 */
       0, /* 144 */
       0, /* 145 */
       0, /* 146 */
       0, /* SQUIRREL_HELD_ITEM */
       0, /* 148 */
       0, /* 149 */
       0, /* 150 */
       0, /* 151 */
       0, /* 152 */
       0, /* 153 */
       0, /* 154 */
       0, /* RABBIT_HELD_ITEM */
       0, /* 156 */
       0, /* 157 */
       0, /* 158 */
       0, /* 159 */
       0, /* 160 */
       0, /* 161 */
       0, /* 162 */
       0, /* MONKEY_HELD_ITEM */
       0, /* 164 */
       0, /* 165 */
       0, /* 166 */
       0, /* 167 */
       0, /* 168 */
       0, /* 169 */
       0, /* 170 */
       0, /* DOG_2_HELD_ITEM */
       0, /* 172 */
       0, /* 173 */
       0, /* 174 */
       0, /* 175 */
       0, /* 176 */
       0, /* 177 */
       0, /* 178 */
       0, /* BUTTERFLY_HELD_ITEM */
       0, /* LADYBUG_HELD_ITEM */
       0, /* CICADA_HELD_ITEM */
       0, /* HORNED_BEETLE_HELD_ITEM */
       0, /* STAG_BEETLE_HELD_ITEM */
       0, /* RED_DRAGONFLY_HELD_ITEM */
       0, /* CRICKET_HELD_ITEM */
       0, /* BABY_HELD_ITEM */
       0, /* 187 */
       0, /* 188 */
       0, /* 189 */
       0, /* 190 */
       0, /* 191 */
       0, /* 192 */
       0, /* 193 */
       0, /* BABY_GROWN_HELD_ITEM */
       0, /* 195 */
       0, /* 196 */
       0, /* 197 */
       0, /* 198 */
       0, /* 199 */
       0, /* 200 */
       0, /* 201 */
       0, /* LIBRARY_BOOK_HELD_ITEM */
       0, /* SICKLE_HELD_ITEM */
       0, /* SILVER_SICKLE_HELD_ITEM */
       0, /* GOLDEN_SICKLE_HELD_ITEM */
       0, /* HOE_HELD_ITEM */
       0, /* SILVER_HOE_HELD_ITEM */
       0, /* GOLDEN_HOE_HELD_ITEM */
       0, /* AX_HELD_ITEM */
       0, /* SILVER_AX_HELD_ITEM */
       0, /* GOLDEN_AX_HELD_ITEM */
       0, /* HAMMER_HELD_ITEM */
       0, /* SILVER_HAMMER_HELD_ITEM */
       0, /* GOLDEN_HAMMER_HELD_ITEM */
       0, /* WATERING_CAN_HELD_ITEM */
       0, /* SILVER_WATERING_CAN_HELD_ITEM */
       0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
       0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
       0, /* 219 */
       0, /* 220 */
       0, /* 221 */
       0, /* 222 */
       0, /* 223 */
};

u16 itemFlags[] = {
    0, /* 0 */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* WEED_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_PLACEABLE_ON_GROUND | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* ROCK_HELD_ITEM */
    ITEM_LUMBER_STORABLE | ITEM_CABINET_STORABLE | ITEM_PLACEABLE_ON_GROUND | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* LOG_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* MOONDROP_FLOWER_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
    0, /* BLUE_MIST_FLOWER_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* CAKE_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* PIE_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* COOKIES_HELD_ITEM */
    0, /* BLUE_FEATHER_HELD_ITEM */
    0, /* DOOR_TO_HEAVEN_HELD_ITEM */
    0, /* 12 */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* TURNIP_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* POTATO_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* CABBAGE_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* TOMATO_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* CORN_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* EGGPLANT_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* STRAWBERRY_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_FREEZER_STORABLE | ITEM_INCUBATOR_PLACEABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* EGG_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* SMALL_MILK_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* MEDIUM_MILK_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* LARGE_MILK_HELD_ITEM */
    ITEM_HARVEST_GODDESS_OFFERABLE | ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* GOLDEN_MILK_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* WOOL_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* HIGH_QUALITY_WOOL_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* WILD_GRAPES_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* VERYBERRY_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* TROPICAL_FRUIT_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* WALNUT_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* MUSHROOM_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* POISONOUS_MUSHROOM_HELD_ITEM */
    0, /* BOOK_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* MEDICINAL_HERB_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* EDIBLE_HERB_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* SMALL_FISH_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* MEDIUM_FISH_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* LARGE_FISH_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* DUMPLING_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* COTTON_CANDY_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* FRIED_OCTOPUS_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_EATABLE, /* ROASTED_CORN_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* CANDY_HELD_ITEM */
    ITEM_FREEZER_STORABLE | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE | ITEM_EATABLE, /* CHOCOLATE_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* IRON_ORE_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* BLUE_ROCK_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* RARE_METAL_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* MOONLIGHT_STONE_HELD_ITEM */
    ITEM_CABINET_STORABLE | ITEM_THROWABLE | ITEM_SHIPPABLE | ITEM_RUCKSACK_STORABLE, /* PONTATA_ROOT_HELD_ITEM */
    0, /* 51 */
    0, /* 52 */
    0, /* 53 */
    0, /* 54 */
    0, /* 55 */
    0, /* 56 */
    ITEM_CABINET_STORABLE | ITEM_ANIMAL_FEED | ITEM_THROWABLE | ITEM_RUCKSACK_STORABLE, /* FODDER_HELD_ITEM */
    0, /* 58 */
    0, /* 59 */
    0, /* 60 */
    0, /* 61 */
    0, /* 62 */
    0, /* 63 */
    0, /* SEEDS_HELD_ITEM */
    0, /* 65 */
    0, /* 66 */
    0, /* 67 */
    0, /* 68 */
    0, /* 69 */
    0, /* 70 */
    0, /* 71 */
    0, /* MEDICINE_HELD_ITEM */
    0, /* SHEARS_HELD_ITEM */
    0, /* 74 */
    0, /* 75 */
    0, /* 76 */
    0, /* 77 */
    0, /* 78 */
    0, /* 79 */
    0, /* RICE_CAKE_HELD_ITEM */
    0, /* BREAD_HELD_ITEM */
    0, /* EGGS_HELD_ITEM */
    0, /* 83 */
    0, /* 84 */
    0, /* 85 */
    0, /* 86 */
    0, /* POWER_NUT_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* DOG_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 89 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 90 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 91 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 92 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 93 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 94 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 95 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* CHICKEN_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 97 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 98 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 99 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 100 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 101 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 102 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 103 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* CHICK_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 105 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 106 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 107 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 108 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 109 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 110 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 111 */
    0, /* EMPTY_BOTTLE_HELD_ITEM */
    0, /* BOTTLE_WITH_WATER_HELD_ITEM */
    ITEM_HAS_ALCOHOL, /* BOTTLE_WITH_WINE_HELD_ITEM */
    0, /* 115 */
    0, /* 116 */
    0, /* 117 */
    0, /* BOTTLE_WITH_MILK_HELD_ITEM */
    0, /* 119 */
    0, /* BOTTLE_WITH_TEA_HELD_ITEM */
    ITEM_HAS_ALCOHOL, /* 121 */
    ITEM_HAS_ALCOHOL, /* 122 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* PUPPY_1_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 124 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 125 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 126 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 127 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 128 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 129 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 130 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* CAT_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 132 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 133 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 134 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 135 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 136 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 137 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 138 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* FOX_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 140 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 141 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 142 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 143 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 144 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 145 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 146 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* SQUIRREL_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 148 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 149 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 150 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 151 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 152 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 153 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 154 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* RABBIT_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 156 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 157 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 158 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 159 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 160 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 161 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 162 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* MONKEY_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 164 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 165 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 166 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 167 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 168 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 169 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 170 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* DOG_2_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 172 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 173 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 174 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 175 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 176 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 177 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* 178 */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* BUTTERFLY_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* LADYBUG_HELD_ITEM */
    ITEM_BABY | ITEM_THROWABLE, /* CICADA_HELD_ITEM */
    ITEM_BABY | ITEM_THROWABLE, /* HORNED_BEETLE_HELD_ITEM */
    ITEM_BABY | ITEM_THROWABLE, /* STAG_BEETLE_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* RED_DRAGONFLY_HELD_ITEM */
    ITEM_SMALL_ANIMAL | ITEM_THROWABLE, /* CRICKET_HELD_ITEM */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* BABY_HELD_ITEM */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 187 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 188 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 189 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 190 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 191 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 192 */
    ITEM_CRIB_PLACEABLE | ITEM_THROWABLE, /* 193 */
    ITEM_TOOL | ITEM_THROWABLE, /* BABY_GROWN_HELD_ITEM */
    ITEM_TOOL | ITEM_THROWABLE, /* 195 */
    ITEM_TOOL | ITEM_THROWABLE, /* 196 */
    ITEM_TOOL | ITEM_THROWABLE, /* 197 */
    ITEM_TOOL | ITEM_THROWABLE, /* 198 */
    ITEM_TOOL | ITEM_THROWABLE, /* 199 */
    ITEM_TOOL | ITEM_THROWABLE, /* 200 */
    ITEM_TOOL | ITEM_THROWABLE, /* 201 */
    0, /* LIBRARY_BOOK_HELD_ITEM */
    0, /* SICKLE_HELD_ITEM */
    0, /* SILVER_SICKLE_HELD_ITEM */
    0, /* GOLDEN_SICKLE_HELD_ITEM */
    0, /* HOE_HELD_ITEM */
    0, /* SILVER_HOE_HELD_ITEM */
    0, /* GOLDEN_HOE_HELD_ITEM */
    0, /* AX_HELD_ITEM */
    0, /* SILVER_AX_HELD_ITEM */
    0, /* GOLDEN_AX_HELD_ITEM */
    0, /* HAMMER_HELD_ITEM */
    0, /* SILVER_HAMMER_HELD_ITEM */
    0, /* GOLDEN_HAMMER_HELD_ITEM */
    0, /* WATERING_CAN_HELD_ITEM */
    0, /* SILVER_WATERING_CAN_HELD_ITEM */
    0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
    0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
    0, /* 219 */
    0, /* 220 */
    0, /* 221 */
    0, /* 222 */
    0, /* 223 */
};

u8 itemStaminaRestorationValue[] = {
     0, /* 0 */
     0, /* WEED_HELD_ITEM */
     0, /* ROCK_HELD_ITEM */
     0, /* LOG_HELD_ITEM */
     0, /* MOONDROP_FLOWER_HELD_ITEM */
     0, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
     0, /* BLUE_MIST_FLOWER_HELD_ITEM */
    20, /* CAKE_HELD_ITEM */
    20, /* PIE_HELD_ITEM */
    20, /* COOKIES_HELD_ITEM */
     0, /* BLUE_FEATHER_HELD_ITEM */
     0, /* DOOR_TO_HEAVEN_HELD_ITEM */
     0, /* 12 */
     8, /* TURNIP_HELD_ITEM */
    10, /* POTATO_HELD_ITEM */
     8, /* CABBAGE_HELD_ITEM */
     8, /* TOMATO_HELD_ITEM */
    10, /* CORN_HELD_ITEM */
     8, /* EGGPLANT_HELD_ITEM */
    12, /* STRAWBERRY_HELD_ITEM */
     8, /* EGG_HELD_ITEM */
     8, /* SMALL_MILK_HELD_ITEM */
    12, /* MEDIUM_MILK_HELD_ITEM */
    16, /* LARGE_MILK_HELD_ITEM */
    20, /* GOLDEN_MILK_HELD_ITEM */
     0, /* WOOL_HELD_ITEM */
     0, /* HIGH_QUALITY_WOOL_HELD_ITEM */
     6, /* WILD_GRAPES_HELD_ITEM */
     6, /* VERYBERRY_HELD_ITEM */
     6, /* TROPICAL_FRUIT_HELD_ITEM */
     6, /* WALNUT_HELD_ITEM */
     6, /* MUSHROOM_HELD_ITEM */
     0, /* POISONOUS_MUSHROOM_HELD_ITEM */
     0, /* BOOK_HELD_ITEM */
    20, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
     0, /* MEDICINAL_HERB_HELD_ITEM */
     6, /* EDIBLE_HERB_HELD_ITEM */
     6, /* SMALL_FISH_HELD_ITEM */
     8, /* MEDIUM_FISH_HELD_ITEM */
    16, /* LARGE_FISH_HELD_ITEM */
     2, /* DUMPLING_HELD_ITEM */
     8, /* COTTON_CANDY_HELD_ITEM */
     8, /* FRIED_OCTOPUS_HELD_ITEM */
     8, /* ROASTED_CORN_HELD_ITEM */
     2, /* CANDY_HELD_ITEM */
     2, /* CHOCOLATE_HELD_ITEM */
     0, /* IRON_ORE_HELD_ITEM */
     0, /* BLUE_ROCK_HELD_ITEM */
     0, /* RARE_METAL_HELD_ITEM */
     0, /* MOONLIGHT_STONE_HELD_ITEM */
     0, /* PONTATA_ROOT_HELD_ITEM */
     0, /* 51 */
     0, /* 52 */
     0, /* 53 */
     0, /* 54 */
     0, /* 55 */
     0, /* 56 */
     0, /* FODDER_HELD_ITEM */
     0, /* 58 */
     0, /* 59 */
     0, /* 60 */
     0, /* 61 */
     0, /* 62 */
     0, /* 63 */
     0, /* SEEDS_HELD_ITEM */
     0, /* 65 */
     0, /* 66 */
     0, /* 67 */
     0, /* 68 */
     0, /* 69 */
     0, /* 70 */
     0, /* 71 */
     0, /* MEDICINE_HELD_ITEM */
     0, /* SHEARS_HELD_ITEM */
     0, /* 74 */
     0, /* 75 */
     0, /* 76 */
     0, /* 77 */
     0, /* 78 */
     0, /* 79 */
    20, /* RICE_CAKE_HELD_ITEM */
    20, /* BREAD_HELD_ITEM */
    20, /* EGGS_HELD_ITEM */
    20, /* 83 */
    20, /* 84 */
    20, /* 85 */
    20, /* 86 */
     0, /* POWER_NUT_HELD_ITEM */
     0, /* DOG_HELD_ITEM */
     0, /* 89 */
     0, /* 90 */
     0, /* 91 */
     0, /* 92 */
     0, /* 93 */
     0, /* 94 */
     0, /* 95 */
     0, /* CHICKEN_HELD_ITEM */
     0, /* 97 */
     0, /* 98 */
     0, /* 99 */
     0, /* 100 */
     0, /* 101 */
     0, /* 102 */
     0, /* 103 */
     0, /* CHICK_HELD_ITEM */
     0, /* 105 */
     0, /* 106 */
     0, /* 107 */
     0, /* 108 */
     0, /* 109 */
     0, /* 110 */
     0, /* 111 */
     0, /* EMPTY_BOTTLE_HELD_ITEM */
     3, /* BOTTLE_WITH_WATER_HELD_ITEM */
     8, /* BOTTLE_WITH_WINE_HELD_ITEM */
     0, /* 115 */
     0, /* 116 */
     0, /* 117 */
    12, /* BOTTLE_WITH_MILK_HELD_ITEM */
   200, /* 119 */
     8, /* BOTTLE_WITH_TEA_HELD_ITEM */
     8, /* 121 */
     8, /* 122 */
     0, /* PUPPY_1_HELD_ITEM */
     0, /* 124 */
     0, /* 125 */
     0, /* 126 */
     0, /* 127 */
     0, /* 128 */
     0, /* 129 */
     0, /* 130 */
     0, /* CAT_HELD_ITEM */
     0, /* 132 */
     0, /* 133 */
     0, /* 134 */
     0, /* 135 */
     0, /* 136 */
     0, /* 137 */
     0, /* 138 */
     0, /* FOX_HELD_ITEM */
     0, /* 140 */
     0, /* 141 */
     0, /* 142 */
     0, /* 143 */
     0, /* 144 */
     0, /* 145 */
     0, /* 146 */
     0, /* SQUIRREL_HELD_ITEM */
     0, /* 148 */
     0, /* 149 */
     0, /* 150 */
     0, /* 151 */
     0, /* 152 */
     0, /* 153 */
     0, /* 154 */
     0, /* RABBIT_HELD_ITEM */
     0, /* 156 */
     0, /* 157 */
     0, /* 158 */
     0, /* 159 */
     0, /* 160 */
     0, /* 161 */
     0, /* 162 */
     0, /* MONKEY_HELD_ITEM */
     0, /* 164 */
     0, /* 165 */
     0, /* 166 */
     0, /* 167 */
     0, /* 168 */
     0, /* 169 */
     0, /* 170 */
     0, /* DOG_2_HELD_ITEM */
     0, /* 172 */
     0, /* 173 */
     0, /* 174 */
     0, /* 175 */
     0, /* 176 */
     0, /* 177 */
     0, /* 178 */
     0, /* BUTTERFLY_HELD_ITEM */
     0, /* LADYBUG_HELD_ITEM */
     0, /* CICADA_HELD_ITEM */
     0, /* HORNED_BEETLE_HELD_ITEM */
     0, /* STAG_BEETLE_HELD_ITEM */
     0, /* RED_DRAGONFLY_HELD_ITEM */
     0, /* CRICKET_HELD_ITEM */
     0, /* BABY_HELD_ITEM */
     0, /* 187 */
     0, /* 188 */
     0, /* 189 */
     0, /* 190 */
     0, /* 191 */
     0, /* 192 */
     0, /* 193 */
     0, /* BABY_GROWN_HELD_ITEM */
     0, /* 195 */
     0, /* 196 */
     0, /* 197 */
     0, /* 198 */
     0, /* 199 */
     0, /* 200 */
     0, /* 201 */
     0, /* LIBRARY_BOOK_HELD_ITEM */
     0, /* SICKLE_HELD_ITEM */
     0, /* SILVER_SICKLE_HELD_ITEM */
     0, /* GOLDEN_SICKLE_HELD_ITEM */
     0, /* HOE_HELD_ITEM */
     0, /* SILVER_HOE_HELD_ITEM */
     0, /* GOLDEN_HOE_HELD_ITEM */
     0, /* AX_HELD_ITEM */
     0, /* SILVER_AX_HELD_ITEM */
     0, /* GOLDEN_AX_HELD_ITEM */
     0, /* HAMMER_HELD_ITEM */
     0, /* SILVER_HAMMER_HELD_ITEM */
     0, /* GOLDEN_HAMMER_HELD_ITEM */
     0, /* WATERING_CAN_HELD_ITEM */
     0, /* SILVER_WATERING_CAN_HELD_ITEM */
     0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
     0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
     0, /* 219 */
     0, /* 220 */
     0, /* 221 */
     0, /* 222 */
     0, /* 223 */
};

u8 itemFatigueReductionValue[] = {
    0, /* 0 */
    0, /* WEED_HELD_ITEM */
    0, /* ROCK_HELD_ITEM */
    0, /* LOG_HELD_ITEM */
    0, /* MOONDROP_FLOWER_HELD_ITEM */
    0, /* PINK_CAT_MINT_FLOWER_HELD_ITEM */
    0, /* BLUE_MIST_FLOWER_HELD_ITEM */
    0, /* CAKE_HELD_ITEM */
    0, /* PIE_HELD_ITEM */
    0, /* COOKIES_HELD_ITEM */
    0, /* BLUE_FEATHER_HELD_ITEM */
    0, /* DOOR_TO_HEAVEN_HELD_ITEM */
    0, /* 12 */
    0, /* TURNIP_HELD_ITEM */
    0, /* POTATO_HELD_ITEM */
    0, /* CABBAGE_HELD_ITEM */
    0, /* TOMATO_HELD_ITEM */
    0, /* CORN_HELD_ITEM */
    0, /* EGGPLANT_HELD_ITEM */
    0, /* STRAWBERRY_HELD_ITEM */
    0, /* EGG_HELD_ITEM */
    0, /* SMALL_MILK_HELD_ITEM */
    0, /* MEDIUM_MILK_HELD_ITEM */
    0, /* LARGE_MILK_HELD_ITEM */
    0, /* GOLDEN_MILK_HELD_ITEM */
    0, /* WOOL_HELD_ITEM */
    0, /* HIGH_QUALITY_WOOL_HELD_ITEM */
    0, /* WILD_GRAPES_HELD_ITEM */
    0, /* VERYBERRY_HELD_ITEM */
    0, /* TROPICAL_FRUIT_HELD_ITEM */
    0, /* WALNUT_HELD_ITEM */
    0, /* MUSHROOM_HELD_ITEM */
    0, /* POISONOUS_MUSHROOM_HELD_ITEM */
    0, /* BOOK_HELD_ITEM */
    0, /* BERRY_OF_THE_FULLMOON_HELD_ITEM */
    2, /* MEDICINAL_HERB_HELD_ITEM */
    0, /* EDIBLE_HERB_HELD_ITEM */
    0, /* SMALL_FISH_HELD_ITEM */
    0, /* MEDIUM_FISH_HELD_ITEM */
    0, /* LARGE_FISH_HELD_ITEM */
    0, /* DUMPLING_HELD_ITEM */
    0, /* COTTON_CANDY_HELD_ITEM */
    0, /* FRIED_OCTOPUS_HELD_ITEM */
    0, /* ROASTED_CORN_HELD_ITEM */
    0, /* CANDY_HELD_ITEM */
    0, /* CHOCOLATE_HELD_ITEM */
    0, /* IRON_ORE_HELD_ITEM */
    0, /* BLUE_ROCK_HELD_ITEM */
    0, /* RARE_METAL_HELD_ITEM */
    0, /* MOONLIGHT_STONE_HELD_ITEM */
    0, /* PONTATA_ROOT_HELD_ITEM */
    0, /* 51 */
    0, /* 52 */
    0, /* 53 */
    0, /* 54 */
    0, /* 55 */
    0, /* 56 */
    0, /* FODDER_HELD_ITEM */
    0, /* 58 */
    0, /* 59 */
    0, /* 60 */
    0, /* 61 */
    0, /* 62 */
    0, /* 63 */
    0, /* SEEDS_HELD_ITEM */
    0, /* 65 */
    0, /* 66 */
    0, /* 67 */
    0, /* 68 */
    0, /* 69 */
    0, /* 70 */
    0, /* 71 */
    0, /* MEDICINE_HELD_ITEM */
    0, /* SHEARS_HELD_ITEM */
    0, /* 74 */
    0, /* 75 */
    0, /* 76 */
    0, /* 77 */
    0, /* 78 */
    0, /* 79 */
    0, /* RICE_CAKE_HELD_ITEM */
    0, /* BREAD_HELD_ITEM */
    0, /* EGGS_HELD_ITEM */
    0, /* 83 */
    0, /* 84 */
    0, /* 85 */
    0, /* 86 */
    0, /* POWER_NUT_HELD_ITEM */
    0, /* DOG_HELD_ITEM */
    0, /* 89 */
    0, /* 90 */
    0, /* 91 */
    0, /* 92 */
    0, /* 93 */
    0, /* 94 */
    0, /* 95 */
    0, /* CHICKEN_HELD_ITEM */
    0, /* 97 */
    0, /* 98 */
    0, /* 99 */
    0, /* 100 */
    0, /* 101 */
    0, /* 102 */
    0, /* 103 */
    0, /* CHICK_HELD_ITEM */
    0, /* 105 */
    0, /* 106 */
    0, /* 107 */
    0, /* 108 */
    0, /* 109 */
    0, /* 110 */
    0, /* 111 */
    0, /* EMPTY_BOTTLE_HELD_ITEM */
    0, /* BOTTLE_WITH_WATER_HELD_ITEM */
    0, /* BOTTLE_WITH_WINE_HELD_ITEM */
   20, /* 115 */
   10, /* 116 */
   30, /* 117 */
    0, /* BOTTLE_WITH_MILK_HELD_ITEM */
  100, /* 119 */
    0, /* BOTTLE_WITH_TEA_HELD_ITEM */
    0, /* 121 */
    0, /* 122 */
    0, /* PUPPY_1_HELD_ITEM */
    0, /* 124 */
    0, /* 125 */
    0, /* 126 */
    0, /* 127 */
    0, /* 128 */
    0, /* 129 */
    0, /* 130 */
    0, /* CAT_HELD_ITEM */
    0, /* 132 */
    0, /* 133 */
    0, /* 134 */
    0, /* 135 */
    0, /* 136 */
    0, /* 137 */
    0, /* 138 */
    0, /* FOX_HELD_ITEM */
    0, /* 140 */
    0, /* 141 */
    0, /* 142 */
    0, /* 143 */
    0, /* 144 */
    0, /* 145 */
    0, /* 146 */
    0, /* SQUIRREL_HELD_ITEM */
    0, /* 148 */
    0, /* 149 */
    0, /* 150 */
    0, /* 151 */
    0, /* 152 */
    0, /* 153 */
    0, /* 154 */
    0, /* RABBIT_HELD_ITEM */
    0, /* 156 */
    0, /* 157 */
    0, /* 158 */
    0, /* 159 */
    0, /* 160 */
    0, /* 161 */
    0, /* 162 */
    0, /* MONKEY_HELD_ITEM */
    0, /* 164 */
    0, /* 165 */
    0, /* 166 */
    0, /* 167 */
    0, /* 168 */
    0, /* 169 */
    0, /* 170 */
    0, /* DOG_2_HELD_ITEM */
    0, /* 172 */
    0, /* 173 */
    0, /* 174 */
    0, /* 175 */
    0, /* 176 */
    0, /* 177 */
    0, /* 178 */
    0, /* BUTTERFLY_HELD_ITEM */
    0, /* LADYBUG_HELD_ITEM */
    0, /* CICADA_HELD_ITEM */
    0, /* HORNED_BEETLE_HELD_ITEM */
    0, /* STAG_BEETLE_HELD_ITEM */
    0, /* RED_DRAGONFLY_HELD_ITEM */
    0, /* CRICKET_HELD_ITEM */
    0, /* BABY_HELD_ITEM */
    0, /* 187 */
    0, /* 188 */
    0, /* 189 */
    0, /* 190 */
    0, /* 191 */
    0, /* 192 */
    0, /* 193 */
    0, /* BABY_GROWN_HELD_ITEM */
    0, /* 195 */
    0, /* 196 */
    0, /* 197 */
    0, /* 198 */
    0, /* 199 */
    0, /* 200 */
    0, /* 201 */
    0, /* LIBRARY_BOOK_HELD_ITEM */
    0, /* SICKLE_HELD_ITEM */
    0, /* SILVER_SICKLE_HELD_ITEM */
    0, /* GOLDEN_SICKLE_HELD_ITEM */
    0, /* HOE_HELD_ITEM */
    0, /* SILVER_HOE_HELD_ITEM */
    0, /* GOLDEN_HOE_HELD_ITEM */
    0, /* AX_HELD_ITEM */
    0, /* SILVER_AX_HELD_ITEM */
    0, /* GOLDEN_AX_HELD_ITEM */
    0, /* HAMMER_HELD_ITEM */
    0, /* SILVER_HAMMER_HELD_ITEM */
    0, /* GOLDEN_HAMMER_HELD_ITEM */
    0, /* WATERING_CAN_HELD_ITEM */
    0, /* SILVER_WATERING_CAN_HELD_ITEM */
    0, /* GOLDEN_WATERING_CAN_HELD_ITEM */
    0, /* BROKEN_MUSIC_BOX_HELD_ITEM */
    0, /* 219 */
    0, /* 220 */
    0, /* 221 */
    0, /* 222 */
    0, /* 223 */
};


// forward declarations
bool processStumpHit(u8 groundObjectIndex, s16 x, s16 z);
bool processBoulderHit(u8 groundObjectIndex, s16 x, s16 z);          
void handleBlueFeatherUse();         
void useSickle();
void useHoe();
void useAx();
void useHammer();
void useWateringCan();
void useMilker();
void useCowBell();
void useBrush();
void useClippers();
void useTurnipSeeds(void);
void usePotatoSeeds();
void useCabbageSeeds();
void useTomatoSeeds();
void useCornSeeds();
void useEggplantSeeds();
void useStrawberrySeeds();
void useMoonDropSeeds();
void usePinkCatMintSeeds();
void useBlueMistSeeds();
void useChickenFeed();
void useBall();
void useFeedingBottle();
void useUnknownTool();
void useFishingPole();
void useMiraclePotion();
void useCowMedicine();
void useGrassSeeds();
void useEmptyBottle();
#ifndef JP
u8 allocateGroundItemSlot(u8 index, u8 stateIndex, u32 heldItemIndex, u16 hasDirectionFrame, bool useAttachment);
#endif
u8 allocateThrownItemSlot(u8 index, u8 stateIndex, u32 heldItemIndex, u16 hasDirectionFrame, bool useAttachment);
void setItemPosition(u8 index, f32 x, f32 y, f32 z);
void loadHeldItemEntity(u8, u16);   
bool handlePutDownHeldItem(u8 itemIndex);
void processItemShipping(u8 index);
void handleItemDroppedInWater(u8 heldItemIndex, u8 itemIndex);
u8 getHeldItemDialogueItemIndex(u8);
u16 getItemFlags(u16 index);


//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", resetToolUseState);

void resetToolUseState(void) {
    toolUse.unk_0 = 0;
    toolUse.stepIndex = 0;
    toolUse.toolUseState = TOOL_USE_STATE_ACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getToolLevel);

u8 getToolLevel(u8 tool) {

    switch (tool) {
        case SICKLE:
            return gPlayer.toolLevels[0];
        case HOE:
            return gPlayer.toolLevels[1];
        case AX:
            return gPlayer.toolLevels[2];
        case HAMMER:
            return gPlayer.toolLevels[3];
        case WATERING_CAN:
            return gPlayer.toolLevels[4];
        default:
            return 0;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", spawnToolEffectEntity);

void spawnToolEffectEntity(u8 itemOffset, u8 animationIndex, f32 x, f32 y, f32 z) {

    loadEntity(ENTITY_ITEM_BASE_INDEX + itemOffset, ENTITY_ASSET_TOOL_EFFECTS, 1);
    setCameraTrackingEntity(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + itemOffset, NO_ENTITY, 0xFF);
    setEntityCollidable(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityYMovement(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityCoordinates(ENTITY_ITEM_BASE_INDEX + itemOffset, x, y, z);
    setEntityColor(ENTITY_ITEM_BASE_INDEX + itemOffset, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.r, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.g, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.b, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.a);
    setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemOffset, animationIndex);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", spawnFishingRodEntity);

void spawnFishingRodEntity(u8 itemOffset, u8 animationIndex, f32 x, f32 y, f32 z) {

    loadEntity(ENTITY_ITEM_BASE_INDEX + itemOffset, ENTITY_ASSET_STATIC_ITEM, 1);
    setCameraTrackingEntity(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + itemOffset, NO_ENTITY, 0xFF);
    setEntityCollidable(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityYMovement(ENTITY_ITEM_BASE_INDEX + itemOffset, FALSE);
    setEntityCoordinates(ENTITY_ITEM_BASE_INDEX + itemOffset, x, y, z);
    setEntityColor(ENTITY_ITEM_BASE_INDEX + itemOffset, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.r, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.g, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.b, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.a);
    setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemOffset, animationIndex);
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", setItemEntityAnimation);

void setItemEntityAnimation(u8 itemOffset, u8 animationIndex) {
    setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemOffset, animationIndex);
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", deactivateItemEntity);

void deactivateItemEntity(u8 offset) {
    deactivateEntity(ENTITY_ITEM_BASE_INDEX + offset);
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", processStumpHit);

bool processStumpHit(u8 groundObjectIndex, s16 x, s16 z) {

    bool result = FALSE;

    s16 originX;
    s16 originZ;
    
    switch (groundObjectIndex) {

        case STUMP:
            originX = x;
            originZ = z;
            break;
        case STUMP_NE:
            originX = x - 1;
            originZ = z;
            break;
        case STUMP_SW:
            originX = x;
            originZ = z - 1;
            break;
        case STUMP_SE:
            originX = x - 1;
            originZ = z - 1;
            break;
 
    }

    if (toolUse.stumpHitPositionX != originX || toolUse.stumpHitPositionZ != originZ) {
        toolUse.stumpHitPositionX = originX;
        toolUse.stumpHitPositionZ = originZ;
        toolUse.stumpHitCounter = 0;
    }

    switch (gPlayer.currentToolLevel) {

        case TOOL_LEVEL_BASIC:
            toolUse.stumpHitCounter += 1;
            break;
        
        case TOOL_LEVEL_SILVER:
            toolUse.stumpHitCounter += 3;
            break;
        
        case TOOL_LEVEL_GOLDEN:
            toolUse.stumpHitCounter += 6;
            break;
        
    }
    
    // break stump after multiple hits
    if (toolUse.stumpHitCounter >= 6) {
        toolUse.stumpHitCounter = 0;
        result = TRUE;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", processBoulderHit);

bool processBoulderHit(u8 groundObjectIndex, s16 x, s16 z) {
    
    bool result = FALSE;

    s16 originX;
    s16 originZ;
    
    switch (groundObjectIndex) {

        case BOULDER:
            originX = x;
            originZ = z;
            break;
        case BOULDER_NE:
            originX = x - 1;
            originZ = z;
            break;
        case BOULDER_SW:
            originX = x;
            originZ = z - 1;
            break;
        case BOULDER_SE:
            originX = x - 1;
            originZ = z - 1;
            break;
 
    }

    if (toolUse.boulderHitPositionX != originX || toolUse.boulderHitPositionZ != originZ) {
        toolUse.boulderHitPositionX = originX;
        toolUse.boulderHitPositionZ = originZ;
        toolUse.boulderHitCounter = 0;
    }

    switch (gPlayer.currentToolLevel) {

        case TOOL_LEVEL_BASIC:
            toolUse.boulderHitCounter += 1;
            break;
        
        case TOOL_LEVEL_SILVER:
            toolUse.boulderHitCounter += 3;
            break;
        
        case TOOL_LEVEL_GOLDEN:
            toolUse.boulderHitCounter += 6;
            break;
        
    }
    
    // break boulder after multiple hits
    if (toolUse.boulderHitCounter >= 6) {
        toolUse.boulderHitCounter = 0;
        result = TRUE;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handleMusicBoxDigging);

inline u8 handleMusicBoxDigging(s16 x, s16 z) {
    
    if (gBaseMapIndex == FARM) {
         
        setDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE); 
        
        if (x == 12 && z == 2) {
            toolUse.musicBoxTileDigCounter++;
        } else {
            toolUse.musicBoxTileDigCounter = 0;    
        }
        
    } else {
        toolUse.musicBoxTileDigCounter = 0;
    }
    
    return toolUse.musicBoxTileDigCounter;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handleToolUse);

void handleToolUse(void) {

    switch (gPlayer.currentTool) {
        case 0:
            return;
        case SICKLE:
            useSickle();
            break;
        case HOE:
            useHoe();
            break;
        case AX:
            useAx();
            break;
        case HAMMER:
            useHammer();
            break;
        case WATERING_CAN:
            useWateringCan();
            break;
        case MILKER:
            useMilker();
            break;
        case BELL:
            useCowBell();
            break;
        case BRUSH:
            useBrush();
            break;
        case CLIPPERS:
            useClippers();
            break;
        case TURNIP_SEEDS:
            useTurnipSeeds();
            break;
        case POTATO_SEEDS:
            usePotatoSeeds();
            break;
        case CABBAGE_SEEDS:
            useCabbageSeeds();
            break;
        case TOMATO_SEEDS:
            useTomatoSeeds();
            break;
        case CORN_SEEDS:
            useCornSeeds();
            break;
        case EGGPLANT_SEEDS:
            useEggplantSeeds();
            break;
        case STRAWBERRY_SEEDS:
            useStrawberrySeeds();
            break;
        case MOON_DROP_SEEDS:
            useMoonDropSeeds();
            break;
        case PINK_CAT_MINT_SEEDS:
            usePinkCatMintSeeds();
            break;
        case BLUE_MIST_SEEDS:
            useBlueMistSeeds();
            break;
        case CHICKEN_FEED:
            useChickenFeed();
            break;
        case BALL:
            useBall();
            break;
        case FEEDING_BOTTLE:
            useFeedingBottle();
            break;
        case 23:
            useUnknownTool();
            break;
        case FISHING_POLE:
            useFishingPole();
            break;
        case MIRACLE_POTION:
            useMiraclePotion();
            break;
        case COW_MEDICINE:
            useCowMedicine();
            break;
        case GRASS_SEEDS:
            useGrassSeeds();
            break;
        case BLUE_FEATHER:
            handleBlueFeatherUse();
            break;
        case EMPTY_BOTTLE:
            useEmptyBottle();
            break;
        default:
            return;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", processToolUseState);

void processToolUseState(void) {

    if (toolUse.toolUseState) {

        switch (toolUse.toolUseState) {        
            case TOOL_USE_STATE_ACTIVE:
                handleToolUse();
            case 3:
                break;
            case 4:
            default:
                break;

        }

    }

}

// alternate for reference
// void processToolUseState(void) {

//     int temp = toolUse.toolUseState; 

//     if (temp) {
//         if (temp != 3) {
//             if (temp < 4) {
//                 if (temp == 2) {
//                     handleToolUse();
//                 }       
//             }
//         }
//     }
// }

// INCLUDE_ASM("asm/nonmatchings/game/items", useSickle);

void useSickle(void) {

    Vec3f vec;
    
    f32 range;
    u8 tileDistance, directionalOffset;
    u8 itemSlotIndex, heldItemIndex;
    s32 tempX, tempZ;
    s32 direction;
    u8 currentGroundObjectIndex;
    u8 groundObjectIndex;

    // tiles hit on each step, relative to the player's facing
    u8 silverCardinalFrontPattern[3] = { FACING_OFFSET_RIGHT, FACING_OFFSET_NONE, FACING_OFFSET_LEFT };
    u8 silverCardinalBackPattern[3] = { FACING_OFFSET_LEFT, FACING_OFFSET_NONE, FACING_OFFSET_RIGHT };
    u8 silverDiagonalFrontPattern[3] = { FACING_OFFSET_BACK_RIGHT, FACING_OFFSET_NONE, FACING_OFFSET_BACK_LEFT };
    u8 silverDiagonalBackPattern[3] = { FACING_OFFSET_BACK_LEFT, FACING_OFFSET_NONE, FACING_OFFSET_BACK_RIGHT };

    u8 goldenFrontPattern[9] = {
        FACING_OFFSET_NONE, FACING_OFFSET_FORWARD, FACING_OFFSET_FORWARD_LEFT,
        FACING_OFFSET_LEFT, FACING_OFFSET_BACK_LEFT, FACING_OFFSET_BACK,
        FACING_OFFSET_BACK_RIGHT, FACING_OFFSET_RIGHT, FACING_OFFSET_FORWARD_RIGHT
    };
    u8 goldenBackPattern[9] = {
        FACING_OFFSET_NONE, FACING_OFFSET_FORWARD, FACING_OFFSET_FORWARD_RIGHT,
        FACING_OFFSET_RIGHT, FACING_OFFSET_BACK_RIGHT, FACING_OFFSET_BACK,
        FACING_OFFSET_BACK_LEFT, FACING_OFFSET_LEFT, FACING_OFFSET_FORWARD_LEFT
    };

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);

    switch (gPlayer.currentToolLevel) {

        case TOOL_LEVEL_BASIC:
            tileDistance = 1;
            directionalOffset = FACING_OFFSET_NONE;
            break;
        
        case TOOL_LEVEL_SILVER:
            
            tileDistance = 1;
            
            if (direction & 1) {
                
                if (entities[ENTITY_PLAYER].direction < DIRECTION_NE) {
                    directionalOffset = silverDiagonalFrontPattern[toolUse.stepIndex];
                } else {
                    directionalOffset = silverDiagonalBackPattern[toolUse.stepIndex]; 
                }
                
            } else if (entities[ENTITY_PLAYER].direction < DIRECTION_NE) {
                directionalOffset = silverCardinalFrontPattern[toolUse.stepIndex];
            } else {
                directionalOffset = silverCardinalBackPattern[toolUse.stepIndex];
            }
            
            break;
        
        case TOOL_LEVEL_GOLDEN:
            
            tileDistance = 0;

            if ((u8)direction < DIRECTION_NE) {
                directionalOffset = goldenFrontPattern[toolUse.stepIndex];
            } else {
                directionalOffset = goldenBackPattern[toolUse.stepIndex];
            }
            
            break;
        
    }

    range = (f32)tileDistance;
            
    vec = getOffsetTileCoordinates(range, directionalOffset);
    currentGroundObjectIndex = getGroundObjectIndexFromPlayerPosition(range, directionalOffset);
    
    if ((getGroundObjectToolInteractionFlags(currentGroundObjectIndex) & GROUND_OBJECT_CUTTABLE) && vec.y != MAP_POSITION_INVALID_Y && (gBaseMapIndex == GREENHOUSE || gSeason != WINTER)) {

        if (currentGroundObjectIndex == GRASS_RIPE) {
            
            groundObjectIndex = GRASS_CUT;
            fodderQuantity += adjustValue(fodderQuantity, 1, MAX_FODDER);
            heldItemIndex = 62;
            
        } else {

            switch (getGroundObjectMapAdditionIndex(currentGroundObjectIndex)) {

                case 4:
                    groundObjectIndex = TILLED;
                    break;
                case 5:
                    groundObjectIndex = TILLED_WATERED;
                    break;
                default:
                    groundObjectIndex = BASE_TILE;
                    break;
                
            }         

            heldItemIndex = WEED_HELD_ITEM;
            
        }

        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
           
#ifdef _JP
        itemSlotIndex = allocateThrownItemSlot(1, ITEM_STATE_THROW_LANDED, heldItemIndex, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#else
        itemSlotIndex = allocateGroundItemSlot(1, ITEM_STATE_THROW_LANDED, heldItemIndex, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#endif

        vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
        setItemPosition(itemSlotIndex, vec.x, vec.y, vec.z);

    }

    if (toolUse.stepIndex == 0) {

        switch (gPlayer.currentToolLevel) {

            case TOOL_LEVEL_BASIC:
                playSfx(SICKLE_SFX);
                break;
            case TOOL_LEVEL_SILVER:
                playSfx(SILVER_SICKLE_SFX);
                break;
            case TOOL_LEVEL_GOLDEN:
                playSfx(GOLDEN_SICKLE_SFX );
                break;
            
        }
        
    }

    toolUse.stepIndex++;
    
    switch (gPlayer.currentToolLevel) {
            
        case TOOL_LEVEL_BASIC:
            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            break;
        
        case TOOL_LEVEL_SILVER:

            if (toolUse.stepIndex == 3) {
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            }
    
            break;
        
        case TOOL_LEVEL_GOLDEN:

            if (toolUse.stepIndex == 9) {
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            }
            
            break;
            
    }

    handleHitFarmAnimalWithTool();
    handleHitChickenWithTool();
    handleHitDogWithTool();
    handleHitHorseWithTool();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D093C);

void useHoe(void) {

    Vec3f vec;
    f32 range;
    u8 tileDistance;
    s32 tileX, tileZ;
    
    u8 direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);

    switch (gPlayer.currentToolLevel) {

        case TOOL_LEVEL_BASIC:
            tileDistance = 1;
            break;
        case TOOL_LEVEL_SILVER:
            tileDistance = toolUse.stepIndex + 1;
            break;
        case TOOL_LEVEL_GOLDEN:
            tileDistance = toolUse.stepIndex + 1;
            break;
        
    }

    range = tileDistance;

    vec = getOffsetTileCoordinates(range, FACING_OFFSET_NONE);

    if (vec.y != MAP_POSITION_INVALID_Y) {
        
        if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(range, FACING_OFFSET_NONE)) & GROUND_OBJECT_TILLABLE) && (gBaseMapIndex == GREENHOUSE || gBaseMapIndex == MINE || gBaseMapIndex == MINE_2 || gSeason != WINTER)) {

            addGroundObjectToMap(gBaseMapIndex, TILLED, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
            
            vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
            
            spawnToolEffectEntity(toolUse.stepIndex, 0, vec.x, vec.y, vec.z);

            if (toolUse.stepIndex == 0) {

                tileX = (s16)vec.x / 32;
                tileZ = (s16)vec.z / 32;

                handleMusicBoxDigging(tileX, tileZ);
                playSfx(HOE_SFX);
                
            } else {
                playSfx(HOE_SFX);
            }
            
        } else {
            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            playSfx(27);
        }

        toolUse.stepIndex++;

        switch (gPlayer.currentToolLevel) {
            
            case TOOL_LEVEL_BASIC:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;
            
            case TOOL_LEVEL_SILVER:

                if (!checkDailyEventBit(74)) {

                    if (direction & 1) {

                        if (toolUse.stepIndex == 2) {
                            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                        }
                        
                    } else {
                        if (toolUse.stepIndex == 3) {
                            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                        }
                    }
                    
                } else {
                    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                }

                break;
            
            case TOOL_LEVEL_GOLDEN:
                
                if (!checkDailyEventBit(74)) {

                    if (direction & 1) {

                        if (toolUse.stepIndex == 4) {
                            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                        }
                        
                    } else {
                        if (toolUse.stepIndex == 6) {
                            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                        }
                    }
                    
                } else {
                    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                }

                break;
            
        }

    } else {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
        playSfx(27);
    }

    handleHitFarmAnimalWithTool();
    handleHitChickenWithTool();
    handleHitDogWithTool();
    handleHitHorseWithTool();
    
}

// INCLUDE_ASM("asm/nonmatchings/game/items", useAx);

void useAx(void) {
    
    Vec3f vec;
    Vec3f centerOffset;
    u8 groundObjectIndex;

    vec = getOffsetTileCoordinates(1.0f, FACING_OFFSET_NONE);

    if (vec.y != MAP_POSITION_INVALID_Y) {

        groundObjectIndex = getGroundObjectIndexFromPlayerPosition(1.0f, FACING_OFFSET_NONE);

        if (getGroundObjectToolInteractionFlags(groundObjectIndex) & GROUND_OBJECT_CHOPPABLE) {

            if (processStumpHit(groundObjectIndex, (s16)vec.x / 32, (s16)vec.z / 32)) {

                centerOffset.y = 0.0f;

                switch (groundObjectIndex) {

                    case STUMP:
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ + 1);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ + 1);

                        centerOffset.x = 16.0f;
                        centerOffset.z = 16.0f;

                        break;

                    case STUMP_NE:
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ + 1);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ + 1);

                        centerOffset.x = -16.0f;
                        centerOffset.z = 16.0f;
                        
                        break;
                    
                    case STUMP_SW:
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ - 1);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ - 1);

                        centerOffset.x = 16.0f;
                        centerOffset.z = -16.0f;

                        
                        break;
                    
                    case STUMP_SE:
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ - 1);
                        addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ - 1);
    
                        centerOffset.x = -16.0f;
                        centerOffset.z = -16.0f;
    
                        break;
                    
                }

#ifdef _JP
                groundObjectIndex = allocateThrownItemSlot(1, ITEM_STATE_THROW_LANDED, 61, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#else
                groundObjectIndex = allocateGroundItemSlot(1, ITEM_STATE_THROW_LANDED, 61, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#endif

                vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
                vec.x += centerOffset.x;
                vec.z += centerOffset.z;
                
                setItemPosition(groundObjectIndex, vec.x, vec.y, vec.z);
                gLumber += adjustValue(gLumber, 6, MAX_LUMBER);
                
            }
            
        } else {
            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
        }

        if (toolUse.stepIndex == 0) {

            switch (gPlayer.currentToolLevel) {

                case TOOL_LEVEL_BASIC:
                    playSfx(AX_SFX);
                    break;
                case TOOL_LEVEL_SILVER:
                    playSfx(SILVER_AX_SFX);
                    break;
                case TOOL_LEVEL_GOLDEN:
                    playSfx(GOLDEN_AX_SFX);
                    break;
                
            }
            
        }

        toolUse.stepIndex++;

        switch (gPlayer.currentToolLevel) {
        
            case TOOL_LEVEL_BASIC:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;
            
            case TOOL_LEVEL_SILVER:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;
            
            case TOOL_LEVEL_GOLDEN:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;

        }
        
    } else {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

    handleHitFarmAnimalWithTool();
    handleHitChickenWithTool();
    handleHitDogWithTool();
    handleHitHorseWithTool();
    
}

// INCLUDE_ASM("asm/nonmatchings/game/items", useHammer);

void useHammer(void) {

    Vec3f vec;
    Vec3f centerOffset;
    u8 heldItemIndex;
    s16 tempX, tempZ;
    u8 groundObjectIndex;

    vec = getOffsetTileCoordinates(1.0f, FACING_OFFSET_NONE);
    
    if (vec.y != MAP_POSITION_INVALID_Y) {
        
        groundObjectIndex = getGroundObjectIndexFromPlayerPosition(1.0f, FACING_OFFSET_NONE);
    
        if (getGroundObjectToolInteractionFlags(groundObjectIndex) & GROUND_OBJECT_HAMMERABLE) {

            centerOffset.y = 0.0f;

            switch (groundObjectIndex) {

                case SMALL_ROCK:

                    addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                    
                    centerOffset.x = 0.0f;
                    centerOffset.z = 0.0f;
                    
                    toolUse.boulderHitCounter = 0;
                    
#ifdef _JP
                        groundObjectIndex = allocateThrownItemSlot(1, ITEM_STATE_THROW_LANDED, ROCK_HELD_ITEM, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#else
                        groundObjectIndex = allocateGroundItemSlot(1, ITEM_STATE_THROW_LANDED, ROCK_HELD_ITEM, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#endif
                    
                    vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
                    vec.x += centerOffset.x;
                    vec.z += centerOffset.z;
                
                    setItemPosition(groundObjectIndex, vec.x, vec.y, vec.z);
                    break;

                case TILLED:
                case TILLED_WATERED:
                case BROKEN_LOG:
                    addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                    break;
                
                case BOULDER ... BOULDER_SE:
                    
                    if (processBoulderHit(groundObjectIndex, (s16)vec.x / 32, (s16)vec.z / 32)) {

                        switch (groundObjectIndex) {

                            case BOULDER:
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ + 1);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ + 1);

                                centerOffset.x = 16.0f;
                                centerOffset.z = 16.0f;

                                heldItemIndex = 60;
                                
                                break;

                            case BOULDER_NE:
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ + 1);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ + 1);

                                centerOffset.x = -16.0f;
                                centerOffset.z = 16.0f;

                                heldItemIndex = 60;
                                
                                break;

                            case BOULDER_SW:
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ - 1);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX + 1, (u8)vec.z - groundObjectsGridZ - 1);

                                centerOffset.x = 16.0f;
                                centerOffset.z = -16.0f;

                                heldItemIndex = 60;
                                
                                break;
                        
                            case BOULDER_SE:
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ - 1);
                                addGroundObjectToMap(gBaseMapIndex, BASE_TILE, (u8)vec.x - groundObjectsGridX - 1, (u8)vec.z - groundObjectsGridZ - 1);

                                centerOffset.x = -16.0f;
                                centerOffset.z = -16.0f;

                                heldItemIndex = 60;
                                
                                break;

                        }

#ifdef _JP
                        groundObjectIndex = allocateThrownItemSlot(1, ITEM_STATE_THROW_LANDED, heldItemIndex, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#else
                        groundObjectIndex = allocateGroundItemSlot(1, ITEM_STATE_THROW_LANDED, heldItemIndex, 0, ITEM_CONTEXT_USE_ATTACHMENT);
#endif
                        vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
                        vec.x += centerOffset.x;
                        vec.z += centerOffset.z;
                    
                        setItemPosition(groundObjectIndex, vec.x, vec.y, vec.z);
                        break;
                    
                    }
                    
                    break;
                
            }
            
        } else {
            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
        }

        if (toolUse.stepIndex == 0) {

            switch (gPlayer.currentToolLevel) {

                case TOOL_LEVEL_BASIC:
                    playSfx(HAMMER_SFX);
                    break;
                case TOOL_LEVEL_SILVER:
                    playSfx(SILVER_HAMMER_SFX);
                    break;
                case TOOL_LEVEL_GOLDEN:
                    playSfx(GOLDEN_HAMMER_SFX);
                    break;
                
            }
            
        }

        toolUse.stepIndex++;

        switch (gPlayer.currentToolLevel) {
        
            case TOOL_LEVEL_BASIC:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;
            
            case TOOL_LEVEL_SILVER:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;
            
            case TOOL_LEVEL_GOLDEN:
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
                break;

        }
    
    } else {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }
 
    if (gBaseMapIndex == MOUNTAIN_1 && (getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0, 32.0f) == 17) && (gPlayer.currentToolLevel == TOOL_LEVEL_GOLDEN)) {
        deactivateMapObject(MAIN_MAP_INDEX, 3);
        setDailyEventBit(POWER_NUT_ELIGIBLE_TOOL_USE);
    }
    
    handleHitFarmAnimalWithTool();
    handleHitChickenWithTool();
    handleHitDogWithTool();
    handleHitHorseWithTool();
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D304C);

void useWateringCan(void) {
    
    Vec3f vec;
    
    f32 range;
    u8 tileDistance, temp2;
    s32 tempX, tempZ;
    s32 direction;
    u8 currentGroundObjectIndex;

    // tiles hit on each step, relative to the player's facing
    u8 silverCardinalFrontPattern[3] = { FACING_OFFSET_RIGHT, FACING_OFFSET_NONE, FACING_OFFSET_LEFT };
    u8 silverCardinalBackPattern[3] = { FACING_OFFSET_LEFT, FACING_OFFSET_NONE, FACING_OFFSET_RIGHT };
    u8 silverDiagonalFrontPattern[3] = { FACING_OFFSET_BACK_RIGHT, FACING_OFFSET_NONE, FACING_OFFSET_BACK_LEFT };
    u8 silverDiagonalBackPattern[3] = { FACING_OFFSET_BACK_LEFT, FACING_OFFSET_NONE, FACING_OFFSET_BACK_RIGHT };

    u8 goldenFrontPattern[9] = {
        FACING_OFFSET_BACK_RIGHT, FACING_OFFSET_BACK, FACING_OFFSET_BACK_LEFT,
        FACING_OFFSET_RIGHT, FACING_OFFSET_NONE, FACING_OFFSET_LEFT,
        FACING_OFFSET_FORWARD_RIGHT, FACING_OFFSET_FORWARD, FACING_OFFSET_FORWARD_LEFT
    };
    u8 goldenBackPattern[9] = {
        FACING_OFFSET_BACK_LEFT, FACING_OFFSET_BACK, FACING_OFFSET_BACK_RIGHT,
        FACING_OFFSET_LEFT, FACING_OFFSET_NONE, FACING_OFFSET_RIGHT,
        FACING_OFFSET_FORWARD_LEFT, FACING_OFFSET_FORWARD, FACING_OFFSET_FORWARD_RIGHT
    };
    
    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);

    switch (gPlayer.currentToolLevel) {

        case TOOL_LEVEL_BASIC:
            tileDistance = 1;
            temp2 = FACING_OFFSET_NONE;
            break;
        
        case TOOL_LEVEL_SILVER:
            
            tileDistance = 1;
            
            if (direction & 1) {
                
                if (entities[ENTITY_PLAYER].direction < DIRECTION_NE) {
                    temp2 = silverDiagonalFrontPattern[toolUse.stepIndex];
                } else {
                    temp2 = silverDiagonalBackPattern[toolUse.stepIndex]; 
                }

            } else if (entities[ENTITY_PLAYER].direction < DIRECTION_NE) {
                temp2 = silverCardinalFrontPattern[toolUse.stepIndex];
            } else {
                temp2 = silverCardinalBackPattern[toolUse.stepIndex];
            }
            
            break;
        
        case TOOL_LEVEL_GOLDEN:
            
            tileDistance = 2;

            if ((u8)direction < DIRECTION_NE) {
                temp2 = goldenFrontPattern[toolUse.stepIndex];
            } else {
                temp2 = goldenBackPattern[toolUse.stepIndex];
            }
            
            break;
        
    }

    range = (f32)tileDistance;
            
    vec = getOffsetTileCoordinates(range, temp2);
    currentGroundObjectIndex = getGroundObjectIndexFromPlayerPosition(range, temp2);
    
    if (wateringCanUses != 0) {

        if ((getGroundObjectToolInteractionFlags(currentGroundObjectIndex) & GROUND_OBJECT_WATERABLE) && vec.y != MAP_POSITION_INVALID_Y) {

            if (currentGroundObjectIndex == TILLED) {
                temp2 = TILLED_WATERED;            
            } else {
                temp2 = currentGroundObjectIndex + 1;
            }
            
            addGroundObjectToMap(gBaseMapIndex, temp2, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

            vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
            spawnToolEffectEntity(toolUse.stepIndex, 1, vec.x, vec.y, vec.z);

            if (gBaseMapIndex == POND) {
                blueMistFlowerPlot = temp2;
            }
            
        } else {

            vec = getGroundObjectWorldPosition(MAIN_MAP_INDEX, (u8)vec.x, (u8)vec.z);
            vec.y = entities[ENTITY_PLAYER].coordinates.y;

            spawnToolEffectEntity(toolUse.stepIndex, 1, vec.x, vec.y, vec.z);
            
        } 

        wateringCanUses--;
        
        if (toolUse.stepIndex == 0) {

            switch (gPlayer.currentToolLevel) {

                case TOOL_LEVEL_BASIC:
                    playSfx(WATERING_CAN_SFX);
                    break;
                case TOOL_LEVEL_SILVER:
                    playSfx(SILVER_WATERING_CAN_SFX);
                    break;
                case TOOL_LEVEL_GOLDEN:
                    playSfx(GOLDEN_WATERING_CAN_SFX);
                    break;
                
            }
            
        }
        
    }

    toolUse.stepIndex++;

    switch (gPlayer.currentToolLevel) {
            
        case TOOL_LEVEL_BASIC:
            toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            break;
        
        case TOOL_LEVEL_SILVER:

            if (toolUse.stepIndex == 3) {
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            }
    
            break;
        
        case TOOL_LEVEL_GOLDEN:

            if (toolUse.stepIndex == 9) {
                toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
            }
            
            break;
            
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3694);

void useMilker(void) {
    handleMilkCow();
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D36BC);

void useCowBell(void) {
    handleCallFarmAnimalsWithCowBell();
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D36E4);

void useBrush(void) {
    handleBrushFarmAnimal();
    handleBrushHorse();
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3714);

void useClippers(void) {
    handleShearSheep();
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D373C);

void useTurnipSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gSeason == SPRING || gBaseMapIndex == GREENHOUSE) {
            groundObjectIndex = TURNIP_PLANTED_STAGE_1;
        } else {
            groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
        
    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3958);

void usePotatoSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }

    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gSeason == SPRING || gBaseMapIndex == GREENHOUSE) {
          groundObjectIndex = POTATO_PLANTED_STAGE_1;
        } else {
          groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
        
    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3B74);

void useCabbageSeeds(void) {
 
    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {
        
        if (gSeason == SPRING || gBaseMapIndex == GREENHOUSE) {
          groundObjectIndex = CABBAGE_PLANTED_STAGE_1;
        } else {
          groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3D90);

void useTomatoSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gSeason == SUMMER || gBaseMapIndex == GREENHOUSE) {
          groundObjectIndex = TOMATO_PLANTED_STAGE_1;
        } else {
          groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D3FAC);

void useCornSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gSeason == SUMMER || gBaseMapIndex == GREENHOUSE) {
            groundObjectIndex = CORN_PLANTED_STAGE_1;
        } else {
            groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D41C8);

void useEggplantSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    }
    else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }

    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gSeason == AUTUMN || gBaseMapIndex == GREENHOUSE) {
            groundObjectIndex = EGGPLANT_PLANTED_STAGE_1;
        } else {
            groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }
        
        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D43E4);

void useStrawberrySeeds(void) {
    
    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    }
    else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }

    vec = getOffsetTileCoordinates(0.0f, directionalOffset);

    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        // leaving for reference
        //groundObjectIndex = ((-(gBaseMapIndex != 0x56) & ~0x28) | 0x44);

        groundObjectIndex = (gBaseMapIndex == GREENHOUSE) ? STRAWBERRY_PLANTED_STAGE_1 : OUT_OF_SEASON_GROUND_OBJECT;

        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

    }

    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }

    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D45F4);

void useMoonDropSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    }
    else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {
        
        // alternate for reference: (gSeason - 1 < 2U)
        if ((gSeason == SPRING || gSeason == SUMMER) || gBaseMapIndex == GREENHOUSE) {
            groundObjectIndex = MOONDROP_PLANTED_STAGE_1; 
        } else {
            groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }

        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);

    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4814);

void usePinkCatMintSeeds(void) {

    u8 direction;
    u8 directionalOffset;
    u8 groundObjectIndex;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if ((gSeason == SPRING || gSeason == SUMMER) || gBaseMapIndex == GREENHOUSE) {
            groundObjectIndex = PINK_CAT_MINT_PLANTED_STAGE_1; 
        } else {
            groundObjectIndex = OUT_OF_SEASON_GROUND_OBJECT;
        }

        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4A34);

void useBlueMistSeeds(void) {

    u8 direction;
    u8 directionalOffset;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    } else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {
        addGroundObjectToMap(gBaseMapIndex, BLUE_MIST_FLOWER_PLANTED_STAGE_1, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);
    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4C28);

void useChickenFeed(void) {
    
    u8 levelInteractionIndex;
    
    levelInteractionIndex = checkChickenFeedInteraction(gBaseMapIndex);
  
    if (levelInteractionIndex != 0xFF) {
        setChickenFeedSprite(levelInteractionIndex - 19);
        gChickens[levelInteractionIndex - 19].flags |= CHICKEN_FED;
    }
    
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;  

}

void useBall(void) {}

void useFeedingBottle(void) {}

void useUnknownTool(void) {}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4CC0);

void useFishingPole(void) {
    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4CD0);

void useMiraclePotion(void) {

    if (handleUseMiraclePotion()) {
        setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
    } else {
        clearDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
    }

    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4D1C);

void useCowMedicine(void) {

    if (handleAnimalMedicineUse()) {
        setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
    } else {
        clearDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
    }

    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D4D68);

void useGrassSeeds(void) {

    u8 direction;
    u8 directionalOffset;

    Vec3f vec;

    direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
    
    if (direction < DIRECTION_NE) {
        directionalOffset = toolSweepOffsetsLeft[toolUse.stepIndex];
    }
    else {
        directionalOffset = toolSweepOffsetsRight[toolUse.stepIndex];
    }
    
    vec = getOffsetTileCoordinates(0.0f, directionalOffset);
 
    if ((getGroundObjectToolInteractionFlags(getGroundObjectIndexFromPlayerPosition(0.0f, directionalOffset)) & GROUND_OBJECT_PLANTABLE) && vec.y != MAP_POSITION_INVALID_Y) {

        if (gBaseMapIndex == FARM) {
            addGroundObjectToMap(FARM, GRASS_PLANTED_STAGE_1, (u8)vec.x - groundObjectsGridX, (u8)vec.z - groundObjectsGridZ);    
        }

    }
    
    if (toolUse.stepIndex == 0) {
        playSfx(SEEDS_SFX);
    }
    
    toolUse.stepIndex++;
    
    if (toolUse.stepIndex == 9) {
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;
    }

}

 
//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handleBlueFeatherUse);

void handleBlueFeatherUse(void) {
     
    clearDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
    
    if (npcTalkingTo == NO_NPC) goto func_end;

    getBlueFeatherResponse(npcTalkingTo, 0);
    
    npcs[npcTalkingTo].animationMode = npcs[npcTalkingTo].defaultAnimationMode;
    
    setSpecialDialogueBit(USED_BLUE_FEATHER_DIALOGUE);
    
    switch (npcTalkingTo) {
        case MARIA:
            if (npcAffection[MARIA] >= MARRIAGE_READY_AFFECTION_THRESHOLD) {
                gWife = MARIA;   
                setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                setLifeEventBit(ENGAGED);
                setDefaultBabyName(MARIA);
            }
            break;
        case POPURI:
            if (npcAffection[POPURI] >= MARRIAGE_READY_AFFECTION_THRESHOLD) {
                gWife = POPURI;
                setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                setLifeEventBit(ENGAGED);
                setDefaultBabyName(POPURI);
            }
            break;
        case ELLI:
            if (npcAffection[ELLI] >= MARRIAGE_READY_AFFECTION_THRESHOLD) {
                gWife = ELLI;
                setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                setLifeEventBit(ENGAGED);
                setDefaultBabyName(ELLI);
            }
            break;
        case ANN:
            if (npcAffection[ANN] >= MARRIAGE_READY_AFFECTION_THRESHOLD) {
                gWife = ANN;
                setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                setLifeEventBit(ENGAGED);
                setDefaultBabyName(ANN);
            }
            break;
        case KAREN:
            if (npcAffection[KAREN] >= MARRIAGE_READY_AFFECTION_THRESHOLD) {
                gWife = KAREN;
                setDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL);
                setLifeEventBit(ENGAGED);
                setDefaultBabyName(KAREN);
            }
            break;
        default:
            break;
        }

    if (checkDailyEventBit(SUCCESSFULLY_USED_CONSUMABLE_TOOL)) {

        // use up blue feather if successful proposal
        gPlayer.currentTool = 0;

    }
    
func_end:
        toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", func_800D5130);

void useEmptyBottle(void) {

    if (checkWaterableSoilInteraction(gBaseMapIndex)) {
        gPlayer.bottleContents = BOTTLE_CONTENTS_WATER;
    } else if (checkWineBarrelInteraction(gBaseMapIndex) ) {
        gPlayer.bottleContents = BOTTLE_CONTENTS_WINE;
    } else {
        handleGetMilkWithBottle();
    }

    toolUse.toolUseState = TOOL_USE_STATE_INACTIVE;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", clearAllItemContextSlots);

// inline, used by initializeGameVariables
void clearAllItemContextSlots(void) {

    u8 i;

    for (i = 0; i < MAX_ITEM_CONTEXTS; i++) {

        itemInfo[i].position.x = 0;
        itemInfo[i].position.y = 0;
        itemInfo[i].position.z = 0;

        itemInfo[i].movement.x = 0;
        itemInfo[i].movement.y = 0;
        itemInfo[i].movement.z = 0;

        itemInfo[i].attachmentOffset.x = 0;
        itemInfo[i].attachmentOffset.y = 0;
        itemInfo[i].attachmentOffset.z = 0;

        itemInfo[i].unk_24 = 0;
        itemInfo[i].itemAnimationFrameCounter = 0;
        itemInfo[i].heldItemIndex = 0;
        itemInfo[i].stateIndex = 0;
        itemInfo[i].flags = 0;

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", loadActiveItemEntities);

void loadActiveItemEntities(void) {

    u8 i;
    
    for (i = 0; i < MAX_ITEM_CONTEXTS; i++) {
        if (itemInfo[i].flags & ITEM_CONTEXT_ACTIVE) {
            loadHeldItemEntity(i, itemInfo[i].heldItemIndex);
        }    
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", initializeHeldItem);

inline u8 initializeHeldItem(u8 index, u8 stateIndex, u32 heldItemIndex, u16 hasDirectionFrame, bool useAttachment) {

    itemInfo[index].stateIndex = stateIndex;
    itemInfo[index].heldItemIndex = heldItemIndex;
    itemInfo[index].flags = hasDirectionFrame | (useAttachment | ITEM_CONTEXT_ACTIVE);
    itemInfo[index].itemAnimationFrameCounter = 0;
    
    gItemBeingHeld = getHeldItemDialogueItemIndex(heldItemIndex);
    
    return index;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", allocateThrownItemSlot);

u8 allocateThrownItemSlot(u8 index, u8 stateIndex, u32 heldItemIndex, u16 hasDirectionFrame, bool useAttachment) {
    
    u8 found = FALSE;
    
    while (index < MAX_ITEM_CONTEXTS && !found) {
        
        if (!(itemInfo[index].flags & ITEM_CONTEXT_ACTIVE)) {
          found = TRUE;
        }
        else {
          index++;
        }

    }
    
    if (found) {
        
        index = initializeHeldItem(index, stateIndex, heldItemIndex, hasDirectionFrame, useAttachment);
    }
      
    else {
        index = 0xff;
    }
    
    return index;

}

#ifndef _JP

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", allocateGroundItemSlot);

u8 allocateGroundItemSlot(u8 index, u8 stateIndex, u32 heldItemIndex, u16 hasDirectionFrame, bool useAttachment) {
    
    u8 found = FALSE;
    
    while (index < MAX_ITEM_CONTEXTS && !found) {

        if (!(itemInfo[index].flags & ITEM_CONTEXT_ACTIVE)) {
          found = TRUE;
        }
        else {
          index++;
        }

    }

    if (found) {
        
        itemInfo[index].stateIndex = stateIndex;
        itemInfo[index].heldItemIndex = heldItemIndex;
        itemInfo[index].flags = hasDirectionFrame | (useAttachment | ITEM_CONTEXT_ACTIVE);
        itemInfo[index].itemAnimationFrameCounter = 0;

    } else {
        index = 0xff;
    }
    
    return index;

}

#endif

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", clearHeldItemSlot);

inline void clearHeldItemSlot(u8 index) {

    if (itemInfo[index].flags & ITEM_CONTEXT_ACTIVE) {
        deactivateEntity(ENTITY_ITEM_BASE_INDEX + index);
        itemInfo[index].stateIndex = ITEM_STATE_INACTIVE;
        itemInfo[index].flags = 0;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getItemContextHeldItemIndex);

inline u16 getItemContextHeldItemIndex(u8 index) {
    return itemInfo[index].heldItemIndex;
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", setItemState);

void setItemState(u8 index, u8 stateIndex) {

    if (itemInfo[index].flags & ITEM_CONTEXT_ACTIVE) {
        itemInfo[index].stateIndex = stateIndex;
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", setItemPosition);

inline void setItemPosition(u8 index, f32 x, f32 y, f32 z) {

    itemInfo[index].position.x = x;
    itemInfo[index].position.y = y;
    itemInfo[index].position.z = z;
    itemInfo[index].flags |= ITEM_CONTEXT_USE_POSITION;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", setItemAttachmentOffset);

inline void setItemAttachmentOffset(u8 index, f32 x, f32 y, f32 z) {

    itemInfo[index].attachmentOffset.x = x;
    itemInfo[index].attachmentOffset.y = y;
    itemInfo[index].attachmentOffset.z = z;
    itemInfo[index].flags |= ITEM_CONTEXT_USE_ATTACHMENT;
     
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", loadHeldItemEntity);

void loadHeldItemEntity(u8 itemIndex, u16 heldItemIndex) {

    itemInfo[itemIndex].heldItemIndex = heldItemIndex;

    loadEntity(ENTITY_ITEM_BASE_INDEX + itemIndex, itemEntityMetadata[heldItemIndex][0], TRUE);
    setCameraTrackingEntity(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);

    if (itemInfo[itemIndex].flags & ITEM_CONTEXT_USE_ATTACHMENT){
        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + itemIndex, ENTITY_PLAYER, TRACKING_MODE_ROTATE_OFFSET);
    } else {
        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + itemIndex, NO_ENTITY, 0xFF);
    }

    setEntityCollidable(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    setEntityYMovement(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    setEntityTracksCollisions(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    enableEntityMovement(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);

    setEntityColor(ENTITY_ITEM_BASE_INDEX + itemIndex, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.r, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.g, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.b, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.a);

    setEntityAttachmentOffset(ENTITY_ITEM_BASE_INDEX + itemIndex, 0, 0, 0);

    if (itemInfo[itemIndex].flags & ITEM_CONTEXT_HAS_DIRECTION_FRAME) {
        setEntityDirectionalAnimation(ENTITY_ITEM_BASE_INDEX + itemIndex, itemEntityMetadata[heldItemIndex][gSeason]);
    } else {
        setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemIndex, itemEntityMetadata[heldItemIndex][gSeason]);
    }

    if (itemPaletteOverrides[heldItemIndex] != 0xFFFF) {
        setEntityPaletteIndex(ENTITY_ITEM_BASE_INDEX + itemIndex, itemPaletteOverrides[heldItemIndex]);
    }

    setEntityShadow(ENTITY_ITEM_BASE_INDEX + itemIndex, 2);

    itemInfo[itemIndex].stateIndex = ITEM_STATE_INACTIVE;

}

u16 getItemFlags(u16 index) {
    return itemFlags[index];
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getItemAnimationIndex);

u16 getItemAnimationIndex(u16 index) {

  u16 result;
  
  result = itemEntityMetadata[index][gSeason];

  if (185 < index && index < 194) {
    result = 249;
  }

  if (193 < index && index < 202) {
    result = 250;
  }

  if (170 < index && index < 179) {
    result = 251;
  }

  return result;

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getItemStaminaIncreaseValue);

u8 getItemStaminaIncreaseValue(u16 index) {
    return itemStaminaRestorationValue[index];
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getItemFatigueReductionValue);

u8 getItemFatigueReductionValue(u16 index) {
    return itemFatigueReductionValue[index];
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handlePickUpGroundItem);

bool handlePickUpGroundItem(void) {

    u32 padding[4];
    
    u8 groundObjectIndex;
    u8 heldItemIndex;
    bool result = FALSE;
    
    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

        if (gPlayer.heldItem == 0) {

            groundObjectIndex = getGroundObjectIndexFromPlayerPosition(1.0f, FACING_OFFSET_NONE);

            if (groundObjectIndex != 0xFF) {
                heldItemIndex = getHeldItemIndexFromGroundObject(groundObjectIndex);
            }

            if (groundObjectIndex && (groundObjectIndex != 0xFF && heldItemIndex)) {

                gPlayer.heldItem = heldItemIndex;
                
                switch (groundObjectIndex) {

                    // replace with stalks
                    case TOMATO_RIPE ... TOMATO_RIPE_WATERED:
                        addGroundObjectToMapFromPlayerPosition(TOMATO_PLANT_STAGE_1, 1.0f, FACING_OFFSET_NONE);
                        break;
                    case CORN_RIPE ... CORN_RIPE_WATERED:
                        addGroundObjectToMapFromPlayerPosition(CORN_PLANT_STAGE_1, 1.0f, FACING_OFFSET_NONE);
                        break;
                    case EGGPLANT_RIPE ... EGGPLANT_RIPE_WATERED:
                        addGroundObjectToMapFromPlayerPosition(EGGPLANT_STALK_STAGE_1, 1.0f, FACING_OFFSET_NONE);
                        break;
                    
                    default:
                        
                        switch (getGroundObjectMapAdditionIndex(groundObjectIndex)) {

                            case 4:
                                addGroundObjectToMapFromPlayerPosition(TILLED, 1.0f, FACING_OFFSET_NONE);
                                break;
                            case 5:
                                addGroundObjectToMapFromPlayerPosition(TILLED_WATERED, 1.0f, FACING_OFFSET_NONE);
                                break;
                            default:
                                addGroundObjectToMapFromPlayerPosition(BASE_TILE, 1.0f, FACING_OFFSET_NONE);
                                break;
                            
                        }         

                        break;

                }
                
                result = TRUE;

            }
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handlePutDownHeldItem);

// handle putting objects down
bool handlePutDownHeldItem(u8 itemIndex) {

    Vec3f vec;
    Vec3f chickenPosition;
    Vec3f dogPosition;
    Vec3f babyPosition;
    u8 animalType;
    u16 heldItemIndex;
    u8 direction;
    u8 i;
    u8 levelInteractionIndex;
    
    bool result = FALSE;

    heldItemIndex = getItemContextHeldItemIndex(itemIndex);
    
    switch (heldItemIndex) {        
        
        case ROCK_HELD_ITEM:              
            addGroundObjectToMapFromPlayerPosition(SMALL_ROCK, 1.0f, FACING_OFFSET_NONE);
            setGroundObjects(mapControllers[MAIN_MAP_INDEX].mainMapIndex);
            break;
        
        case LOG_HELD_ITEM:
            if ((getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0, 32.0f) == 17) && (gBaseMapIndex == FARM)) {
                gLumber += adjustValue(gLumber, 1, MAX_LUMBER);
            } else {
                addGroundObjectToMapFromPlayerPosition(LOG, 1.0f, FACING_OFFSET_NONE);
                setGroundObjects(mapControllers[MAIN_MAP_INDEX].mainMapIndex);
            }
            break;

        // chicken and chick (multiple sprites per direction)
        case CHICKEN_HELD_ITEM:                                     
        case 97:                                     
        case 98:                                     
        case 99:                                     
        case 100:                                     
        case 101:                                     
        case 102:                                     
        case 103:                                     
        case 104:                                     
        case 105:                                     
        case 106:                                     
        case 107:                                     
        case 108:                                     
        case 109:                                     
        case 110:                                     
        case 111:                                     

            chickenPosition = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

            gChickens[gPlayer.heldAnimalIndex].coordinates = chickenPosition;

            gChickens[gPlayer.heldAnimalIndex].direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            gChickens[gPlayer.heldAnimalIndex].location = gBaseMapIndex;

            gChickens[gPlayer.heldAnimalIndex].flags &= ~CHICKEN_HELD;

            initializeChickenEntity(gPlayer.heldAnimalIndex);
            
            break;

        case DOG_HELD_ITEM:                                     
        case 89:                                     
        case 90:                                     
        case 91:                                     
        case 92:                                     
        case 93:                                     
        case 94:                                     
        case 95:                              

            dogPosition = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

            dogInfo.coordinates = dogPosition;

            dogInfo.direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            dogInfo.location = gBaseMapIndex;

            dogInfo.flags &= ~DOG_HELD;

            initializeDogEntity();
            
            break;

        case DOG_2_HELD_ITEM:                                     
        case 172:                                     
        case 173:                                     
        case 174:                                     
        case 175:                                     
        case 176:                                     
        case 177:                                     
        case 178:     
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_PLAYER_DOG, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);

            break;
        
        case PUPPY_1_HELD_ITEM:                                     
        case 124:                                     
        case 125:                                     
        case 126:                                     
        case 127:                                     
        case 128:                                     
        case 129:                                     
        case 130: 
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_NPC_DOG, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);

            break;

        case CAT_HELD_ITEM:                                     
        case 132:                                     
        case 133:                                     
        case 134:                                     
        case 135:                                     
        case 136:                                     
        case 137:                                     
        case 138:        
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_CAT, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);

            break;

        case FOX_HELD_ITEM:                                     
        case 140:                                     
        case 141:                                     
        case 142:                                     
        case 143:                                     
        case 144:                                     
        case 145:                                     
        case 146:   
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_FOX, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);

            break;       
                
        case SQUIRREL_HELD_ITEM:                                     
        case 148:                                     
        case 149:                                     
        case 150:                                     
        case 151:                                     
        case 152:                                     
        case 153:                                     
        case 154:  
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_SQUIRREL, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);

            break;     

        case RABBIT_HELD_ITEM:                                     
        case 156:                                     
        case 157:                                     
        case 158:                                     
        case 159:                                     
        case 160:                                     
        case 161:                                     
        case 162:         
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_BUNNY, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);
            break;     
        
        case MONKEY_HELD_ITEM:                                     
        case 164:                                     
        case 165:                                     
        case 166:                                     
        case 167:                                     
        case 168:                                     
        case 169:                                     
        case 170:    
            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));
            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            initializeMiscAnimalEntity(spawnMiscAnimal(MISC_ANIMAL_MONKEY, direction, vec.x, vec.y, vec.z), ANIMAL_ACTION_IDLE);
            break;     

        case BUTTERFLY_HELD_ITEM:                                     
        case LADYBUG_HELD_ITEM:                                     
        case CICADA_HELD_ITEM:                                     
        case HORNED_BEETLE_HELD_ITEM:                                     
        case STAG_BEETLE_HELD_ITEM:                                     
        case RED_DRAGONFLY_HELD_ITEM:                                     
        case CRICKET_HELD_ITEM:                  
            
            switch (heldItemIndex) {                          
                case BUTTERFLY_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_WHITE_BUTTERFLY;
                    break;
                case LADYBUG_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_LADYBUG;
                    break;
                case CICADA_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_CICADA;
                    break;
                case HORNED_BEETLE_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_HORNED_BEETLE;
                    break;
                case STAG_BEETLE_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_STAG_BEETLE;
                    break;
                case RED_DRAGONFLY_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_DRAGONFLY;
                    break;
                case CRICKET_HELD_ITEM:                                  
                    animalType = MISC_ANIMAL_CRICKET;
                    break;
            }

            vec = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

            direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            vec.y = entities[ENTITY_PLAYER].coordinates.y;
            
            initializeMiscAnimalEntity(spawnMiscAnimal(animalType, direction, vec.x, vec.y, vec.z), 1);

            break;

       case EGG_HELD_ITEM:                              

            gPlayer.heldAnimalIndex = initializeNewChicken(CHICKEN_EGG, 0xFF);

            gChickens[gPlayer.heldAnimalIndex].coordinates.x = 92.0f;
            gChickens[gPlayer.heldAnimalIndex].coordinates.y = 0;
            gChickens[gPlayer.heldAnimalIndex].coordinates.z = -148.0f;
            
            gChickens[gPlayer.heldAnimalIndex].direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            gChickens[gPlayer.heldAnimalIndex].location = gBaseMapIndex;
            
            gChickens[gPlayer.heldAnimalIndex].flags &= ~CHICKEN_HELD;
            gChickens[gPlayer.heldAnimalIndex].flags |= CHICKEN_EGG_INCUBATING;

            initializeChickenEntity(gPlayer.heldAnimalIndex);

            break;

        case FODDER_HELD_ITEM:                    

            levelInteractionIndex = checkBarnAnimalFeedInteraction(gBaseMapIndex);

            if (levelInteractionIndex == 18) {
                
                setBarnFodderSprite(8);

                for (i = 0; i < MAX_FARM_ANIMALS; i++) {
                    gFarmAnimals[i].flags |= FARM_ANIMAL_ATE_GRASS;
                }

            } else {
                
                setBarnFodderSprite(levelInteractionIndex - 19);
                gFarmAnimals[levelInteractionIndex - 19].flags |= FARM_ANIMAL_FED;
                
            }

            
            break;
        
        case BABY_HELD_ITEM:                                     
        case 187:                                     
        case 188:                                     
        case 189:                                     
        case 190:                                     
        case 191:                                     
        case 192:                                     
        case 193:                  

            npcs[BABY].levelIndex = HOUSE;
            npcs[BABY].startingCoordinates.y = 0;
            npcs[BABY].direction = DIRECTION_S;
            npcs[BABY].defaultAnimationMode = NPC_ANIMATION_WANDER;
            npcs[BABY].idleAnimation = 0;
            npcs[BABY].animationMode = NPC_ANIMATION_WANDER;

            npcs[BABY].startingCoordinates.x = -192.0f;
            npcs[BABY].startingCoordinates.z = -64.0f;
            
            npcs[BABY].flags |= NPC_ACTIVE;
            
            setDailyEventBit(PICKED_UP_BABY);
            setupNPCEntity(BABY, 0);

            break;
            
        case BABY_GROWN_HELD_ITEM:                                     
        case 195:                                     
        case 196:                                     
        case 197:                                     
        case 198:                                     
        case 199:                                     
        case 200:                                     
        case 201:                               

            babyPosition = projectEntityPosition(ENTITY_PLAYER, 32, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX));

            npcs[BABY].startingCoordinates = babyPosition;

            npcs[BABY].levelIndex = gBaseMapIndex;
            npcs[BABY].flags |= NPC_ACTIVE;

            npcs[BABY].direction = convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX);
            npcs[BABY].defaultAnimationMode = NPC_ANIMATION_CUSTOM;
            npcs[BABY].idleAnimation = 57;
            npcs[BABY].animationMode = NPC_ANIMATION_CUSTOM;
            
            setDailyEventBit(PICKED_UP_BABY);
            setupNPCEntity(BABY, 0);
            
            break;
        
    }


    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", getHeldItemDialogueItemIndex);

u8 getHeldItemDialogueItemIndex(u8 index) {
    return heldItemDialogueItemIndices[index];
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", showHeldItemText);

void showHeldItemText(u8 index) {

    u16 textIndex;

    switch (index) {
        case CHICKEN_HELD_ITEM ... 111:
            textIndex =  gPlayer.heldAnimalIndex + 245;
            break;
        default:
            textIndex = itemTextIndices[index];
            break;
    }

    showTextBox(TEXT_BOX_WITHOUT_AVATAR, LEVEL_INTERACTIONS_TEXT_INDEX, textIndex, 0, TEXT_RENDER_MODE_INSTANT);

}

// alternate for reference
// void showHeldItemText(u8 index) {
    
//     s32 temp;
//     u16 temp2;

//     temp = index;
    
//     if (temp < 0x70) {
//         if (temp > 0x5F) {
//             temp2 = gPlayer.heldAnimalIndex + 0xF5;
//             goto func_end;
//         } 
//     } 

// 
//     temp2 = D_80118000[index];
    
// func_end:
//     showTextBox(1, LEVEL_INTERACTIONS_TEXT_INDEX, temp2, 0, 2);
// }

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", processItemShipping);

void processItemShipping(u8 index) {

    u32 result;
    
    dailyShippingBinValue += adjustValue(dailyShippingBinValue, itemShippingValues[index], MAX_TOTAL_SHIPPING);
     
    switch (index) {
        case TURNIP_HELD_ITEM:
            totalTurnipsShipped += adjustValue(totalTurnipsShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case POTATO_HELD_ITEM:
            totalPotatoesShipped += adjustValue(totalPotatoesShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case EGGPLANT_HELD_ITEM:
            totalEggplantsShipped += adjustValue(totalEggplantsShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case CABBAGE_HELD_ITEM:
            totalCabbageShipped += adjustValue(totalCabbageShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case STRAWBERRY_HELD_ITEM:
            totalStrawberriesShipped += adjustValue(totalStrawberriesShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case TOMATO_HELD_ITEM:
            totalTomatoesShipped += adjustValue(totalTomatoesShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case CORN_HELD_ITEM:
            totalCornShipped += adjustValue(totalCornShipped, 1, MAX_ITEM_SHIPPING_VALUE);
            gTotalCropsShipped += adjustValue(gTotalCropsShipped, 1, MAX_TOTAL_CROPS_SHIPPED);
            break;
        case SMALL_MILK_HELD_ITEM:
        case MEDIUM_MILK_HELD_ITEM:
        case LARGE_MILK_HELD_ITEM:
        case GOLDEN_MILK_HELD_ITEM:
            gTotalMilkShipped += adjustValue(gTotalMilkShipped, 1, MAX_ANIMAL_ITEM_SHIPPED);
            break;
        case EGG_HELD_ITEM:
            gTotalEggsShipped += adjustValue(gTotalEggsShipped, 1, MAX_ANIMAL_ITEM_SHIPPED);
            break;
            
    }

    handleHorseShippingItem();

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handleFeedDog);

inline void handleFeedDog(void) {
    setMapObjectAnimation(MAIN_MAP_INDEX, 0, 19);
    setDailyEventBit(FED_DOG);
}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", handleItemDroppedInWater);

void handleItemDroppedInWater(u8 heldItemIndex, u8 itemIndex) {

    u8 levelInteractionIndex;
    u8 flags;
    
    itemInfo[itemIndex].attachmentOffset.x = 0;
    itemInfo[itemIndex].attachmentOffset.y = 0;
    itemInfo[itemIndex].attachmentOffset.z = 0;
    itemInfo[itemIndex].flags |= ITEM_CONTEXT_USE_ATTACHMENT;

    setEntityMovementVector(ENTITY_ITEM_BASE_INDEX + itemIndex, 0.0f, 0.0f, 0.0f, 0.0f);
    setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + itemIndex, NO_ENTITY, 0xFF);
    
    setEntityCollidable(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    setEntityYMovement(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    setEntityTracksCollisions(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);
    enableEntityMovement(ENTITY_ITEM_BASE_INDEX + itemIndex, FALSE);

    if (gBaseMapIndex == FARM) {
        
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);

        if (levelInteractionIndex == 27 || levelInteractionIndex == 28 || levelInteractionIndex == 29) {
            setItemPosition(itemIndex, 288.0f, 80.0f, -404.0f);
            setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemIndex, 233);
        } 

    }
    
    if (gBaseMapIndex == MOUNTAIN_1) {
        
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 40.0f);
        
        if (levelInteractionIndex == 16 || levelInteractionIndex == 20) {
            setItemPosition(itemIndex, 160.0f, 64.0f, -128.0f);
            setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemIndex, 233);
        }
        
        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {

            // fish
            if (!checkLifeEventBit(MET_KAPPA) && !checkDailyEventBit(MOUNTAIN_1_CUTSCENE_DAILY) && (itemInfo[itemIndex].heldItemIndex == SMALL_FISH_HELD_ITEM || itemInfo[itemIndex].heldItemIndex == MEDIUM_FISH_HELD_ITEM) && 8 < gHour && gHour < 17) {
                setDailyEventBit(KAPPA_FISH_OFFERING_DAILY);
            }

            if (!checkLifeEventBit(KAPPA_POWER_NUT_GIFT) && !checkDailyEventBit(MOUNTAIN_1_CUTSCENE_DAILY) && itemInfo[itemIndex].heldItemIndex == LARGE_FISH_HELD_ITEM && 8 < gHour && gHour < 17) {
                setDailyEventBit(KAPPA_LARGE_FISH_OFFERING_DAILY);
            }

        }
        
    }

    if (gBaseMapIndex == POND) {
        
        levelInteractionIndex = getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 32.0f);
        
        if (levelInteractionIndex == 16) {
            setItemPosition(itemIndex, -16.0f, 80.0f, -224.0f);
            setEntityAnimation(ENTITY_ITEM_BASE_INDEX + itemIndex, 233);
        }
        
        if (!(gCutsceneFlags & CUTSCENE_ACTIVE)) {
            if (!checkDailyEventBit(HARVEST_GODDESS_INTERACTION) && (itemFlags[itemInfo[itemIndex].heldItemIndex] & ITEM_HARVEST_GODDESS_OFFERABLE) && 8 < gHour && gHour < 17) {
                setDailyEventBit(HARVEST_GODDESS_OFFERING);    
            }
        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/game/itemHandlers", updateHeldItemState);

// handle thrown/dropped items
void updateHeldItemState(void) {

    Vec3f vec;
    u8 i = 0;
    bool stateChanged;

    for (i = 0; i < MAX_ITEM_CONTEXTS; i++) {

        if (itemInfo[i].flags & ITEM_CONTEXT_ACTIVE) {
            
            do {

                stateChanged = FALSE;
                
                switch (itemInfo[i].stateIndex) {

                    case ITEM_STATE_HELD:
                        loadHeldItemEntity(i, itemInfo[i].heldItemIndex);
                        setItemAttachmentOffset(i, 0.0f, 14.0f, 20.0f);
                        break;

                    case ITEM_STATE_DIALOGUE_SELECTION:
                        loadHeldItemEntity(i, itemInfo[i].heldItemIndex);
                        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + i, ENTITY_PLAYER, 0);
                        setItemAttachmentOffset(i, -16.0f, 24.0f, 8.0f);
                        break;

                    case ITEM_STATE_TOOL_ACQUIRED:
                        loadHeldItemEntity(i, itemInfo[i].heldItemIndex);
                        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + i, ENTITY_PLAYER, 0);
                        setItemAttachmentOffset(i, -16.0f, 64.0f, 8.0f);
                        break;

                    case ITEM_STATE_THROW_START:
                        loadHeldItemEntity(i, itemInfo[i].heldItemIndex);
                        setItemAttachmentOffset(i, 0.0f, 32.0f, 16.0f);
                        itemInfo[i].stateIndex = ITEM_STATE_THROW_MOTION;
                        break;

                    case ITEM_STATE_THROW_MOTION:

                        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + i, NO_ENTITY, 0xFF);

                        vec = getMovementVectorFromDirection(4.0f, convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX), 0.0f);

                        itemInfo[i].movement = vec;

                        itemInfo[i].movement.y = entities[ENTITY_ITEM_BASE_INDEX + i].coordinates.y;

                        itemInfo[i].itemAnimationFrameCounter = 0;
                        itemInfo[i].stateIndex = ITEM_STATE_THROW_FLIGHT;

                        break;

                    case ITEM_STATE_THROW_FLIGHT:
                        
                        if (entities[ENTITY_ITEM_BASE_INDEX + i].flags & ENTITY_TOUCHING_GROUND) {
                            
                            itemInfo[i].movement.x = 0;
                            itemInfo[i].movement.y = 0;
                            itemInfo[i].movement.z = 0;
                            
                            setCameraTrackingEntity(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                            setEntityCollidable(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                            setEntityYMovement(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                            setEntityTracksCollisions(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                            enableEntityMovement(ENTITY_ITEM_BASE_INDEX + i, FALSE);

                            itemInfo[i].stateIndex = ITEM_STATE_THROW_LANDED;

                            stateChanged = TRUE;

                        } else {

                            // parabolic equation for throwing items
                            entities[ENTITY_ITEM_BASE_INDEX + i].coordinates.y = itemInfo[i].movement.y + (f32)(itemInfo[i].itemAnimationFrameCounter * itemInfo[i].itemAnimationFrameCounter) * -0.5f;
                            itemInfo[i].itemAnimationFrameCounter++;

                        }

                        break;

                    default:
                        break;

                    case ITEM_STATE_THROW_LANDED:

                        deactivateEntity(ENTITY_ITEM_BASE_INDEX + i);
                        loadEntity(ENTITY_ITEM_BASE_INDEX + i, ENTITY_ASSET_ITEM_IMPACT, 1);
                        setEntityColor(ENTITY_ITEM_BASE_INDEX + i, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.r, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.g, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.b, mainMap[MAIN_MAP_INDEX].mapGlobals.currentRGBA.a);
                        setEntityMovementVector(ENTITY_ITEM_BASE_INDEX + i, 0.0f, 0.0f, 0.0f, 0.0f);
                        setCameraTrackingEntity(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + i, NO_ENTITY, 0xFF);
                        setEntityCollidable(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                        setEntityYMovement(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                        setEntityTracksCollisions(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                        enableEntityMovement(ENTITY_ITEM_BASE_INDEX + i, FALSE);
                        setEntityAnimation(ENTITY_ITEM_BASE_INDEX + i, itemSpriteAnimations[itemInfo[i].heldItemIndex][gSeason-1]);

                        itemInfo[i].stateIndex = ITEM_STATE_CLEANUP;

                        if (itemFlags[itemInfo[i].heldItemIndex] & ITEM_EATABLE) {
                            gHappiness += adjustValue(gHappiness, -1, MAX_HAPPINESS);
                        }

                        break;

                    case ITEM_STATE_PICKUP:

                        setItemAttachmentOffset(i, 0.0f, 8.0f, 20.0f);

                        loadHeldItemEntity(i, itemInfo[i].heldItemIndex);

                        break;

                    case ITEM_STATE_PICKUP_DONE:
                        setItemAttachmentOffset(i, 0.0f, 14.0f, 20.0f);
                        itemInfo[i].stateIndex = ITEM_STATE_INACTIVE;

                        break;

                    case ITEM_STATE_PLACE:
                        setItemAttachmentOffset(i, 0.0f, 8.0f, 20.0f);

                        break;

                    case ITEM_STATE_PUT_DOWN:

                        handlePutDownHeldItem(i);

                        clearHeldItemSlot(i);

                        break;

                    case ITEM_STATE_EATING:
                        
                        setEntityTrackingTarget(ENTITY_ITEM_BASE_INDEX + i, ENTITY_PLAYER, 0);
                        
                        setItemAttachmentOffset(i, -16.0f, 32.0f, 8.0f);

                        break;

                    case ITEM_STATE_SHIP:

                        processItemShipping(itemInfo[i].heldItemIndex);

                        switch (gBaseMapIndex) {

                            // update shipping bin geometry
                            case FARM:
                                activateMapAddition(MAIN_MAP_INDEX, 18, 0);
                                playSfx(ITEM_PLUCK_SFX);
                                break;

                            case BARN:
                                activateMapAddition(MAIN_MAP_INDEX, 0, 0);
                                playSfx(ITEM_PLUCK_SFX);
                                break;

                            case COOP:
                                activateMapAddition(MAIN_MAP_INDEX, 0, 0);
                                playSfx(ITEM_PLUCK_SFX);
                                break;

                            case GREENHOUSE:
                                activateMapAddition(MAIN_MAP_INDEX, 0, 0);
                                playSfx(ITEM_PLUCK_SFX);
                                break;

                        }

                        deactivateEntity(ENTITY_ITEM_BASE_INDEX + i);
                        itemInfo[i].stateIndex = ITEM_STATE_CLEANUP;

                        break;

                    case ITEM_STATE_DOG_BOWL:
                        setItemAttachmentOffset(i, 0.0f, 8.0f, 20.0f);
                        break;

                    case ITEM_STATE_FEED_DOG:
                        handleFeedDog();
                        deactivateEntity(ENTITY_ITEM_BASE_INDEX + i);
                        itemInfo[i].stateIndex = ITEM_STATE_CLEANUP;
                        break;

                    case ITEM_STATE_RAISED:
                        setItemAttachmentOffset(i, 0.0f, 32.0f, 16.0f);
                        break;

                    case ITEM_STATE_RAISED_ALT:
                        setItemAttachmentOffset(i, 0.0f, 32.0f, 16.0f);
                        break;

                    case ITEM_STATE_DROP_IN_WATER:
                        handleItemDroppedInWater(itemInfo[i].heldItemIndex, i);
                        playSfx(PLOP_SFX);
                        itemInfo[i].stateIndex = ITEM_STATE_CLEANUP;
                        break;

                    // after throwing item
                    case ITEM_STATE_CLEANUP:

                        // wait 30 frames before removing item
                        if (checkEntityAnimationStateChanged(ENTITY_ITEM_BASE_INDEX + i) || !(itemInfo[i].itemAnimationFrameCounter < 30)) {

                            clearHeldItemSlot(i);
                            
                            if (checkDailyEventBit(HARVEST_GODDESS_OFFERING)) {
                                
                                if (checkSpecialDialogueBit(HARVEST_GODDESS_OFFERING_ADVICE_DIALOGUE)) {
                                    
                                    if (!checkSpecialDialogueBit(GRAPEVINE_SPIRIT_AWAKENED_DIALOGUE)) {
                                         gCutsceneIndex = CUTSCENE_MOUNTAIN_HARVEST_GODDESS_GRAPEVINE_OFFERING;
                                    } else {
                                         gCutsceneIndex = CUTSCENE_MOUNTAIN_HARVEST_GODDESS_OFFERING;
                                    }

                                } else {
                                    gCutsceneIndex = CUTSCENE_MOUNTAIN_HARVEST_GODDESS_OFFERING;
                                }

                                loadCutscene(FALSE);

                            }

                            if (checkDailyEventBit(KAPPA_FISH_OFFERING_DAILY)) {
                                gCutsceneIndex = CUTSCENE_MOUNTAIN_KAPPA_GIFT;
                                loadCutscene(FALSE);
                            }

                            if (checkDailyEventBit(KAPPA_LARGE_FISH_OFFERING_DAILY)) {
                                gCutsceneIndex = CUTSCENE_MOUNTAIN_KAPPA_POWER_NUT;
                                loadCutscene(FALSE);
                            } 
                            
                        } else {
                            itemInfo[i].itemAnimationFrameCounter++;
                        }
                        
                        break;
                    
                }
                
            } while (stateChanged);

            if (itemInfo[i].flags & ITEM_CONTEXT_USE_POSITION) {
                setEntityCoordinates(ENTITY_ITEM_BASE_INDEX + i, itemInfo[i].position.x, itemInfo[i].position.y, itemInfo[i].position.z);
            }
            
            if (itemInfo[i].flags & ITEM_CONTEXT_USE_ATTACHMENT) {
                setEntityAttachmentOffset(ENTITY_ITEM_BASE_INDEX + i, itemInfo[i].attachmentOffset.x, itemInfo[i].attachmentOffset.y, itemInfo[i].attachmentOffset.z);
            }
            
            setEntityMovementVector(ENTITY_ITEM_BASE_INDEX + i, itemInfo[i].movement.x, 0.0f, itemInfo[i].movement.z, 4.0f);
            setEntityDirection(ENTITY_ITEM_BASE_INDEX + i, entities[ENTITY_PLAYER].direction);
            
        }
        
    }
    
}