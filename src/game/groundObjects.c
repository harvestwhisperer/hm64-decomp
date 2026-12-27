#include "common.h"

#include "game/groundObjects.h"

#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"

#include "data/fieldTileMaps/fieldTiles.h"
#include "game/game.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/time.h"
#include "game/weather.h"

#include "assetIndices/maps.h"

// bss
u8 farmFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 topOfMountain1FieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 moonMountainFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 pondFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 caveFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 mineFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 greenhouseFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 mountain1FieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 mountain2FieldTiles[FIELD_HEIGHT][FIELD_WIDTH];
u8 ranchFieldTiles[FIELD_HEIGHT][FIELD_WIDTH];

// shared bss
u8 blueMistFlowerPlot;

// data
GroundObjectInfo groundObjectsInfo[MAX_FIELD_OBJECTS] = {
    { 0xFF, 0, 0, 0, GROUND_OBJECT_PLACEABLE },
    { 8, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_PLACEABLE },
    { 4, 0, 0, GROUND_OBJECT_TILLABLE | GROUND_OBJECT_HAMMERABLE | GROUND_OBJECT_WATERABLE | GROUND_OBJECT_PLANTABLE, GROUND_OBJECT_PLACEABLE },
    { 5, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_HAMMERABLE | GROUND_OBJECT_PLANTABLE), GROUND_OBJECT_DRIES_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 8, 1, ROCK_HELD_ITEM, GROUND_OBJECT_HAMMERABLE, 0 },
    { 8, 2, WEED_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 8, 3, LOG_HELD_ITEM, 0, 0 },
    { 8, 4, 0, GROUND_OBJECT_HAMMERABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 5, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 5, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 5, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 5, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 6, TURNIP_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 6, TURNIP_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 7, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 8, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 8, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 8, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 8, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 8, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 8, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 9, POTATO_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 9, POTATO_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 10, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 11, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 11, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 11, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 11, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 12, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 12, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 12, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 12, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 12, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 12, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 13, EGGPLANT_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 13, EGGPLANT_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 14, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 15, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 15, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 15, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 15, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 16, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 16, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 16, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 16, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 17, CABBAGE_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 17, CABBAGE_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 18, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 19, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 19, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 19, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 19, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 20, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 20, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 20, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 20, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 21, STRAWBERRY_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 21, STRAWBERRY_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 22, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 23, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 23, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 23, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 23, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 24, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 24, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 24, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 24, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 25, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 25, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 25, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 25, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 25, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 25, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 26, TOMATO_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 26, TOMATO_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 27, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 28, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 28, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 28, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 28, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 28, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 28, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 29, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 29, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 29, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 29, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 29, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 29, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 30, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 30, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 30, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 30, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 30, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 30, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 30, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 30, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 31, CORN_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 31, CORN_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 32, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 0, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 0, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 0, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 1, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 1, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 1, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 2, 0, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_PLACEABLE },
    { 3, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_REGROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 33, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 33, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 33, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 33, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 34, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 34, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 34, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 34, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 35, MOONDROP_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 35, MOONDROP_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 36, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_GROWS_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 4, 37, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 37, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 37, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 37, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 37, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 37, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 38, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 38, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 38, 0, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 38, 0, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 39, PINK_CAT_MINT_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 },
    { 5, 39, PINK_CAT_MINT_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 4, 40, 0, GROUND_OBJECT_CUTTABLE, 0 },
    { 6, 0, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 7, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 6, 0, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 7, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 6, 0, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 7, 0, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 41, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 5, 41, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 41, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 5, 41, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 41, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 5, 41, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 42, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 5, 42, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 42, 0, GROUND_OBJECT_WATERABLE, 0 },
    { 5, 42, 0, 0, GROUND_OBJECT_GROWS_OVERNIGHT },
    { 4, 43, 0, GROUND_OBJECT_WATERABLE, 0 }, // herb
    { 5, 43, 0, 0, GROUND_OBJECT_DRIES_OVERNIGHT }, // herb
    { 0xFF, 44, 0, GROUND_OBJECT_HAMMERABLE, 0 },
    { 0xFF, 0xFF, 0, GROUND_OBJECT_HAMMERABLE, 0 },
    { 0xFF, 0xFF, 0, GROUND_OBJECT_HAMMERABLE, 0 },
    { 0xFF, 0xFF, 0, GROUND_OBJECT_HAMMERABLE, 0 },
    { 0xFF, 45, 0, GROUND_OBJECT_CHOPPABLE, 0 }, // cabbage
    { 0xFF, 0xFF, 0, GROUND_OBJECT_CHOPPABLE, 0 },
    { 0xFF, 0xFF, 0, GROUND_OBJECT_CHOPPABLE, 0 },
    { 0xFF, 0xFF, 0, GROUND_OBJECT_CHOPPABLE, 0 },
    { 0xFF, 48, MEDICINAL_HERB_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 49, EDIBLE_HERB_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 }, 
    { 0xFF, 50, VERYBERRY_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 51, TROPICAL_FRUIT_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 52, WALNUT_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 }, 
    { 0xFF, 53, WILD_GRAPES_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 54, MUSHROOM_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 55, POISONOUS_MUSHROOM_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 },
    { 0xFF, 56, BERRY_OF_THE_FULLMOON_HELD_ITEM, GROUND_OBJECT_CUTTABLE, 0 }, // berry of fullmoon
    { 0xFF, 35, MOONDROP_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE | GROUND_OBJECT_WATERABLE, 0 }, // turnip
    { 0xFF, 35, MOONDROP_FLOWER_HELD_ITEM, GROUND_OBJECT_CUTTABLE, GROUND_OBJECT_DRIES_OVERNIGHT },
    { 6, 0, 0, (GROUND_OBJECT_TILLABLE | GROUND_OBJECT_WATERABLE), GROUND_OBJECT_PLACEABLE },
    { 7, 0, 0, GROUND_OBJECT_TILLABLE, GROUND_OBJECT_DRIES_OVERNIGHT | GROUND_OBJECT_PLACEABLE },
    { 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
};

// forward declarations
u8 getGroundObjectIndexFromTilePosition(u8 mapIndex, u8 widthIndex, u8 heightIndex);


//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", setMapGroundObjects);

void setMapGroundObjects(u8 mapIndex) {

    u8 i, j;
    
    switch (mapIndex) {

        case FARM:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (farmFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, farmFieldTiles[i][j], j, i);
                    }
                }
            }
            break;

        case GREENHOUSE:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (greenhouseFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, greenhouseFieldTiles[i][j], j, i);
                    }
                }
            }
            break;

        case MOUNTAIN_1:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (mountain1FieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, mountain1FieldTiles[i][j], j, i);
                    }
                }
            }
            break;

        case MOUNTAIN_2:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (mountain2FieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, mountain2FieldTiles[i][j], j, i);
                    }
                }
            }
            break;    

        case TOP_OF_MOUNTAIN_1:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (topOfMountain1FieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, topOfMountain1FieldTiles[i][j], j, i);
                    }
                }
            }
            break;    

        case MOON_MOUNTAIN:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (moonMountainFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, moonMountainFieldTiles[i][j], j, i);
                    }
                }
            }
            break;    

        case POND:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (pondFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, pondFieldTiles[i][j], j, i);
                    }
                }
            }
            break;

        case CAVE:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (caveFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, caveFieldTiles[i][j], j, i);
                    }
                }
            }
            break;    

        case MINE:
        case MINE_2:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (mineFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, mineFieldTiles[i][j], j, i);
                    }
                }
            }
            break;    

        case RANCH:
            for (i = 0; i < FIELD_HEIGHT; i++) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    if (ranchFieldTiles[i][j]) {
                        addGroundObjectToMap(mapIndex, ranchFieldTiles[i][j], j, i);
                    }
                }
            }
            break;   

    }
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", clearForagableObjects);

void clearForagableObjects(u8 mapIndex) {

    u8 i, j;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {

        for (j = 0; j < FIELD_WIDTH; j++) {

            switch (mapIndex) {

                case MOUNTAIN_1:
                    mountain1FieldTiles[i][j] = 0;
                    break;
                case MOUNTAIN_2:
                    mountain2FieldTiles[i][j] = 0;
                    break;
                case TOP_OF_MOUNTAIN_1:
                    topOfMountain1FieldTiles[i][j] = 0;
                    break;
                case MOON_MOUNTAIN:
                    moonMountainFieldTiles[i][j] = 0;
                    break;
                case POND:
                    pondFieldTiles[i][j] = 0;
                    break;
                case CAVE:
                    caveFieldTiles[i][j] = 0;
                    break;
                case MINE:
                case MINE_2:
                    mineFieldTiles[i][j] = 0;
                    break;
                case RANCH:
                    ranchFieldTiles[i][j] = 0;
                    break;

            }
        
        }

    }   

}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", setDefaultGroundObjectsForLevel);

void setDefaultGroundObjectsForLevel(void) {

    u8 i, j;

    for (i = 0; i < FIELD_HEIGHT; i++) {

        for (j = 0; j < FIELD_WIDTH; j++) {
            mountain1FieldTiles[i][j] = 0;
            mountain2FieldTiles[i][j] = 0;
            topOfMountain1FieldTiles[i][j] = 0;
            moonMountainFieldTiles[i][j] = 0;
            pondFieldTiles[i][j] = 0;
            caveFieldTiles[i][j] = 0;
            mineFieldTiles[i][j] = 0;
            ranchFieldTiles[i][j] = 0;
        }
        
    }

    switch (gSeason) {

        case SPRING:

            if (gBaseMapIndex != MOUNTAIN_1) {
                mountain1FieldTiles[22][12] = WEED;
                mountain1FieldTiles[20][13] = WEED;
                mountain1FieldTiles[22][4] = WEED;
                mountain1FieldTiles[17][13] = EDIBLE_HERB_FIELD;
                mountain1FieldTiles[14][15] = VERYBERRY_FRUIT_FIELD;
                mountain1FieldTiles[12][10] = MOONDROP_PLANT_FIELD;
                
                mountain1FieldTiles[2][16] = STUMP;
                mountain1FieldTiles[2][17] = STUMP_NE;
                mountain1FieldTiles[3][16] = STUMP_SW;
                mountain1FieldTiles[3][17] = STUMP_SE;
            }

            if (gBaseMapIndex != MOUNTAIN_2) {
                mountain2FieldTiles[23][5] = WEED;
                mountain2FieldTiles[16][1] = VERYBERRY_FRUIT_FIELD;
                mountain2FieldTiles[23][6] = MOONDROP_PLANT_FIELD;

                mountain2FieldTiles[20][8] = STUMP;
                mountain2FieldTiles[20][9] = STUMP_NE;
                mountain2FieldTiles[21][8] = STUMP_SW;
                mountain2FieldTiles[21][9] = STUMP_SE;

                mountain2FieldTiles[9][6] = STUMP;
                mountain2FieldTiles[9][7] = STUMP_NE;
                mountain2FieldTiles[10][6] = STUMP_SW;
                mountain2FieldTiles[10][7] = STUMP_SE;
            }

            if (gBaseMapIndex != TOP_OF_MOUNTAIN_1) {
                
                if (!(checkLifeEventBit(HOT_SPRINGS_COMPLETED)) && gYear == 1 && ((gSeason < WINTER) || ((gSeason == WINTER) && (gDayOfMonth < 12)))) {
                    topOfMountain1FieldTiles[3][7] = WEED;
                    topOfMountain1FieldTiles[9][16] = VERYBERRY_FRUIT_FIELD;
                    topOfMountain1FieldTiles[3][14] = MOONDROP_PLANT_FIELD;

                    topOfMountain1FieldTiles[4][6] = STUMP;
                    topOfMountain1FieldTiles[4][7] = STUMP_NE;
                    topOfMountain1FieldTiles[5][6] = STUMP_SW;
                    topOfMountain1FieldTiles[5][7] = STUMP_SE;

                    topOfMountain1FieldTiles[7][7] = STUMP;
                    topOfMountain1FieldTiles[7][8] = STUMP_NE;
                    topOfMountain1FieldTiles[8][7] = STUMP_SW;
                    topOfMountain1FieldTiles[8][8] = STUMP_SE;

                    topOfMountain1FieldTiles[5][10] = STUMP;
                    topOfMountain1FieldTiles[5][11] = STUMP_NE;
                    topOfMountain1FieldTiles[6][10] = STUMP_SW;
                    topOfMountain1FieldTiles[6][11] = STUMP_SE;
                }
                
            }
    
            if (gBaseMapIndex != CAVE) {
                
                caveFieldTiles[3][9] = EDIBLE_HERB_FIELD;
                caveFieldTiles[2][3] = MEDICINAL_HERB_FIELD;
                caveFieldTiles[3][4] = MEDICINAL_HERB_FIELD;
    
            }
    
            if (gBaseMapIndex != POND) {
                
                pondFieldTiles[3][5] = MEDICINAL_HERB_FIELD;
                pondFieldTiles[4][14] = VERYBERRY_FRUIT_FIELD;
                pondFieldTiles[3][10] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[8][9] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[8][6] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[3][4] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[2][1] = MOONDROP_PLANT_FIELD;

                pondFieldTiles[4][12] = STUMP;
                pondFieldTiles[4][13] = STUMP_NE;
                pondFieldTiles[5][12] = STUMP_SW;
                pondFieldTiles[5][13] = STUMP_SE;
                
                if (blueMistFlowerPlot) {
                    pondFieldTiles[5][3] = blueMistFlowerPlot;
                }
                
            }
    
            if (gBaseMapIndex != RANCH && npcAffection[GRAY] >= 150) {
                memcpy((u32)&ranchFieldTiles, (u32)ranchMoondropPatchFieldTiles, FIELD_WIDTH * FIELD_HEIGHT);
            }

        break;

        case SUMMER:

            if (gBaseMapIndex != MOUNTAIN_1) {

                mountain1FieldTiles[22][12] = WEED;
                mountain1FieldTiles[20][13] = WEED;
                mountain1FieldTiles[22][4] = WEED;
                mountain1FieldTiles[17][13] = EDIBLE_HERB_FIELD;
                mountain1FieldTiles[12][10] = MOONDROP_PLANT_FIELD;
                mountain1FieldTiles[16][0] = WALNUT_FIELD;

                mountain1FieldTiles[2][16] = STUMP;
                mountain1FieldTiles[2][17] = STUMP_NE;
                mountain1FieldTiles[3][16] = STUMP_SW;
                mountain1FieldTiles[3][17] = STUMP_SE;
            }

            if (gBaseMapIndex != MOUNTAIN_2) {

                mountain2FieldTiles[23][5] = WEED;
                mountain2FieldTiles[23][6] = MOONDROP_PLANT_FIELD;
                mountain2FieldTiles[12][13] = WALNUT_FIELD;

                mountain2FieldTiles[20][8] = STUMP;
                mountain2FieldTiles[20][9] = STUMP_NE;
                mountain2FieldTiles[21][8] = STUMP_SW;
                mountain2FieldTiles[21][9] = STUMP_SE;

                mountain2FieldTiles[11][7] = STUMP_SE;
                mountain2FieldTiles[10][6] = STUMP;
                mountain2FieldTiles[10][7] = STUMP_NE;
                mountain2FieldTiles[11][6] = STUMP_SW;

                mountain2FieldTiles[7][2] = TROPICAL_FRUIT_FIELD;
            }

            if (gBaseMapIndex != TOP_OF_MOUNTAIN_1) {
                if (!(checkLifeEventBit(HOT_SPRINGS_COMPLETED)) && gYear == 1 && ((gSeason < WINTER) || (gSeason == WINTER && gDayOfMonth < 12))) {
                    topOfMountain1FieldTiles[3][7] = WEED;
                    topOfMountain1FieldTiles[3][14] = MOONDROP_PLANT_FIELD;

                    topOfMountain1FieldTiles[4][6] = STUMP;
                    topOfMountain1FieldTiles[4][7] = STUMP_NE;
                    topOfMountain1FieldTiles[5][6] = STUMP_SW;
                    topOfMountain1FieldTiles[5][7] = STUMP_SE;

                    topOfMountain1FieldTiles[7][7] = STUMP;
                    topOfMountain1FieldTiles[7][8] = STUMP_NE;
                    topOfMountain1FieldTiles[8][7] = STUMP_SW;
                    topOfMountain1FieldTiles[8][8] = STUMP_SE;

                    topOfMountain1FieldTiles[5][10] = STUMP;
                    topOfMountain1FieldTiles[5][11] = STUMP_NE;
                    topOfMountain1FieldTiles[6][10] = STUMP_SW;
                    topOfMountain1FieldTiles[6][11] = STUMP_SE;

                    topOfMountain1FieldTiles[3][15] = TROPICAL_FRUIT_FIELD;
                }
            }

            if (gBaseMapIndex != CAVE) {
                
                caveFieldTiles[3][9] = EDIBLE_HERB_FIELD;
                caveFieldTiles[2][3] = MEDICINAL_HERB_FIELD;
                caveFieldTiles[3][4] = MEDICINAL_HERB_FIELD;
    
            }

            if (gBaseMapIndex != POND) {
                
                pondFieldTiles[3][5] = MEDICINAL_HERB_FIELD;
                pondFieldTiles[3][10] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[8][9] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[8][6] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[3][4] = MOONDROP_PLANT_FIELD;
                pondFieldTiles[2][1] = MOONDROP_PLANT_FIELD;

                pondFieldTiles[4][12] = STUMP;
                pondFieldTiles[4][13] = STUMP_NE;
                pondFieldTiles[5][12] = STUMP_SW;
                pondFieldTiles[5][13] = STUMP_SE;
                
                if (blueMistFlowerPlot) {
                    pondFieldTiles[5][3] = blueMistFlowerPlot;
                }
                
            }
    
            if (gBaseMapIndex != RANCH && npcAffection[GRAY] >= 150) {
                memcpy((u32)&ranchFieldTiles, (u32)ranchMoondropPatchFieldTiles, FIELD_WIDTH * FIELD_HEIGHT);
            }

            break;
        
        case AUTUMN:

            if (gBaseMapIndex != MOUNTAIN_1) {
                mountain1FieldTiles[22][12] = WEED;
                mountain1FieldTiles[20][13] = WEED;
                mountain1FieldTiles[22][4] = WEED;
                mountain1FieldTiles[17][13] = EDIBLE_HERB_FIELD;
                mountain1FieldTiles[21][14] = MUSHROOM_FIELD;

                mountain1FieldTiles[2][16] = STUMP;
                mountain1FieldTiles[2][17] = STUMP_NE;
                mountain1FieldTiles[3][16] = STUMP_SW;
                mountain1FieldTiles[3][17] = STUMP_SE;
            }

            if (gBaseMapIndex != MOUNTAIN_2) {
                mountain2FieldTiles[23][5] = WEED;
                mountain2FieldTiles[23][12] = MUSHROOM_FIELD;

                mountain2FieldTiles[20][8] = STUMP;
                mountain2FieldTiles[20][9] = STUMP_NE;
                mountain2FieldTiles[21][8] = STUMP_SW;
                mountain2FieldTiles[21][9] = STUMP_SE;

                mountain2FieldTiles[9][6] = STUMP;
                mountain2FieldTiles[9][7] = STUMP_NE;
                mountain2FieldTiles[10][6] = STUMP_SW;
                mountain2FieldTiles[10][7] = STUMP_SE;

                mountain2FieldTiles[15][2] = POISONOUS_MUSHROOM_FIELD;
                mountain2FieldTiles[10][2] = WILD_GRAPES_FIELD;
            }

            if (gBaseMapIndex != TOP_OF_MOUNTAIN_1) {
                if (!(checkLifeEventBit(HOT_SPRINGS_COMPLETED)) && gYear == 1 && ((gSeason < WINTER) || (gSeason == WINTER && gDayOfMonth < 12))) {
                    topOfMountain1FieldTiles[3][7] = WEED;
                    topOfMountain1FieldTiles[3][3] = MUSHROOM_FIELD;

                    topOfMountain1FieldTiles[4][6] = STUMP;
                    topOfMountain1FieldTiles[4][7] = STUMP_NE;
                    topOfMountain1FieldTiles[5][6] = STUMP_SW;
                    topOfMountain1FieldTiles[5][7] = STUMP_SE;

                    topOfMountain1FieldTiles[7][7] = STUMP;
                    topOfMountain1FieldTiles[7][8] = STUMP_NE;
                    topOfMountain1FieldTiles[8][7] = STUMP_SW;
                    topOfMountain1FieldTiles[8][8] = STUMP_SE;

                    topOfMountain1FieldTiles[5][10] = STUMP;
                    topOfMountain1FieldTiles[5][11] = STUMP_NE;
                    topOfMountain1FieldTiles[6][10] = STUMP_SW;
                    topOfMountain1FieldTiles[6][11] = STUMP_SE;

                    topOfMountain1FieldTiles[6][15] = WILD_GRAPES_FIELD;
                }
            }
            
            if (gBaseMapIndex != MOON_MOUNTAIN && (9 < gDayOfMonth && gDayOfMonth < 13)) {
                moonMountainFieldTiles[17][14] = BERRY_OF_FULLMOON_FIELD;
            }

            if (gBaseMapIndex != CAVE) {
                
                caveFieldTiles[3][9] = EDIBLE_HERB_FIELD;
                caveFieldTiles[2][3] = MEDICINAL_HERB_FIELD;
                caveFieldTiles[3][4] = MEDICINAL_HERB_FIELD;
                caveFieldTiles[3][8] = POISONOUS_MUSHROOM_FIELD;
    
            }

            if (gBaseMapIndex != POND) {
                
                pondFieldTiles[3][5] = MEDICINAL_HERB_FIELD;
                pondFieldTiles[5][1] = MUSHROOM_FIELD;

                pondFieldTiles[4][12] = STUMP;
                pondFieldTiles[4][13] = STUMP_NE;
                pondFieldTiles[5][12] = STUMP_SW;
                pondFieldTiles[5][13] = STUMP_SE;

            }
    
            break;
        
        case WINTER:

            if (gBaseMapIndex != MOUNTAIN_1) {
                mountain1FieldTiles[2][16] = STUMP;
                mountain1FieldTiles[2][17] = STUMP_NE;
                mountain1FieldTiles[3][16] = STUMP_SW;
                mountain1FieldTiles[3][17] = STUMP_SE;
            }

            if (gBaseMapIndex != MOUNTAIN_2) {
                mountain2FieldTiles[20][8] = STUMP;
                mountain2FieldTiles[20][9] = STUMP_NE;
                mountain2FieldTiles[21][8] = STUMP_SW;
                mountain2FieldTiles[21][9] = STUMP_SE;

                mountain2FieldTiles[9][6] = STUMP;
                mountain2FieldTiles[9][7] = STUMP_NE;
                mountain2FieldTiles[10][6] = STUMP_SW;
                mountain2FieldTiles[10][7] = STUMP_SE;
            }

            if (gBaseMapIndex != TOP_OF_MOUNTAIN_1) {
                if (!(checkLifeEventBit(HOT_SPRINGS_COMPLETED)) && gYear == 1 && ((gSeason < WINTER) || (gSeason == WINTER && gDayOfMonth < 12))) {

                    topOfMountain1FieldTiles[4][6] = STUMP;
                    topOfMountain1FieldTiles[4][7] = STUMP_NE;
                    topOfMountain1FieldTiles[5][6] = STUMP_SW;
                    topOfMountain1FieldTiles[5][7] = STUMP_SE;

                    topOfMountain1FieldTiles[7][7] = STUMP;
                    topOfMountain1FieldTiles[7][8] = STUMP_NE;
                    topOfMountain1FieldTiles[8][7] = STUMP_SW;
                    topOfMountain1FieldTiles[8][8] = STUMP_SE;

                    topOfMountain1FieldTiles[5][10] = STUMP;
                    topOfMountain1FieldTiles[5][11] = STUMP_NE;
                    topOfMountain1FieldTiles[6][10] = STUMP_SW;
                    topOfMountain1FieldTiles[6][11] = STUMP_SE;
                }
            }

           if (gBaseMapIndex != POND) {
                
                pondFieldTiles[4][12] = STUMP;
                pondFieldTiles[4][13] = STUMP_NE;
                pondFieldTiles[5][12] = STUMP_SW;
                pondFieldTiles[5][13] = STUMP_SE;
                
            }
            
            break;
 
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectMapAdditionIndex);

u8 getGroundObjectMapAdditionIndex(u8 index) {

    u8 result;

    if (index >= MAX_FIELD_OBJECTS) {
        result = 0;
    } else {
        result = groundObjectsInfo[index].mapAdditionIndex; 
    }
    
    return result;
    
} 

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectSpriteIndex);

// unused
u8 getGroundObjectSpriteIndex(u8 index) {

    u8 result;

    if (index >= MAX_FIELD_OBJECTS) {
        result = 0;
    } else {
        result = groundObjectsInfo[index].spriteIndex; 
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getHeldItemIndexFromGroundObject);

u8 getHeldItemIndexFromGroundObject(u8 index) {

    u8 result;

    if (index >= MAX_FIELD_OBJECTS) {
        result = 0;
    } else {
        result = groundObjectsInfo[index].heldItemIndex; 
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectToolInteractionFlags);

u8 getGroundObjectToolInteractionFlags(u8 groundObjectIndex) {

    u8 result;

    if (groundObjectIndex >= MAX_FIELD_OBJECTS) {
        result = 0;
    } else {
        result = groundObjectsInfo[groundObjectIndex].toolInteractionFlags; 
    }
    
    return result;
    
}


//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectPlayerInteractionsFlags);

u8 getGroundObjectPlayerInteractionsFlags(u8 index) {

    u8 result;

    if (index >= MAX_FIELD_OBJECTS) {
        result = 0;
    } else {
        result = groundObjectsInfo[index].playerInteractionFlags; 
    }
    
    return result;
    
}

// alternate
/*
u8 getGroundObjectPlayerInteractionsFlags(u8 index) {

    if (index < MAX_FIELD_OBJECTS) {
		return groundObjectsInfo[index][0];
    }
    
    return 0;
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectIndexFromTilePosition);

u8 getGroundObjectIndexFromTilePosition(u8 mapIndex, u8 widthIndex, u8 heightIndex) {
    
    u8 groundObjectIndex;
    
    switch (mapIndex) {

        case RANCH_SUMMER:
        case RANCH_AUTUMN:
        case RANCH_WINTER:
        case ANN_ROOM:
        case RANCH_BARN:
        case RANCH_STORE:
        case RANCH_HOUSE:
        case EMPTY_MAP_1:
        case BEACH_SPRING:
        case BEACH_SUMMER:
        case BEACH_AUTUMN:
        case BEACH_WINTER:
        case RACE_TRACK_SPRING:
        case RACE_TRACK_SUMMER:
        case RACE_TRACK_AUTUMN:
        case RACE_TRACK_WINTER:
        case MOUNTAIN_1_SUMMER:
        case MOUNTAIN_1_AUTUMN:
        case MOUNTAIN_1_WINTER:
        case MOUNTAIN_2_SUMMER:
        case MOUNTAIN_2_AUTUMN:
        case MOUNTAIN_2_WINTER:
        case TOP_OF_MOUNTAIN_1_SUMMER:
        case TOP_OF_MOUNTAIN_1_AUTUMN:
        case TOP_OF_MOUNTAIN_1_WINTER:
        case MOON_MOUNTAIN_SUMMER:
        case MOON_MOUNTAIN_AUTUMN:
        case MOON_MOUNTAIN_WINTER:
        case CARPENTER_HUT:
        case DUMPLING_HOUSE:
        case POND_SUMMER:
        case POND_AUTUMN:
        case POND_WINTER:
        case ELLI_ROOM:
        case BAKERY:
        case VILLAGE_1_SPRING:
        case VILLAGE_1_SUMMER:
        case VILLAGE_1_AUTUMN:
        case VILLAGE_1_WINTER:
        case VILLAGE_2_SPRING:
        case VILLAGE_2_SUMMER:
        case VILLAGE_2_AUTUMN:
        case VILLAGE_2_WINTER:
        case POPURI_ROOM:
        case FLOWER_SHOP:
        case CHURCH:
        case SOUVENIR_SHOP:
        case SQUARE_SPRING:
        case SQUARE_SUMMER:
        case SQUARE_AUTUMN:
        case SQUARE_WINTER:
        case RICK_STORE:
        case MIDWIFE_HOUSE:
        case TAVERN:
        case LIBRARY:
        case MARIA_ROOM:
        case MAYOR_HOUSE:
        case POTION_SHOP_BEDROOM:
        case POTION_SHOP:
        case EMPTY_MAP_2:
        case HARVEST_SPRITE_CAVE:
        case KAREN_ROOM:
        case VINEYARD_SPRING:
        case VINEYARD_SUMMER:
        case VINEYARD_AUTUMN:
        case VINEYARD_WINTER:
        case VINEYARD_HOUSE:
        case VINEYARD_CELLAR:
        case VINEYARD_CELLAR_BASEMENT:
        case ROAD_SPRING:
        case ROAD_SUMMER:
        case ROAD_AUTUMN:
        case ROAD_WINTER:
        case FARM_SUMMER:
        case FARM_AUTUMN:
        case FARM_WINTER:
            break;
            
        case FARM:
            groundObjectIndex = farmFieldTiles[heightIndex][widthIndex];
            break;
        case GREENHOUSE:
            groundObjectIndex = greenhouseFieldTiles[heightIndex][widthIndex];
            break;
        case MOUNTAIN_1:
            groundObjectIndex = mountain1FieldTiles[heightIndex][widthIndex];
            break;
        case MOUNTAIN_2:
            groundObjectIndex = mountain2FieldTiles[heightIndex][widthIndex];
            break;
        case TOP_OF_MOUNTAIN_1:
            groundObjectIndex = topOfMountain1FieldTiles[heightIndex][widthIndex];
            break;
        case MOON_MOUNTAIN:
            groundObjectIndex = moonMountainFieldTiles[heightIndex][widthIndex];
            break;
        case POND:
            groundObjectIndex = pondFieldTiles[heightIndex][widthIndex];
            break;
        case CAVE:
            groundObjectIndex = caveFieldTiles[heightIndex][widthIndex];
            break;
        case MINE:
        case MINE_2:
            groundObjectIndex = mineFieldTiles[heightIndex][widthIndex];
            break;
        case RANCH:
            groundObjectIndex = ranchFieldTiles[heightIndex][widthIndex];
            break;

        }
    
    return groundObjectIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", setFieldTile);

bool setFieldTile(u8 mapIndex, u8 groundObjectIndex, u8 widthIndex, u8 heightIndex) {

    bool set = FALSE;

    switch (mapIndex) {

        case FARM:
            farmFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            set = TRUE;
            break;

        case GREENHOUSE:
            greenhouseFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            set = TRUE;
            break;

        case MOUNTAIN_1:
            if (groundObjectIndex != BASE_TILE) {
                mountain1FieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                mountain1FieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;

        case MOUNTAIN_2:
            if (groundObjectIndex != BASE_TILE) {
                mountain2FieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                mountain2FieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;

        case TOP_OF_MOUNTAIN_1:
            if (groundObjectIndex != BASE_TILE) {
                topOfMountain1FieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                topOfMountain1FieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;

        case MOON_MOUNTAIN:
            if (groundObjectIndex != BASE_TILE) {
                moonMountainFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                moonMountainFieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;

        case POND:
            if (groundObjectIndex != BASE_TILE) {
                pondFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                pondFieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;
        
        case CAVE:
            if (groundObjectIndex != BASE_TILE) {
                caveFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                caveFieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;

        case MINE:
        case MINE_2:
            mineFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            set = TRUE;
            break;

        case RANCH:
            if (groundObjectIndex != BASE_TILE) {
                ranchFieldTiles[heightIndex][widthIndex] = groundObjectIndex;
            } else {
                ranchFieldTiles[heightIndex][widthIndex] = 0;
            }
            set = TRUE;
            break;
        
        
    }

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", addGroundObjectToMap);

inline void addGroundObjectToMap(u8 mapIndex, u8 groundObjectIndex, u8 x, u8 z) {
    
    u8 spriteIndex;
    
    if (setFieldTile(mapIndex, groundObjectIndex, x, z)) {
        
        spriteIndex = groundObjectsInfo[groundObjectIndex].spriteIndex;
        
        if (groundObjectsInfo[groundObjectIndex].mapAdditionIndex != 0xFF) {
            setMapAdditionIndexFromCoordinates(MAIN_MAP_INDEX, groundObjectsInfo[groundObjectIndex].mapAdditionIndex, groundObjectsGridX + x, groundObjectsGridZ + z);
        }
        
        switch (spriteIndex) {

            default:
                setMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, spriteIndex, x, z);
                break;

            case 0xFF:
                setMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, 0xFFFF, x, z);
                break;

            case 0:
                setMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, 0, x, z);
                break;

        }

        setGroundObjects(MAIN_MAP_INDEX);
        setGridToTileTextureMappings(MAIN_MAP_INDEX);

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", addGroundObjectToMapFromPlayerPosition);

void addGroundObjectToMapFromPlayerPosition(u8 groundObjectIndex, f32 range, u8 directionalOffset) {

    Vec3f tileCoordinates;

    u8 tileX;
    u8 tileZ;
    u8 spriteIndex;
    u8 x;
    u8 z;

    tileCoordinates = getOffsetTileCoordinates(range, directionalOffset);

    if (tileCoordinates.y != MAP_POSITION_INVALID_Y) {

        tileX = tileCoordinates.x;
        x = tileX - groundObjectsGridX;
        
        tileZ = tileCoordinates.z;
        z = tileZ - groundObjectsGridZ;

        addGroundObjectToMap(gBaseMapIndex, groundObjectIndex, x, z);
        
    }

}

static inline u8 subtractX(u8 x) {

    u8 result;
    
    result = x - groundObjectsGridX; 
    
    return result;
    
}

static inline u8 subtractZ(u8 z) {

    u8 result;
    
    result = z - groundObjectsGridZ; 
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectIndexFromPlayerPosition);

u8 getGroundObjectIndexFromPlayerPosition(f32 range, u8 directionalOffset) {
    
    Vec3f tileCoordinates;
    Vec3f groundObjectPosition;

    u8 groundObjectIndex = OUTSIDE_OF_FIELD;

    if (gBaseMapIndex == FARM || gBaseMapIndex == GREENHOUSE || gBaseMapIndex == MOUNTAIN_1 | gBaseMapIndex == MOUNTAIN_2 || gBaseMapIndex == TOP_OF_MOUNTAIN_1 || gBaseMapIndex == MOON_MOUNTAIN || gBaseMapIndex == POND || gBaseMapIndex == CAVE || (CAVE < gBaseMapIndex && gBaseMapIndex < MINE_2 + 1) || gBaseMapIndex == RANCH) {

        tileCoordinates = getOffsetTileCoordinates(range, directionalOffset);
        groundObjectPosition = getGroundObjectWorldPosition(MAIN_MAP_INDEX, tileCoordinates.x, tileCoordinates.z);

        if (groundObjectPosition.y != MAP_POSITION_INVALID_Y) {
            groundObjectIndex = getGroundObjectIndexFromTilePosition(gBaseMapIndex, (u8)tileCoordinates.x - groundObjectsGridX, (u8)tileCoordinates.z - groundObjectsGridZ);
        }
        
    }

    return groundObjectIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGroundObjectIndexFromCoordinates);

u8 getGroundObjectIndexFromCoordinates(f32 x, f32 z) {

    Vec3f tileCoordinates;
    Vec3f groundObjectPosition;
    
    u8 mapIndex;
    u8 groundObjectIndex = OUTSIDE_OF_FIELD;
    
    if (gBaseMapIndex == FARM || gBaseMapIndex == GREENHOUSE || gBaseMapIndex == MOUNTAIN_1 | gBaseMapIndex == MOUNTAIN_2 || gBaseMapIndex == TOP_OF_MOUNTAIN_1 || gBaseMapIndex == MOON_MOUNTAIN || gBaseMapIndex == POND || gBaseMapIndex == CAVE || (CAVE < gBaseMapIndex && gBaseMapIndex < MINE_2 + 1) || gBaseMapIndex == RANCH) {

        tileCoordinates = convertWorldToTileCoordinates(MAIN_MAP_INDEX, x, z);
        groundObjectPosition = getGroundObjectWorldPosition(MAIN_MAP_INDEX, tileCoordinates.x, tileCoordinates.z);

        if (groundObjectPosition.y != MAP_POSITION_INVALID_Y) {
            mapIndex = gBaseMapIndex;
            groundObjectIndex = getGroundObjectIndexFromTilePosition(mapIndex, (u8)tileCoordinates.x - groundObjectsGridX, (u8)tileCoordinates.z - groundObjectsGridZ);
        }
        
    }

    return groundObjectIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", updateGroundObjectsOvernight);

void updateGroundObjectsOvernight(void) {

    u8 i, j;
    u8 flags;
    u8 currentGroundObject;

    // farm
    for (i = 0; i < FIELD_HEIGHT; i++) {

        for (j = 0; j < FIELD_WIDTH; j++) {

            currentGroundObject = farmFieldTiles[i][j];

            if (currentGroundObject) {
                
                if (currentGroundObject < MAX_FIELD_OBJECTS) {
                    flags = groundObjectsInfo[currentGroundObject].playerInteractionFlags;
                } else {
                    flags = 0;
                }
        
                if (flags & GROUND_OBJECT_GROWS_OVERNIGHT) {
                    currentGroundObject++;
                }
                
                if (flags & GROUND_OBJECT_DRIES_OVERNIGHT) {
                    currentGroundObject--;
                }
                
                if (flags & GROUND_OBJECT_REGROWS_OVERNIGHT) {
                    currentGroundObject -= 7;
                }
    
                if (gDayOfMonth == 1) {
    
                    switch (gSeason) {
    
                        case SPRING:

                            switch (currentGroundObject) {
    
                                case GRASS_PLANTED_STAGE_1 ... GRASS_RIPE:
                                    currentGroundObject = GRASS_CUT;
                                    break;
                                
                                case TILLED ... TILLED_WATERED:
                                    
                                    if (getRandomNumberInRange(0, 5) >= 3) {
                                        currentGroundObject = BASE_TILE;
                                    }
                                    
                                    break;

                                case INVALID_GROUND_OBJECT ... INVALID_GROUND_OBJECT_WATERED:
                                    currentGroundObject = TILLED;
                                    break;
                                    
                            }
    
                            break;
                        
                        case SUMMER:
                        
                            switch (currentGroundObject) {
    
                                case TURNIP_PLANTED_STAGE_1 ... TURNIP_PLANTED_STAGE_2_WATERED:
                                case CABBAGE_PLANTED_STAGE_1 ... CABBAGE_PLANTED_STAGE_3_WATERED:
                                case POTATO_PLANTED_STAGE_1 ... POTATO_PLANTED_STAGE_3_WATERED:
                                case INVALID_GROUND_OBJECT ... INVALID_GROUND_OBJECT_WATERED:
                                    currentGroundObject = TILLED;
                                    break;
                                
                                case TURNIP_SPROUT_STAGE_1 ... TURNIP_RIPE_WATERED:
                                    currentGroundObject = TURNIP_DEAD;
                                    break;
                                case POTATO_SPROUT_STAGE_1 ... POTATO_RIPE_WATERED:
                                    currentGroundObject = POTATO_DEAD;
                                    break;
                                case CABBAGE_SPROUT_STAGE_1 ... CABBAGE_RIPE_WATERED:
                                    currentGroundObject = CABBAGE_DEAD;
                                    break;
                                
                            }

                            break;
                        
                        case AUTUMN:
    
                            switch (currentGroundObject) {

                                case TURNIP_PLANTED_STAGE_1 ... TURNIP_PLANTED_STAGE_2_WATERED:
                                case CABBAGE_PLANTED_STAGE_1 ... CABBAGE_PLANTED_STAGE_3_WATERED:
                                case POTATO_PLANTED_STAGE_1 ... POTATO_PLANTED_STAGE_3_WATERED:
                                case TOMATO_PLANTED_STAGE_1 ...TOMATO_PLANTED_STAGE_2_WATERED:
                                case CORN_PLANTED_STAGE_1 ... CORN_PLANTED_STAGE_3_WATERED:
                                case MOONDROP_PLANTED_STAGE_1 ... MOONDROP_PLANTED_STAGE_2_WATERED:
                                case PINK_CAT_MINT_PLANTED_STAGE_1 ... PINK_CAT_MINT_PLANTED_STAGE_3_WATERED:
                                case INVALID_GROUND_OBJECT ... INVALID_GROUND_OBJECT_WATERED:
                                    currentGroundObject = TILLED;
                                    break;
                                
                                case TOMATO_SPROUT_STAGE_1 ... TOMATO_RIPE_WATERED:
                                    currentGroundObject = TOMATO_DEAD;
                                    break;
                                
                                case CORN_SPROUT_STAGE_1 ... CORN_RIPE_WATERED:
                                    currentGroundObject = CORN_DEAD;
                                    break;

                                case MOONDROP_SPROUT_STAGE_1 ... MOONDROP_RIPE_WATERED:
                                    currentGroundObject = MOONDROP_DEAD;
                                    break;
                                
                                case PINK_CAT_MINT_SPROUT_STAGE_1 ... PINK_CAT_MINT_RIPE_WATERED:
                                    currentGroundObject = PINK_CAT_MINT_DEAD;
                                    break;
                                    
                                
                            }
                            
                            break;
                        
                        case WINTER:

                            switch (currentGroundObject) {

                                case TILLED:
                                case WEED:
                                case TURNIP_PLANTED_STAGE_1 ... TURNIP_PLANTED_STAGE_2_WATERED:
                                case TURNIP_DEAD ... POTATO_PLANTED_STAGE_3_WATERED:
                                case POTATO_DEAD ... EGGPLANT_RIPE_WATERED:
                                case CABBAGE_PLANTED_STAGE_1 ... CABBAGE_PLANTED_STAGE_3_WATERED:
                                case CABBAGE_DEAD:
                                case TOMATO_PLANTED_STAGE_1 ... TOMATO_PLANTED_STAGE_2_WATERED:
                                case TOMATO_DEAD ... CORN_PLANTED_STAGE_3_WATERED:
                                case CORN_DEAD:
                                case MOONDROP_PLANTED_STAGE_1 ... MOONDROP_PLANTED_STAGE_2_WATERED:
#ifdef _JP
                                case PINK_CAT_MINT_PLANTED_STAGE_1 ... PINK_CAT_MINT_PLANTED_STAGE_3_WATERED:
#else
                                case MOONDROP_DEAD ... PINK_CAT_MINT_PLANTED_STAGE_3_WATERED:
#endif
                                case PINK_CAT_MINT_DEAD:
                                case INVALID_GROUND_OBJECT ... INVALID_GROUND_OBJECT_WATERED:
                                    currentGroundObject = BASE_TILE;
                                    break;
                                
                            }
                            
                            break;
    
                        
                    }
                    
                }

                farmFieldTiles[i][j] = currentGroundObject;

            }

        }

    }

    // greenhouse
    for (i = 0; i < FIELD_HEIGHT; i++) {

        for (j = 0; j < FIELD_WIDTH; j++) {

            currentGroundObject = greenhouseFieldTiles[i][j];
            
            if (greenhouseFieldTiles[i][j]) {
                
                if (greenhouseFieldTiles[i][j] < MAX_FIELD_OBJECTS) {
                    flags = groundObjectsInfo[greenhouseFieldTiles[i][j]].playerInteractionFlags;
                } else {
                    flags = 0;
                }

                if (flags & GROUND_OBJECT_GROWS_OVERNIGHT) {
                    currentGroundObject++;
                }
                if (flags & GROUND_OBJECT_DRIES_OVERNIGHT) {
                    currentGroundObject--;
                } 
                if (flags & GROUND_OBJECT_REGROWS_OVERNIGHT) {
                    currentGroundObject -= 7;
                }

                 greenhouseFieldTiles[i][j] = currentGroundObject;
                
            }
            
        }
        
    }

    // blue mist flower plot at pond 
    if (blueMistFlowerPlot) {
        
        if (gSeason < AUTUMN) {
            
            if (blueMistFlowerPlot < MAX_FIELD_OBJECTS) {
                flags = groundObjectsInfo[blueMistFlowerPlot].playerInteractionFlags;
            } else {
                flags = 0;
            }

            if (flags & GROUND_OBJECT_GROWS_OVERNIGHT) {
                blueMistFlowerPlot++;
            } else if (flags & GROUND_OBJECT_DRIES_OVERNIGHT) {
                blueMistFlowerPlot--;
            } else if (blueMistFlowerPlot < BLUE_MIST_FLOWER_RIPE) {
                blueMistFlowerPlot = 0;
                clearLifeEventBit(BOUGHT_BLUE_MIST_SEEDS);
                clearLifeEventBit(BLUE_MIST_CYCLE_ACTIVE);
            }
            
        } else {
            blueMistFlowerPlot = 0;
            clearLifeEventBit(BOUGHT_BLUE_MIST_SEEDS);
            clearLifeEventBit(BLUE_MIST_CYCLE_ACTIVE);
            clearLifeEventBit(BLUE_MIST_COMPLETE);
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", updateCropsIfRain);

void updateCropsIfRain(void) {

    u8 i, j;
    u8 flags, groundObjectIndex;
    
    if (gWeather == RAIN) {

        for (i = 0; i < FIELD_HEIGHT; i++) {
            
            for (j = 0; j < FIELD_WIDTH; j++) {

                groundObjectIndex = farmFieldTiles[i][j];

                if (groundObjectIndex) {
                    
                    if (groundObjectIndex < MAX_FIELD_OBJECTS) {
                        flags = groundObjectsInfo[groundObjectIndex].toolInteractionFlags;
                    } else {
                        flags = 0;
                    }

                    if (flags & GROUND_OBJECT_WATERABLE) {
                        setFieldTile(FARM, groundObjectIndex + 1, j, i);
                    }
                        
                }
        
            }
        }
        
        if (blueMistFlowerPlot) {

            if (blueMistFlowerPlot < MAX_FIELD_OBJECTS) {
                flags = groundObjectsInfo[blueMistFlowerPlot].toolInteractionFlags;
            } else {
                flags = 0;
            }

            if (flags & GROUND_OBJECT_WATERABLE) {
                blueMistFlowerPlot++;
            }
            
        }
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", checkAnimalCanEatGrass);

bool checkAnimalCanEatGrass(void) {

    u8 i, j;
    
    bool found = FALSE;
    
    u8 grassX = 0xFF;
    u8 grassZ = 0xFF;

    for (i = 0; i < FIELD_HEIGHT; i++) {
        
        for (j = 0; j < FIELD_WIDTH; j++) {

            if (farmFieldTiles[i][j] == GRASS_RIPE) {

                if (found) continue;
    
                grassX = j;
                grassZ = i;
                
                if (!getRandomNumberInRange(0, 9)) {
                    found = TRUE;
                }

            }
    
        }

    }

    if (grassX == 0xFF && grassZ == 0xFF) {
        return FALSE;
    } else {
        setFieldTile(FARM, GRASS_CUT, grassX, grassZ);
        return TRUE;
    }

}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", randomlyAddWeedsToFarmField);

void randomlyAddWeedsToFarmField(void) {

    u8 i, j;

    if (gSeason != WINTER) {
        for (i = 0; i < FIELD_HEIGHT; i++) {
            for (j = 0; j < FIELD_WIDTH; j++) {
                if (farmFieldTiles[i][j] != 0 && farmFieldTiles[i][j] < SMALL_ROCK && !getRandomNumberInRange(0, 128)) {
                    setFieldTile(FARM, WEED, j, i);
                }
            }
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", randomlyBreakLogPieces);

void randomlyBreakLogPieces(u8 randomRange) {

    u8 i, j;

    for (i = 0; i < FIELD_HEIGHT; i++) {
        for (j = 0; j < FIELD_WIDTH; j++) {
            if (farmFieldTiles[i][j] == LOG && !getRandomNumberInRange(0, randomRange)) {
                setFieldTile(FARM, BROKEN_LOG, j, i);
            }
        }
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", randomlyCutGrass);

// randomly cut grass
void randomlyCutGrass(u8 randomRange) {

    u8 i;
    u8 j;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            switch (farmFieldTiles[i][j]) {
                case GRASS_SPROUT_STAGE_1 ... GRASS_RIPE:
                    if (!getRandomNumberInRange(0, randomRange)) {
                        setFieldTile(FARM, GRASS_CUT, j, i);    
                    }
                    break;
                default:
                    break;
                
            }
            
            
        }
    }
    
}

// alternate
/*
void randomlyCutGrass(u8 arg0) {

    u8 i;
    u8 j;
    
    int temp;
    int temp2;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            temp = GRASS_CUT;
            temp2 = GRASS_SPROUT_STAGE_1;
            
            if (farmFieldTiles[i][j] < temp && farmFieldTiles[i][j] >= temp2 && !getRandomNumberInRange(0, arg0)) {
                setFieldTile(FARM, temp, j, i);    
            }
            
        }
    }
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", randomlyDestroyCrops);

void randomlyDestroyCrops(u8 randomRange) {

    u8 i;
    u8 j;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            switch (farmFieldTiles[i][j]) {
                case TURNIP_PLANTED_STAGE_1 ... CORN_DEAD:
                case MOONDROP_PLANTED_STAGE_1 ... BLUE_MIST_FLOWER_RIPE_WATERED:
                    if (!getRandomNumberInRange(0, randomRange)) {
                        setFieldTile(FARM, TILLED, j, i);    
                    }
                    break;
                default:
                    break;
                
            }
            
        }
    }
    
}

// alternate
/*
void randomlyDestroyCrops(u8 arg0) {

    u8 i;
    u8 j;
    
    int temp;
    int temp2;
    int temp3;
    int temp4;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            temp = GRASS_PLANTED_STAGE_1;
            temp2 = MOONDROP_PLANTED;
            temp3 = 8;
            temp4 = BOULDER;
            
            if (farmFieldTiles[i][j] >= temp3) {
                if (farmFieldTiles[i][j] >= temp) {
                     if (farmFieldTiles[i][j] < temp4 && farmFieldTiles[i][j] >= temp2) {
                        goto label;
                     }
                } else {
label:
                    if (!getRandomNumberInRange(0, arg0)) {
                        setFieldTile(FARM, 2, j, i);    
                    }
                }
            }
            
        }
    }
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", randomlyResetGreenhouseTiles);

// update greenhouse field after earthquake
void randomlyResetGreenhouseTiles(u8 randomRange) {
     
    u8 i;
    u8 j;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            switch (greenhouseFieldTiles[i][j]) {
                case TURNIP_PLANTED_STAGE_1 ... CORN_DEAD:
                case MOONDROP_PLANTED_STAGE_1 ... BLUE_MIST_FLOWER_RIPE_WATERED:
                    if (!getRandomNumberInRange(0, randomRange)) {
                        setFieldTile(GREENHOUSE, TILLED, j, i);    
                    }
                    break;
                default:
                    break;
                
            }
            
        }

    }
    
}

// alternate
/*
void randomlyResetGreenhouseTiles(u8 arg0) {
    
    u8 i;
    u8 j;
    
    int temp;
    int temp2;
    int temp3;
    int temp4;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            temp = GRASS_PLANTED_STAGE_1;
            temp2 = MOONDROP_PLANTED_STAGE_1;
            temp3 = 8;
            temp4 = BOULDER;
            
            // FIXME: probably ranged switch
            if (greenhouseFieldTiles[i][j] >= temp3) {
                if (greenhouseFieldTiles[i][j] >= temp) {
                     if (greenhouseFieldTiles[i][j] < temp4 && greenhouseFieldTiles[i][j] >= temp2) {
                        goto label;
                     }
                } else {
label:
                    if (!getRandomNumberInRange(0, arg0)) {
                        setFieldTile(GREENHOUSE, 2, j, i);    
                    }
                }
            }
            
        }
    }
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getFarmGrassTilesSum);

u16 getFarmGrassTilesSum(void) {
    
    u8 i;
    u8 j;
    u16 count = 0; 
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {

            switch (farmFieldTiles[i][j]) {
                case GRASS_PLANTED_STAGE_1 ... GRASS_CUT:
                    count++;
                    break;
                default:
                    break;
                
            }
            
        }

    }

    return count;
    
}

// alternate
/*
u16 getFarmGrassTilesSum(void) {
    
    u8 i;
    u8 j;
    u16 count = 0; 
    
    int temp;
    int temp2;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            temp = MOONDROP_PLANTED_STAGE_1;
            temp2 = GRASS_PLANTED_STAGE_1;
            
            if (farmFieldTiles[i][j] < temp && farmFieldTiles[i][j] >= temp2) {
                count++;
            }
            
        }
    }

    return count;
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getFarmMoondropFlowerCount);

u16 getFarmMoondropFlowerCount(void) {
    
    u8 i;
    u8 j;
    u16 count = 0; 
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            switch (farmFieldTiles[i][j]) {
                case MOONDROP_RIPE ... MOONDROP_RIPE_WATERED:
                    count++;
                    break;
                default:
                    break;
                
            }
            
            
        }
    }

    return count;

}

// alternate
/*
u16 getFarmMoondropFlowerCount(void) {
    
    u8 i;
    u8 j;
    u16 count = 0; 

    int temp;
    int temp2;

    for (i = 0; i < FIELD_HEIGHT; i++) {
        
    for (j = 0; j < FIELD_WIDTH; j++) {
        
    temp = 0x9E;
    temp2 = 0x9C;

    if (farmFieldTiles[i][j] < temp && farmFieldTiles[i][j] >= temp2) {
        count++;
    }

            }
        }
        
    return count;
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGreenhouseMoondropFlowerCount);

u16 getGreenhouseMoondropFlowerCount(void) {

    u8 i;
    u8 j;
    u16 count = 0; 
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            switch (greenhouseFieldTiles[i][j]) {
                case MOONDROP_RIPE ... MOONDROP_RIPE_WATERED:
                    count++;
                    break;
                default:
                    break;
                
            }
            
            
        }
    }

    return count;
    
}

// alternate
/*
u16 getGreenhouseMoondropFlowerCount(void) {

    u8 i;
    u8 j;
    u16 count = 0; 
    
    int temp;
    int temp2;
    
    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {
            
            temp = 0x9E;
            temp2 = 0x9C;
            
             if (greenhouseFieldTiles[i][j] < temp && greenhouseFieldTiles[i][j] >= temp2) {
                count++;
            }
            
        }
    }

    return count;
    
}
*/

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getFarmPinkCatMintFlowersCount);

u16 getFarmPinkCatMintFlowersCount(void) {

    u8 i, j;
    u16 count = 0;

    for (i = 0; i < FIELD_HEIGHT; i++) {
        for (j = 0; j < FIELD_WIDTH; j++) {
            switch (farmFieldTiles[i][j]) {
                case PINK_CAT_MINT_RIPE ... PINK_CAT_MINT_RIPE_WATERED:
                    count++;
                    break;
                default:
                    break;
            }
        }
    }
    
    return count;
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", getGreenhousePinkCatMintFlowersCount);

u16 getGreenhousePinkCatMintFlowersCount(void) {

    u8 i, j;
    u16 count = 0;

    for (i = 0; i < FIELD_HEIGHT; i++) {
        for (j = 0; j < FIELD_WIDTH; j++) {
            switch (greenhouseFieldTiles[i][j]) {
                case PINK_CAT_MINT_RIPE ... PINK_CAT_MINT_RIPE_WATERED:
                    count++;
                    break;
                default:
                    break;
            }
        }
    }
    
    return count;
}

//INCLUDE_ASM("asm/nonmatchings/game/groundObjects", removePinkCatMintFlowerFromFarm);

void removePinkCatMintFlowerFromFarm(void) {

    u8 i;
    u8 j;
    bool found = FALSE;

    u8 spriteIndex;

    for (i = 0; i < FIELD_HEIGHT; i++) {
    
        for (j = 0; j < FIELD_WIDTH; j++) {

            switch (farmFieldTiles[i][j]) {

                case PINK_CAT_MINT_RIPE ... PINK_CAT_MINT_RIPE_WATERED:
                    if (!found) {
                        addGroundObjectToMap(FARM, TILLED, j, i);
                        found = TRUE;
                    }
                    break;

                default:
                    break;
                
            }
            
        }
        
    }

}