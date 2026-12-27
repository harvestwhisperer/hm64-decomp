#ifndef _MAP_H_
#define _MAP_H_

#include "common.h"

#define MAX_MAPS 1
#define MAX_GROUND_OBJECTS 64
#define MAX_CORE_MAP_OBJECTS 256
#define MAX_MAP_ADDITIONS 32
#define MAX_MAP_OBJECTS 16
#define MAX_MAP_TILES 1024
#define MAX_TILE_TEXTURES 80
#define MAX_WEATHER_SPRITES 16
#define MAX_CORE_MAP_OBJECT_TYPES 16
#define MAX_MAP_ADDITION_STEPS 16

/* in tiles */
#define MAX_MAP_WIDTH 42
#define MAX_MAP_HEIGHT 38
#define GROUND_OBJECT_GRID_WIDTH 20
#define GROUND_OBJECT_GRID_HEIGHT 24

/* sentinels */
#define GRID_POSITION_NONE 0xFFFF
#define TILE_INDEX_NONE 0xFFFF
#define MAP_ADDITION_SEQUENCE_END 0xFFFF
#define MAP_POSITION_INVALID_Y 65535.0f // y of tile/ground object coordinates that are off the grid

/* map state flags */
#define MAP_ACTIVE 1
#define MAP_GROUND_OBJECTS_LOADED 2
#define MAP_CAMERA_BOUNDS_UPDATE 4
#define MAP_RGBA_FINISHED 8

#define MAP_ADDITION_ACTIVE 1
#define MAP_ADDITION_OVERRIDE_POSITION 2
#define MAP_ADDITION_LOOPING 4

#define MAP_OBJECT_ACTIVE 1
#define MAP_OBJECT_ANIMATION_INITIALIZED 2
#define MAP_OBJECT_SCREEN_WRAP 4
#define MAP_OBJECT_BOBBING 8

// yRotationOffset value
#define MAP_OBJECT_NO_ROTATION 0xFF

/* core map object flags */
#define CORE_MAP_OBJECT_ALPHA_BLEND 0x2
#define CORE_MAP_OBJECT_SCALE_MASK 0xC   // bits 2-3
#define CORE_MAP_OBJECT_ROTATION_MODE_MASK 0x70 // bits 4-6
#define CORE_MAP_OBJECT_APPLY_ROTATION 0x80

// values for bits 2-3
#define CORE_MAP_OBJECT_SCALE_1X 0
#define CORE_MAP_OBJECT_SCALE_2X 0x4
#define CORE_MAP_OBJECT_SCALE_4X 0x8
#define CORE_MAP_OBJECT_SCALE_8X 0xC

// values for bits 4-6 (degrees added to the map's y rotation)
#define CORE_MAP_OBJECT_ROTATION_0 0
#define CORE_MAP_OBJECT_ROTATION_315 0x10
#define CORE_MAP_OBJECT_ROTATION_270 0x20
#define CORE_MAP_OBJECT_ROTATION_225 0x30
#define CORE_MAP_OBJECT_ROTATION_180 0x40
#define CORE_MAP_OBJECT_ROTATION_135 0x50
#define CORE_MAP_OBJECT_ROTATION_90 0x60
#define CORE_MAP_OBJECT_ROTATION_45 0x70

/* Tile textureIndex */
#define TILE_HAS_TEXTURE 0x80
#define TILE_TEXTURE_INDEX_MASK 0x7F

/* tile rendering info flags */
// bits 0-3 = flag arguments for the triangle commands
#define TILE_RENDERING_LAST 0x10
#define TILE_RENDERING_UNUSED_DATA 0x20
#define TILE_RENDERING_TWO_TRIANGLES 0x40
#define TILE_RENDERING_TEXTURED 0x80

/* weather sprite flags */
#define MAP_WEATHER_SPRITE_ACTIVE 1
#define MAP_WEATHER_SPRITE_ANIMATION_STARTED 2

#define GROUND_OBJECT_GRID_SIZE   (GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT)

// 0x8013DC64
typedef struct {
    u16 *gridToTileIndex; // 0x64
    u16 unused; // 0x68
    u16 tileCount; // 0x6A
    u8 tileSizeX; // 0x6C
    u8 tileSizeZ; // 0x6D
    u8 mapWidth; // 0x6E, in tiles
    u8 mapHeight; // 0x6F, in tiles
} MapGrid;

// 0x8013DC70
typedef struct {
    s8 *coordinates;
    u16 renderingCommandsOffset;
    u16 renderingCommandCount;
    u8 yOffset;
    u8 fallbackHeight;
    u8 textureIndex; // bits 0-7 encode tile texture index, bit 8 = set max/invalid value
    u8 verticesPerTile; // processing count for gSPVertex
} Tile;

typedef struct {
    u16 triangle1Bitfield;
    u16 triangle2Bitfield;
    u8 vtxIndexOrR[4]; // usually vtx number for modifying texture coordinates, sometimes r value for tiles that use a solid color
    u8 textureSOrG[4]; // usually tc[0] value, sometimes g
    u8 textureTOrB[4]; // usually tc[1] value, sometimes b
    u8 flags;
    u8 unused1;
    u8 unused2;
} TileRenderingInfo;

typedef struct {
    void *timg;
    void *pal;
    s32 width;
    s32 height;
    u32 fmt;
} TileBitmap;

typedef struct {
    Vec3f coordinates;
    u8 flags;
} CoreMapObject;

// 0x801418D8
typedef struct {
    u16 firstObjectIndex; // into coreMapObjects
    u8 spriteIndex;
    u8 repeatObjectCount;
} CoreMapObjectsMetadata;

// 0x80141A18
typedef struct {
    Vec3f coordinates; // 0xA18
    u16 spriteIndex; // 0xA24
    u16 animationIndex; // 0xA26
    u8 yRotationOffset; // 0xA28
    u8 animationMode; // 0xA29
    volatile u8 flags; // 0xA2A
} MapObject;

// 0x80141C98
typedef struct {
    u32 *textureIndex; // 0xC98
    u32 *paletteIndex; // 0xC9C
    u8 *spriteToPaletteIndex; // 0xCA0
    u8 x; // 0xCA4
    u8 z; // 0xCA5
    u8 y; // 0xCA6 - fixed world-space Y baseline; 0 = sample terrain height instead
    u16 spriteIndexToFirstGrid[MAX_GROUND_OBJECTS]; // 0xCA8
    u16 gridToSpriteIndex[GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT];
    u16 previousGridPosition[GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT];
    u16 nextGridPosition[GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT]; // 0xD28
} GroundObjects;

// 0x5528
// 0x80143168
typedef struct {
    void *timg; // 0x0
    void *pal; // 0x4
    u32 width; // 0x8
    u32 height; // 0xC
    u32 fmt; // 0x10
    u16 spriteNumber; // 0x14
    u16 size; // 0x16
    Vec3f coordinates; // 0x18
} GroundObjectBitmap;

// 0x80141B64
typedef struct {
    Vec3f coordinates;
    u16 spriteIndex;
    u16 animationIndex;
    u8 flags;
} WeatherSprite;

// 0x80142868
typedef struct {
    u16 modificationSequence[MAX_MAP_ADDITION_STEPS];
    u16 processingDelays[MAX_MAP_ADDITION_STEPS];
    u16 processingTimer; 
    u16 currentStep;
    u8 x;
    u8 z;
    u16 flags;
} MapAdditions;

// 0x8014198C
// offset 0x3D4C
typedef struct {
    Vec3f frustumCorner0;
    Vec3f frustumCorner1; 
    Vec3f frustumCorner2;
    Vec3f frustumCorner3;
    Vec3f rotation;
    Vec3f viewOffset; 
    u8 cameraTileX; 
    u8 cameraTileZ; 
    u8 viewExtentX; 
    u8 viewExtentZ;
} MapCameraView;

// D_801580A4
typedef struct {
    Vec3f translation; // 0xA4
    Vec3f scale; // 0xB0
    Vec3f rotation; // 0xBC
    Vec4f rgba; // 0xC8
    Vec4f currentRGBA; // 0xD8
    Vec4f targetRGBA; // 0xE8
    Vec4f deltaRGBA; // 0xF8
} MapGlobals;

// 0x1A608
// D_80158248
typedef struct {
    f32 mapOriginX; // 0x48
    f32 mapOriginZ; // 0x4C
    s16 RGBARate; // 0x50
    u16 renderedVertexCount; // 0x52
    u16 startingVertex; // 0x54
    u16 totalVertexCount; // 0x56
    u8 coreMapObjectsCount;
    u8 mapObjectCount; // 0x59
    u16 flags; // 0x5A
} MapState;

typedef struct {
      u8 baseHeight;           
      u8 triangle1[3][3];         
      u8 triangle2[3][3];
} TerrainQuad;

// 0x8013DC40
typedef struct  {
    void *mesh;
    u8 *terrainQuads;
    u8 **gridToLevelInteractionIndex;
    u8 *coreMapObjects;
    void *tileTextures;
    void *tilePalettes;
    void *coreMapObjectsTextures;
    void *coreMapObjectsPalettes;
    u8 *mapAdditionsMetadataPtr;
    MapGrid mapGrid; // 0x24
    Tile tiles[MAX_MAP_TILES]; // 0x30
    u16 textureToFirstGrid[MAX_TILE_TEXTURES + 1]; // 0x3030
    u16 nextGridPositionWithSharedTile[MAX_TILE_TEXTURES]; // 0x30D2
    u32 unused1[758];
    MapCameraView mapCameraView; // 0x3D4C
    CoreMapObjectsMetadata coreMapObjectsMetadata[MAX_CORE_MAP_OBJECT_TYPES]; // 0x3D98
    MapObject mapObjects[12]; // 0x3DD8
    u32 unused2[20];
    WeatherSprite weatherSprites[MAX_WEATHER_SPRITES];
    GroundObjects groundObjects; // 0x4058, foragable items
    MapAdditions mapAdditions[MAX_MAP_ADDITIONS]; // 0x4C28
    GroundObjectBitmap groundObjectBitmaps[56]; // 0x5528
    u32 unused3[72]; // 0x5D08
    Gfx tileRenderingCommands[10240]; // 0x5E28, 0x80143A68
    u8 visibilityGrid[MAX_MAP_HEIGHT][MAX_MAP_WIDTH]; // 0x19E28
    MapGlobals mapGlobals; // 0x1A464
    u32 unused4[80]; // 0x1A4C8
    MapState mapState; // 0x1A608
} MainMap;

extern void initializeMap(void);
extern void func_800337D0(void);    
extern bool setupMap(u16 mapIndex, u8* grid, void* mesh, u8* terrainQuads, u8** gridToLevelInteractionIndex, u8* coreMapObjectsData, void* tileTextures, void* tilePalettes, void* coreMapObjectsTextures, void* coreMapObjectsPalettes, u8 *mapAdditionsMetadataPtr);
extern bool deactivateMapSprites(u16 mapIndex);  
extern bool setMapTranslation(u16, f32, f32, f32);
extern bool func_80034298(u16, f32, f32, f32);   
extern bool setMapScale(u16 mapIndex, f32 x, f32 y, f32 z);
extern bool setMapRotation(u16, f32, f32, f32);     
extern bool setMapRGBA(u16 mapIndex, u8 r, u8 g, u8 b, u8 a);
extern bool setMapCameraView(u16 mapIndex, u8 cameraTileX, u8 cameraTileZ, u8 viewExtentX, u8 viewExtentZ, f32 x, f32 y, f32 z, u8 updateCameraBounds);
extern bool adjustMapRotation(u16 mapIndex, f32 x, f32 y, f32 z);
extern bool setMapRGBAWithTransition(u16 mapIndex, u8 r, u8 g, u8 b, u8 a, s16 rate);
extern bool setMapObject(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex, f32 x, f32 y, f32 z, u8 yRotationOffset, u8 animationMode, u8 screenWrap, u8 bobbing);
extern bool setMapWeatherSprite(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex);
extern bool setMapObjectAnimation(u16, u8, u16);
extern bool deactivateMapObject(u16, u8);     
extern bool loadGroundObjects(u16 mapIndex, u8 x, u8 z, u32* textureIndex, u32* paletteIndex, u8* spriteToPaletteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u8 y);
extern bool setMapGroundObjectSpriteIndex(u16 mapIndex, u16 spriteIndex, u8 x, u8 z);
extern bool setGroundObjectBitmap(u16 mapIndex, u16 bitmapIndex, u16 spriteIndex, f32 x, f32 y, f32 z);
extern f32 getTerrainHeightAtPosition(u16 mapIndex, f32, f32);      
extern bool checkTileEmpty(u16 mapIndex, f32 x, f32 z);
extern bool checkTileHasGroundObject(u16 mapIndex, f32 x, f32 z);
extern Vec3f getTileCoordinates(MainMap* map, f32 x, f32 z);
extern u8 getLevelInteractionIndexFromPosition(u16, f32, f32);
extern Vec3f convertWorldToTileCoordinates(u16, f32, f32);   
extern Vec3f getMapGroundObjectCoordinates(u16 mapIndex, f32 x, f32 z);
extern u16 getMapGroundObjectSpriteIndex(u16, f32, f32);  
extern bool setMapGroundObjectSpriteIndexFromFloat(u16, u16, f32, f32);
extern bool checkMapRGBADone(u16);      
extern void setGridToTileTextureMappings(u16 mapIndex);                                 
extern void setGroundObjects(u16 mapIndex); 
extern u16 getTileIndexFromGrid(u16, u8, u8);
extern bool updateGroundObjects(u16 mapIndex);
extern bool setMapAdditionSequenceStep(u16 mapIndex, u16 mapAdditionIndex, u16 step, u16 metadataIndex, u16 delay);
extern bool activateMapAddition(u16, u16, u8);       
extern bool initializeMapAdditionAtPosition(u16 mapIndex, u16 mapAdditionIndex, u8 x, u8 z);
extern bool setStaticMapAddition(u16 mapIndex, u16 mapAdditionIndex);
extern bool setMapAdditionIndexFromCoordinates(u16, u16, u8, u8);   
extern void updateMapGraphics(void);
extern Vec3f getGroundObjectWorldPosition(u16, u8, u8); 

extern MainMap mainMap[1];

#endif