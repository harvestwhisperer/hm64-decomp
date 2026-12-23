#include "common.h"
#include "yay0.h"

#include "system/map.h"

#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/math.h"
#include "system/mapController.h"
#include "system/sceneGraph.h"

#include "mainproc.h" 
  
// forward declarations
Vec3f getTerrainHeight(TerrainQuad *quad, f32 x, f32 z, u8 fallbackHeight);
void updateCameraViewBounds(MapCameraView*);
bool checkTileVisible(MainMap *map, u8 arg1, u8 arg2);       
bool updateGridsWithMapAdditions(u16, u16, u8, u8, u16);       
Vec3f getMapGroundObjectCoordinates(u16, f32, f32);                  
inline u16 getTileIndexFromGrid(u16 mapIndex, u8 x, u8 z);
Gfx* prepareTileTextures(Gfx* dl, MainMap* map, u8 arg2);
u16 getMapGroundObjectSpriteIndex(u16, f32, f32);  
void initializeMesh(MainMap*); 
void setGridToTileTextureMappings(u16 mapIndex);
void setMapGrid(MapGrid*, u8*);                 
u8* func_800374C0(TileRenderingInfo*, u8*);
u8* setTileVertexData(Tile* vtx, u8* data);    
u16* getTileVtxPtrFromCount(u16 arg0, void *arg1);
u32 setTileVertices(MainMap*, u16, f32, f32, f32);
Gfx* renderTiles(Gfx*, MainMap*, u16, u8);
u16 buildTileRenderingCommands(Gfx*, MainMap*, TileRenderingInfo[]);  
Gfx* appendTileToDL(Gfx* arg0, MainMap* arg1, u16 arg2, f32 arg3, f32 arg4, f32 arg5);
void setCoreMapObjects(MainMap*);  
void setCoreMapObject(CoreMapObject* coreMapObject, u8* data);                        
void setCoreMapObjectsMetadata(CoreMapObjectsMetadata* metadata, u8* data); 
u8* getCoreMapObjectPtrFromCount(u16 arg0, u8* arg1);     
void setTerrainQuad(TerrainQuad *quad, u8* quadData, u16 vtxIndex);
u8* getMapAdditionsMetadataPtrFromIndex(u16 mapAdditionIndex, u8 *ptr);
void setupCoreMapObjectSprites(MainMap*); 
void setupMapObjectSprites(MainMap*); 
void setupWeatherSprites(MainMap*); 
void processMapSceneNode(u16, Gfx*);                 
void renderGroundObjects(MainMap*);         
void processMapAdditions(u16);   

// bss
MainMap mainMap[MAX_MAPS];

f32 frustumEdgeCoefficient0;
f32 frustumEdgeCoefficient1;
f32 frustumEdgeCoefficient2;
f32 frustumEdgeCoefficient3;

CoreMapObject coreMapObjects[0x100];

u8 globalBobbingYOffset;
u8 globalBobbingFrameCounter;

u8 gridPositionToX[1596];
u8 gridPositionToZ[1596];

Gfx mapDisplayList[2][6912] __attribute__((aligned(16)));
Vtx tileVertices[2][2560];

Vtx groundObjectVertices[2][320][4];
Gfx groundObjectBitmapsDisplayList[2][0x1000] __attribute__((aligned(16)));

static f32 groundObjectTerrainHeightCache[GROUND_OBJECT_GRID_SIZE];

u16 previousGridPositionForTileTexture[MAX_TILE_TEXTURES];

// data 

u8 gridIndexToTileIndexX[GROUND_OBJECT_GRID_SIZE] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
};

u8 gridIndexToTileIndexZ[GROUND_OBJECT_GRID_SIZE] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03,
    0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05,
    0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
    0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09,
    0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x09, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A,
    0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0B, 0x0B, 0x0B, 0x0B,
    0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B, 0x0B,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
    0x0C, 0x0C, 0x0C, 0x0C, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E,
    0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0F, 0x0F, 0x0F, 0x0F,
    0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F, 0x0F,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
    0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12,
    0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x13, 0x13, 0x13, 0x13,
    0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13, 0x13,
    0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14,
    0x14, 0x14, 0x14, 0x14, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15,
    0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16,
    0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x16, 0x17, 0x17, 0x17, 0x17,
    0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17, 0x17,
    0x00, 0x00, 0x00, 0x00,
};

// rodata
static const Gfx D_8011ED68;
static const Gfx D_8011ED70;
static const Gfx D_8011ED78;
static const Gfx D_8011ED88;
static const Gfx D_8011EDC8;
static const Gfx D_8011ED80;
static const Gfx D_8011ED90;
static const Gfx D_8011ED98;
static const Gfx D_8011EDA0;
static const Gfx D_8011EDA8;
static const Gfx D_8011EDD0;
static const Gfx D_8011EDD8;

static inline u16 swap16TileIndex(Swap16 halfword) {

    Swap16 swap; 
    
    swap.byte[1] = halfword.byte[0];
    swap.byte[0] = halfword.byte[1];

    swap.halfword -= 1;
    
    return swap.halfword; 

}

void initializeMap(void) {

    u16 i, j;

    globalBobbingFrameCounter = 0;
    globalBobbingYOffset = 0;
    
    for (i = 0; i < MAX_MAPS; i++) {
        
        mainMap[i].mapState.flags = 0;
        mainMap[i].mapState.renderedVertexCount = 0;
        mainMap[i].mapState.startingVertex = 0;
        mainMap[i].mapState.totalVertexCount = 0;

        mainMap[i].mapGlobals.translation.x = 0;
        mainMap[i].mapGlobals.translation.y = 0;
        mainMap[i].mapGlobals.translation.z = 0;
 
        mainMap[i].mapGlobals.scale.x = 1.0f;
        mainMap[i].mapGlobals.scale.y = 1.0f;
        mainMap[i].mapGlobals.scale.z = 1.0f;
 
        mainMap[i].mapGlobals.rotation.x = 0;
        mainMap[i].mapGlobals.rotation.y = 0;
        mainMap[i].mapGlobals.rotation.z = 0;

        mainMap[i].mapGlobals.currentRGBA.r = 255.0f;
        mainMap[i].mapGlobals.currentRGBA.g = 255.0f;
        mainMap[i].mapGlobals.currentRGBA.b = 255.0f;
        mainMap[i].mapGlobals.currentRGBA.a = 255.0f;

        mainMap[i].mapCameraView.cameraTileX = 0;
        mainMap[i].mapCameraView.cameraTileZ = 0;
        mainMap[i].mapCameraView.viewExtentX = 0;
        mainMap[i].mapCameraView.viewExtentZ = 0;

        mainMap[i].mapCameraView.viewOffset.x = 0;
        mainMap[i].mapCameraView.viewOffset.y = 0;
        mainMap[i].mapCameraView.viewOffset.z = 0;

        mainMap[i].mapCameraView.frustumCorner0.x = 0;
        mainMap[i].mapCameraView.frustumCorner0.y = 0;
        mainMap[i].mapCameraView.frustumCorner0.z = 0;

        mainMap[i].mapCameraView.frustumCorner1.x = 0;
        mainMap[i].mapCameraView.frustumCorner1.y = 0;
        mainMap[i].mapCameraView.frustumCorner1.z = 0;
        
        mainMap[i].mapCameraView.frustumCorner2.x = 0;
        mainMap[i].mapCameraView.frustumCorner2.y = 0;
        mainMap[i].mapCameraView.frustumCorner2.z = 0;

        mainMap[i].mapCameraView.frustumCorner3.x = 0;
        mainMap[i].mapCameraView.frustumCorner3.y = 0;
        mainMap[i].mapCameraView.frustumCorner3.z = 0;

        mainMap[i].mapCameraView.rotation.x = 0;
        mainMap[i].mapCameraView.rotation.y = 0;
        mainMap[i].mapCameraView.rotation.z = 0;
  
        for (j = 0; j < MAX_MAP_TILES; j++) {
            mainMap[i].tiles[j].renderingCommandsOffset = 0;
            mainMap[i].tiles[j].triCount = 0;
            mainMap[i].tiles[j].yOffset = 0;
            mainMap[i].tiles[j].fallbackHeight = 0;
            mainMap[i].tiles[j].textureIndex = 0;
            mainMap[i].tiles[j].verticesPerTile = 0;
        }
    
    }

} 

bool setupMap(u16 mapIndex, 
    u8* grid, 
    void* mesh, 
    u8* terrainQuads, 
    u8** gridToLevelInteractionIndex, 
    u8* coreMapObjectsData, 
    void* tileTextures, 
    void* tilePalettes, 
    void* coreMapObjectsTextures, 
    void* coreMapObjectsPalettes, 
    u8 *mapAdditionsMetadataPtr) {
    MainMap *mm = &mainMap[mapIndex];


    bool result;

    u16 i, j;

    u8 centerTileX;
    u8 centerTileZ;

    result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && !(mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapState.flags = MAP_ACTIVE;
        mm->mapState.renderedVertexCount = 0;
        mm->mapState.mapObjectCount = 0;
        
        mm->mesh = mesh;
        mm->terrainQuads = terrainQuads;
        mm->gridToLevelInteractionIndex = gridToLevelInteractionIndex;
        mm->coreMapObjects = coreMapObjectsData;

        mm->tileTextures = tileTextures;
        mm->tilePalettes = tilePalettes;
        mm->coreMapObjectsTextures = coreMapObjectsTextures;
        mm->coreMapObjectsPalettes = coreMapObjectsPalettes;

        mm->mapAdditionsMetadataPtr = mapAdditionsMetadataPtr;

        for (i = 0; i < 16; i++) {

            mm->coreMapObjectsMetadata[i].spriteIndex = 0; 
            mm->coreMapObjectsMetadata[i].repeatObjectCount = 0; 
            mm->coreMapObjectsMetadata[i].unk_0 = 0; 

        }

        for (i = 0; i < MAX_CORE_MAP_OBJECTS; i++) {
            coreMapObjects[i].flags = 0;
        }

        for (i = 0; i < MAX_MAP_OBJECTS; i++) {
            mm->mapObjects[i].flags = 0;
        }

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {
            mm->groundObjects.spriteIndexToGrid[i] = 0xFFFF;
        }

        for (i = 0; i < MAX_WEATHER_SPRITES; i++) {
            mm->weatherSprites[i].flags = 0;
        }

        for (i = 0; i < GROUND_OBJECT_GRID_SIZE; i++) {
            mm->groundObjects.gridToSpriteIndex[i] = 0;
            mm->groundObjects.previousGridToSpriteIndex[i] = 0;
            mm->groundObjects.nextGridToSpriteIndex[i] = 0;
        }

        for (i = 0; i < MAX_MAP_ADDITIONS; i++) {

            for (j = 0; j < 16; j++) {
                mm->mapAdditions[i].modificationSequence[j] = 0xFFFF;
                mm->mapAdditions[i].processingDelays[j] = 0;
            }
            
            mm->mapAdditions[i].processingTimer = 0;
            mm->mapAdditions[i].currentStep = 0;
            mm->mapAdditions[i].flags = 0;
            
        }

        setMapGrid(&mm->mapGrid, grid);

        initializeMesh(mm);
        setGridToTileTextureMappings(mapIndex);
        setCoreMapObjects(mm);

        // setup camera
        centerTileX = mm->mapGrid.mapWidth / 2;
        centerTileZ = mm->mapGrid.mapHeight / 2;

        setMapCameraView(mapIndex, centerTileX, centerTileZ, centerTileX, centerTileZ, 0.0f, 0.0f, 0.0f, 1);
        updateCameraViewBounds(&mm->mapCameraView);

        mm->mapState.mapOriginX = ((mm->mapGrid.mapWidth * mm->mapGrid.tileSizeX) / 2) + (mm->mapGrid.tileSizeX / 2);
        mm->mapState.mapOriginZ = ((mm->mapGrid.mapHeight * mm->mapGrid.tileSizeZ) / 2) + (mm->mapGrid.tileSizeZ / 2);

        for (i = 0; i < 1596; i++) {
            gridPositionToX[i] = i % mm->mapGrid.mapWidth;
            gridPositionToZ[i] = i / mm->mapGrid.mapWidth;
        }
        
        result = TRUE;
        
    }

    return result;
    
}

bool deactivateMapSprites(u16 mapIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;

    u8 i;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        globalBobbingFrameCounter = 0;
        globalBobbingYOffset = 0;

        for (i = 0; i < MAX_MAP_OBJECTS; i++) {
            
            if (mm->mapObjects[i].flags & MAP_OBJECT_ACTIVE) {
                deactivateSprite(mm->mapObjects[i].spriteIndex);
            }
            
            mm->mapObjects[i].flags = 0;

        }
        
        for (i = 0; i < MAX_WEATHER_SPRITES; i++) { 
            
            if (mm->weatherSprites[i].flags & MAP_WEATHER_SPRITE_ACTIVE) {
                deactivateSprite(mm->weatherSprites[i].spriteIndex);
            }

            mm->weatherSprites[i].flags = 0;

        }
        
        mm->mapState.flags = 0;

        result = TRUE;
        
    }

    return result;

}

bool setMapTranslation(u16 mapIndex, f32 x, f32 y, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        mm->mapGlobals.translation.x = x;
        mm->mapGlobals.translation.y = y;
        mm->mapGlobals.translation.z = z;

        result = TRUE;

    }
    
    return result;
    
}

bool setMapScale(u16 mapIndex, f32 arg1, f32 arg2, f32 arg3) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.scale.x = arg1;
        mm->mapGlobals.scale.y = arg2;
        mm->mapGlobals.scale.z = arg3;
        
        result = TRUE;

    }
    
    return result;
}

bool setMapRotation(u16 mapIndex, f32 arg1, f32 arg2, f32 arg3) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.rotation.x = arg1;
        mm->mapGlobals.rotation.y = arg2;
        mm->mapGlobals.rotation.z = arg3;
        
        result = TRUE;

    }
    
    return result;

}

bool setMapRGBA(u16 mapIndex, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    MainMap *mm = &mainMap[mapIndex];

    
    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.currentRGBA.r = arg1;
        mm->mapGlobals.currentRGBA.g = arg2;
        mm->mapGlobals.currentRGBA.b = arg3;
        mm->mapGlobals.currentRGBA.a = arg4;
        
        mm->mapGlobals.targetRGBA.r = arg1;
        mm->mapGlobals.targetRGBA.g = arg2;
        mm->mapGlobals.targetRGBA.b = arg3;
        mm->mapGlobals.targetRGBA.a = arg4;
    
        result = TRUE; 

    }
    
    return result;

}

bool setMapCameraView(u16 mapIndex, u8 arg1, u8 arg2, u8 arg3, u8 arg4, f32 x, f32 y, f32 z, bool updateCameraBounds) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        mm->mapCameraView.cameraTileX = arg1;
        mm->mapCameraView.cameraTileZ = arg2;
        mm->mapCameraView.viewExtentX = arg3;
        mm->mapCameraView.viewExtentZ = arg4;

        mm->mapCameraView.viewOffset.x = -x;
        mm->mapCameraView.viewOffset.y = -y;
        mm->mapCameraView.viewOffset.z = -z;
        
        if (updateCameraBounds == TRUE) {
            mm->mapState.flags |= MAP_CAMERA_BOUNDS_UPDATE;
        } else {
            mm->mapState.flags &= ~MAP_CAMERA_BOUNDS_UPDATE;
        }

        updateCameraViewBounds(&mm->mapCameraView);
        
        result = TRUE;

    }
    
    return result;
    
}

bool adjustMapTranslation(u16 mapIndex, f32 x, f32 y, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.translation.x += x;
        mm->mapGlobals.translation.y += y;
        mm->mapGlobals.translation.z += z;
        
        result = TRUE;

    }
    
    return result;

}

// unused
// bool adjustMapScale(u16 mapIndex, f32 x, f32 y, f32 z) {

//     bool result = FALSE;
    
//     if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
//         mainMap[mapIndex].mapGlobals.scale.x += x;
//         mainMap[mapIndex].mapGlobals.scale.y += y;
//         mainMap[mapIndex].mapGlobals.scale.z += z;
        
//         result = TRUE;

//     }
    
//     return result;

// }

bool adjustMapRotation(u16 mapIndex, f32 x, f32 y, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.rotation.x += x;
        mm->mapGlobals.rotation.y += y;
        mm->mapGlobals.rotation.z += z;
        
        result = TRUE;

    }
    
    return result;

}

bool adjustMapRGBA(u16 mapIndex, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->mapGlobals.currentRGBA.r += arg1;
        mm->mapGlobals.currentRGBA.g += arg2;
        mm->mapGlobals.currentRGBA.b += arg3;
        mm->mapGlobals.currentRGBA.a += arg4;
        
        result = TRUE;

    }
    
    return result;
    
}

bool setMapRGBAWithTransition(u16 mapIndex, u8 r, u8 g, u8 b, u8 a, s16 rate) {
    MainMap *mm = &mainMap[mapIndex];


    bool result;

    f32 temp;

    s16 absRate = getAbsoluteValue(rate);

    result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        mm->mapGlobals.targetRGBA.r = r;
        mm->mapGlobals.targetRGBA.g = g;
        mm->mapGlobals.targetRGBA.b = b;
        mm->mapGlobals.targetRGBA.a = a;

        mm->mapState.RGBARate = absRate;

        mm->mapState.flags &= ~MAP_RGBA_FINISHED;

        if (mm->mapGlobals.targetRGBA.r < mm->mapGlobals.currentRGBA.r) {
            temp = mm->mapGlobals.currentRGBA.r - mm->mapGlobals.targetRGBA.r;
        } else {
            temp = mm->mapGlobals.targetRGBA.r - mm->mapGlobals.currentRGBA.r;
        }

        mm->mapGlobals.deltaRGBA.r = (temp * absRate) / 255.0f;
        
        if (mm->mapGlobals.targetRGBA.g < mm->mapGlobals.currentRGBA.g) {
            temp = mm->mapGlobals.currentRGBA.g - mm->mapGlobals.targetRGBA.g;
        } else {
            temp = mm->mapGlobals.targetRGBA.g - mm->mapGlobals.currentRGBA.g;
        }

        mm->mapGlobals.deltaRGBA.g = (temp * absRate) / 255.0f;

        if (mm->mapGlobals.targetRGBA.b < mm->mapGlobals.currentRGBA.b) {
            temp = mm->mapGlobals.currentRGBA.b - mm->mapGlobals.targetRGBA.b;
        } else {
            temp = mm->mapGlobals.targetRGBA.b - mm->mapGlobals.currentRGBA.b;
        }

        mm->mapGlobals.deltaRGBA.b = (temp * absRate) / 255.0f;
        
        if (mm->mapGlobals.targetRGBA.a < mm->mapGlobals.currentRGBA.a) {
            temp = mm->mapGlobals.currentRGBA.a - mm->mapGlobals.targetRGBA.a;
        } else {
            temp = mm->mapGlobals.targetRGBA.a - mm->mapGlobals.currentRGBA.a;
        }

        mm->mapGlobals.deltaRGBA.a = (temp * absRate) / 255.0f;

        result = TRUE;

    }

    return result;
    
}

// unused
// bool adjustMapCameraView(u16 mapIndex, s8 arg1, s8 arg2, s8 arg3, u8 arg4, f32 arg5, f32 arg6, f32 arg7) {

//     bool result = FALSE; 

//     if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) { 

//         mainMap[mapIndex].mapCameraView.cameraTileX += arg1;

//         mainMap[mapIndex].mapCameraView.frustumCorner0.y = 0;
//         mainMap[mapIndex].mapCameraView.frustumCorner1.y = 0;
//         mainMap[mapIndex].mapCameraView.frustumCorner2.y = 0;
//         mainMap[mapIndex].mapCameraView.frustumCorner3.y = 0;
        
//         mainMap[mapIndex].mapCameraView.cameraTileZ += arg2;
//         mainMap[mapIndex].mapCameraView.viewExtentX += arg3;
//         mainMap[mapIndex].mapCameraView.viewExtentZ += arg4;

//         mainMap[mapIndex].mapCameraView.viewOffset.x += arg5;
//         mainMap[mapIndex].mapCameraView.viewOffset.y += arg6;
//         mainMap[mapIndex].mapCameraView.viewOffset.z += arg7;

//         mainMap[mapIndex].mapCameraView.frustumCorner0.x += arg1;
//         mainMap[mapIndex].mapCameraView.frustumCorner0.z += arg2;

//         mainMap[mapIndex].mapCameraView.frustumCorner1.x += arg1;
//         mainMap[mapIndex].mapCameraView.frustumCorner1.z += arg2;

//         mainMap[mapIndex].mapCameraView.frustumCorner2.x += arg1;
//         mainMap[mapIndex].mapCameraView.frustumCorner2.z += arg2;

//         mainMap[mapIndex].mapCameraView.frustumCorner3.x += arg1;
//         mainMap[mapIndex].mapCameraView.frustumCorner3.z += arg2;
        
//         result = TRUE;
    
//     }

//     return result;
    
// }

bool setMapObject(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex, f32 x, f32 y, f32 z, u8 arg7, u8 animationMode, bool screenWrap, bool argA) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
         
        mm->mapObjects[index].spriteIndex = spriteIndex; 
        mm->mapObjects[index].animationIndex = animationIndex;

        mm->mapObjects[index].coordinates.x = x;
        mm->mapObjects[index].coordinates.y = y;
        mm->mapObjects[index].coordinates.z = z;

        mm->mapObjects[index].unk_10 = arg7;
        mm->mapObjects[index].animationMode = animationMode;

        mm->mapObjects[index].flags |= MAP_OBJECT_ACTIVE;
        
        if (screenWrap) {
            mm->mapObjects[index].flags |= MAP_OBJECT_SCREEN_WRAP;
        }

        if (argA) {
            mm->mapObjects[index].flags |= 8;
        }

        result = TRUE;
        
        mm->mapState.mapObjectCount++;

    }
    
    return result;

}

bool setMapWeatherSprite(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
 
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        mm->weatherSprites[index].spriteIndex = spriteIndex;
        mm->weatherSprites[index].animationIndex = animationIndex;
        mm->weatherSprites[index].flags = MAP_WEATHER_SPRITE_ACTIVE;

        result = TRUE;

    }

    return result; 
        
}

bool setMapObjectAnimation(u16 mapIndex, u8 mapObjectIndex, u16 animationIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) { 
        
        resetAnimationState(mm->mapObjects[mapObjectIndex].spriteIndex);
        
        mm->mapObjects[mapObjectIndex].animationIndex = animationIndex;
        mm->mapObjects[mapObjectIndex].flags &= ~MAP_OBJECT_ANIMATION_INITIALIZED;

        result = TRUE;

    }

    return result;
    
}

bool deactivateMapObject(u16 mapIndex, u8 index) {
    
    MainMap *mm = &mainMap[mapIndex];

    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) { 

        if (mm->mapObjects[index].flags & MAP_OBJECT_ANIMATION_INITIALIZED) {
            deactivateSprite(mm->mapObjects[index].spriteIndex);
            mm->mapObjects[index].flags = 0;
            result = TRUE;
        }
    }

    return result;
    
}

bool loadGroundObjects(u16 mapIndex, u8 x, u8 z, u32* textureIndex, u32* paletteIndex, u8* spriteToPaletteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u8 y) {
    
    MainMap *mm = &mainMap[mapIndex];

    bool result = FALSE;
    
    u32 assetIndex[8] __attribute__((aligned(8))); // DMA destination

    u32 offset1;
    u32 offset2;
    u32 offset3;
    u32 offset4;
    u32 offset5;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        mm->groundObjects.textureIndex = textureIndex;
        mm->groundObjects.paletteIndex = paletteIndex;
        mm->groundObjects.spriteToPaletteIndex = spriteToPaletteIndex;

        // grid positions
        mm->groundObjects.x = x;
        mm->groundObjects.z = z;
        mm->groundObjects.y = y;
        
        if (!(mapControllers[mapIndex].flags & MAP_CONTROLLER_GROUND_OBJECTS_CACHED)) {

            nuPiReadRom(romAssetsIndexStart, assetIndex, romAssetsIndexEnd - romAssetsIndexStart);

            offset1 = assetIndex[0];
            offset2 = assetIndex[1];
            offset3 = assetIndex[2];
            offset4 = assetIndex[3];
            offset5 = assetIndex[4];

            dmaReadRom(romTextureStart + offset1, mm->groundObjects.textureIndex, offset2 - offset1);
            nuPiReadRom(romTextureStart + offset2, mm->groundObjects.paletteIndex, offset3 - offset2);
            nuPiReadRom(romTextureStart + offset4, mm->groundObjects.spriteToPaletteIndex, offset5 - offset4);

            mapControllers[mapIndex].flags |= MAP_CONTROLLER_GROUND_OBJECTS_CACHED;

        }

        result = TRUE;

    }

    return result;

}

bool setMapGroundObjectSpriteIndex(u16 mapIndex, u16 spriteIndex, u8 x, u8 z) {
    MainMap *mm = &mainMap[mapIndex];

    
    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        // FIXME: likely a multidimensional array
        mm->groundObjects.gridToSpriteIndex[z * 0x14 + x] = spriteIndex;
        result = TRUE;

    }

    return result;
    
}

// used for maps with foragable items
bool setGroundObjectBitmap(u16 mapIndex, u16 bitmapIndex, u16 spriteIndex, f32 x, f32 y, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
    
        if (bitmapIndex) {
            
            setBitmapFormat(&mm->groundObjectBitmaps[bitmapIndex], getTexturePtr(spriteIndex, mm->groundObjects.textureIndex), getPalettePtrType2(spriteIndex, mm->groundObjects.paletteIndex, mm->groundObjects.spriteToPaletteIndex));
              
            mm->groundObjectBitmaps[bitmapIndex].coordinates.x = x; 
            mm->groundObjectBitmaps[bitmapIndex].coordinates.y = y;
            mm->groundObjectBitmaps[bitmapIndex].coordinates.z = z;
            
            result = TRUE;

        }    
    }
    
    return result;

}

inline u16 getTileIndexFromGrid(u16 mapIndex, u8 x, u8 z) {

    MainMap *mm = &mainMap[mapIndex];

    return swap16TileIndex((Swap16)(&mm->mapGrid.gridToTileIndex[mm->mapGrid.mapWidth * z])[x]);

}

f32 getTerrainHeightAtPosition(u16 mapIndex, f32 x, f32 z) {
    MainMap *mm = &mainMap[mapIndex];

    
    Vec3f vec;
    TerrainQuad quad;

    f32 result;

    f32 worldX, worldZ, tileX, tileZ;
    f32 tileOriginZ;
    f32 xRemainder, zRemainder;
    
    u8 tileIndexX, tileIndexZ;
    u16 tileIndex;

    result = 0.0f;

    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE) {

        worldX = x + mm->mapState.mapOriginX;
        tileX = worldX / mm->mapGrid.tileSizeX;
        
        tileIndexX = (u8)tileX;
        
        worldZ = z + mm->mapState.mapOriginZ;
        tileZ = worldZ / mm->mapGrid.tileSizeZ;
        
        xRemainder = worldX - tileIndexX * mm->mapGrid.tileSizeX;
        
        tileIndexZ = (u8)tileZ; 
        
        tileOriginZ = tileIndexZ * mm->mapGrid.tileSizeZ;        

        tileIndex = getTileIndexFromGrid(mapIndex, tileIndexX, tileIndexZ);
        
        zRemainder = worldZ - tileOriginZ;
        
        setTerrainQuad(&quad, mm->terrainQuads, tileIndex);
        
        vec = getTerrainHeight(&quad, xRemainder, zRemainder, mm->tiles[tileIndex].fallbackHeight);
        
        result = mm->tiles[tileIndex].yOffset + vec.y;
        
    }

    return result;
    
}

Vec3f getTerrainHeight(TerrainQuad *quad, f32 x, f32 z, u8 fallbackHeight) {
  
    Plane planeEquation;
    
    Vec3f heightResult;

    f32 height;

    heightResult.x = 0.0f;
    heightResult.y = 0.0f;
    heightResult.z = 0.0f;

    planeEquation = calculatePlaneEquation( 
        quad->triangle1[0][0], 
        quad->triangle1[0][1], 
        quad->triangle1[0][2], 
        quad->triangle1[1][0], 
        quad->triangle1[1][1], 
        quad->triangle1[1][2], 
        quad->triangle1[2][0], 
        quad->triangle1[2][1], 
        quad->triangle1[2][2]);

    height = getHeightFromPlane(x, z, planeEquation);

    if (isPointInTriangle(x, 
            height, 
            z, 
            quad->triangle1[0][0], 
            quad->triangle1[0][1], 
            quad->triangle1[0][2], 
            quad->triangle1[1][0], 
            quad->triangle1[1][1], 
            quad->triangle1[1][2], 
            quad->triangle1[2][0], 
            quad->triangle1[2][1], 
            quad->triangle1[2][2])) {

        if (height != 0.0f) {
            heightResult.y = height;
        } else {
            heightResult.y = fallbackHeight;            
        }

    } else {

        planeEquation = calculatePlaneEquation( 
            quad->triangle2[0][0], 
            quad->triangle2[0][1], 
            quad->triangle2[0][2], 
            quad->triangle2[1][0], 
            quad->triangle2[1][1], 
            quad->triangle2[1][2], 
            quad->triangle2[2][0], 
            quad->triangle2[2][1], 
            quad->triangle2[2][2]);

        height = getHeightFromPlane(x, z, planeEquation);
        
        if (isPointInTriangle(x, 
                height, 
                z, 
                quad->triangle2[0][0], 
                quad->triangle2[0][1], 
                quad->triangle2[0][2], 
                quad->triangle2[1][0], 
                quad->triangle2[1][1], 
                quad->triangle2[1][2], 
                quad->triangle2[2][0], 
                quad->triangle2[2][1], 
                quad->triangle2[2][2])) {
            
            if (height != 0.0f) {
                heightResult.y = height;
            } else {
                heightResult.y = fallbackHeight;
            }

        } else if (evaluatePlaneEquation(x, height, z, planeEquation) < 0.0f) {
            heightResult.y = quad->baseHeight;
        } else {
            heightResult.y = fallbackHeight;
        }

    }

    return heightResult;

}

bool checkTileHasGroundObject(u16 mapIndex, f32 x, f32 z) {

    MainMap *mm = &mainMap[mapIndex];

    Vec3f vec;
    
    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {

        vec = getMapGroundObjectCoordinates(0, x, z);

        if (vec.y != 65535.0f) {
            result = getMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, vec.x, vec.z) != 0;
        }

    }
    
    return result;

}

// alternate
/*
Vec3f* getTileCoordinates(Vec3f* arg0, MainMap* map, f32 x, f32 z) {
    
    Vec3f vec;

    vec.x = (x + map->mapState.mapOriginX) / map->mapGrid.tileSizeX;
    vec.y = 0;
    vec.z = (z + map->mapState.mapOriginZ) / map->mapGrid.tileSizeZ;

    *arg0 = vec;
    
    return arg0;
    
}
*/

Vec3f getTileCoordinates(MainMap* map, f32 x, f32 z) {
    
    Vec3f tileCoordinates;

    tileCoordinates.x = (x + map->mapState.mapOriginX) / map->mapGrid.tileSizeX;
    tileCoordinates.y = 0;
    tileCoordinates.z = (z + map->mapState.mapOriginZ) / map->mapGrid.tileSizeZ;

    return tileCoordinates;
    
}

void updateCameraViewBounds(MapCameraView* mapCameraView) {

    Vec3f cornerOffset;
    Vec3f rotatedCenterOffset;

    cornerOffset.x = -mapCameraView->viewExtentX;
    cornerOffset.y = 0;
    cornerOffset.z = -mapCameraView->viewExtentZ;

    rotateVector3D(cornerOffset, &mapCameraView->frustumCorner0, mapCameraView->rotation);

    cornerOffset.x = -mapCameraView->viewExtentX;
    cornerOffset.y = 0;
    cornerOffset.z = mapCameraView->viewExtentZ;

    rotateVector3D(cornerOffset, &mapCameraView->frustumCorner1, mapCameraView->rotation);

    cornerOffset.x = mapCameraView->viewExtentX;
    cornerOffset.y = 0;
    cornerOffset.z = mapCameraView->viewExtentZ;

    rotateVector3D(cornerOffset, &mapCameraView->frustumCorner2, mapCameraView->rotation);

    cornerOffset.x = mapCameraView->viewExtentX;
    cornerOffset.y = 0;
    cornerOffset.z = -mapCameraView->viewExtentZ;

    rotateVector3D(cornerOffset, &mapCameraView->frustumCorner3, mapCameraView->rotation);

    rotatedCenterOffset.x = 0.0f;
    rotatedCenterOffset.y = 0;
    rotatedCenterOffset.z = 0.0f;
    
    rotateVector3D(rotatedCenterOffset, &rotatedCenterOffset, mapCameraView->rotation);
    
    mapCameraView->frustumCorner0.x += mapCameraView->cameraTileX + rotatedCenterOffset.x;
    mapCameraView->frustumCorner0.y = 0;
    mapCameraView->frustumCorner0.z += mapCameraView->cameraTileZ + rotatedCenterOffset.z;

    mapCameraView->frustumCorner1.x += mapCameraView->cameraTileX + rotatedCenterOffset.x;
    mapCameraView->frustumCorner1.y = 0;
    mapCameraView->frustumCorner1.z += mapCameraView->cameraTileZ + rotatedCenterOffset.z;

    mapCameraView->frustumCorner2.x += mapCameraView->cameraTileX + rotatedCenterOffset.x;
    mapCameraView->frustumCorner2.y = 0;
    mapCameraView->frustumCorner2.z += mapCameraView->cameraTileZ + rotatedCenterOffset.z;
    
    mapCameraView->frustumCorner3.x += mapCameraView->cameraTileX + rotatedCenterOffset.x;
    mapCameraView->frustumCorner3.y = 0;
    mapCameraView->frustumCorner3.z += mapCameraView->cameraTileZ + rotatedCenterOffset.z;
    
    frustumEdgeCoefficient0 = mapCameraView->frustumCorner0.x - mapCameraView->frustumCorner1.x;
    frustumEdgeCoefficient1 = mapCameraView->frustumCorner1.x - mapCameraView->frustumCorner2.x;
    frustumEdgeCoefficient2 = mapCameraView->frustumCorner2.x - mapCameraView->frustumCorner3.x;
    frustumEdgeCoefficient3 = mapCameraView->frustumCorner3.x - mapCameraView->frustumCorner0.x;
    
}

bool checkTileVisible(MainMap *map, u8 x, u8 z) {
    
  bool result = FALSE;

  // FIXME: likely macros
  if (-1.0f <= (((map->mapCameraView.frustumCorner0.z * (map->mapCameraView.frustumCorner1.x - x)) + (map->mapCameraView.frustumCorner1.z * (x - map->mapCameraView.frustumCorner0.x))) + (z * frustumEdgeCoefficient0))) {
    if (-1.0f <= (((map->mapCameraView.frustumCorner1.z * (map->mapCameraView.frustumCorner2.x - x)) + (map->mapCameraView.frustumCorner2.z * (x - map->mapCameraView.frustumCorner1.x))) + (z * frustumEdgeCoefficient1))) {
      if (-1.0f <= (((map->mapCameraView.frustumCorner2.z * (map->mapCameraView.frustumCorner3.x - x)) + (map->mapCameraView.frustumCorner3.z * (x - map->mapCameraView.frustumCorner2.x))) + (z * frustumEdgeCoefficient2))) {
        if (-1.0f <= (((map->mapCameraView.frustumCorner3.z * (map->mapCameraView.frustumCorner0.x - x)) + (map->mapCameraView.frustumCorner0.z * (x - map->mapCameraView.frustumCorner3.x))) + (z * frustumEdgeCoefficient3))) {
          result = TRUE;
        }
      }
    }
  }
    
  return result;

}

// unused
// void updateVisibilityGrid(MainMap* mainMap) {

//     u8 i, j;
//     u8 temp1, temp2, temp3, temp4;
    
//     mainMap->mapCameraView.viewExtentX = 13;
//     mainMap->mapCameraView.viewExtentZ = 13;

//     for (i = 0; i < 38; i++) {

//         for (j = 0; j < 42; j++) {
//             mainMap->visibilityGrid[i][j] = 0;
//         }
        
//     }

//     if (mainMap->mapCameraView.cameraTileX < mainMap->mapCameraView.viewExtentX) {
//         temp1 = mainMap->mapCameraView.viewExtentX - mainMap->mapCameraView.cameraTileX;    
//     } else {
//         temp1 = 0;
//     }

//     if (mainMap->mapCameraView.cameraTileZ < mainMap->mapCameraView.viewExtentZ) {
//         temp2 = mainMap->mapCameraView.viewExtentZ - mainMap->mapCameraView.cameraTileZ;
//     } else {    
//         temp2 = 0;
//     }

//     if ((mainMap->mapCameraView.cameraTileX + mainMap->mapCameraView.viewExtentX) >= mainMap->mapGrid.mapWidth) {
//         temp3 = mainMap->mapCameraView.viewExtentX + (mainMap->mapGrid.mapWidth - mainMap->mapCameraView.cameraTileX);
//     } else {
//         temp3 = (mainMap->mapCameraView.viewExtentX * 2) | 1;
//     } 

//     if ((mainMap->mapCameraView.cameraTileZ + mainMap->mapCameraView.viewExtentZ) >= mainMap->mapGrid.mapHeight) {
//         temp4 = mainMap->mapCameraView.viewExtentZ + (mainMap->mapGrid.mapHeight - mainMap->mapCameraView.cameraTileZ);
//     } else {
//         temp4 = (mainMap->mapCameraView.viewExtentZ * 2) | 1;
//     } 

//     for (i = temp2; i < temp4; i++) {
        
//         for (j = temp1; j < temp3; j++) {
//             mainMap->visibilityGrid[(mainMap->mapCameraView.cameraTileZ - mainMap->mapCameraView.viewExtentZ) + i][(mainMap->mapCameraView.cameraTileX - mainMap->mapCameraView.viewExtentX) + j] = D_80112D10[i][j];
//         } 
//     }
        
// }

u8 updateGridsWithMapAdditions(u16 mapIndex, u16 mapAdditionIndex, u8 xCoord, u8 zCoord, u16 overridePosition) {

    MainMap *mm = &mainMap[mapIndex];

    Swap16 swap;
    
    bool result = FALSE;
    
    u8 i, j;
    u8 height, width;
    u8 x, z;
    
    u16 tempIndex;
    u16 temp2;
    
    u8 *ptr;
    u8 *ptr2;

    if (mapIndex  == MAIN_MAP_INDEX) {

        if (mm->mapState.flags & MAP_ACTIVE) {

            ptr = getMapAdditionsMetadataPtrFromIndex(mapAdditionIndex, mm->mapAdditionsMetadataPtr);

            x = *ptr++;
            z = *ptr++;
            
            height = *ptr++;
            width = *ptr++;

            if (overridePosition) {
                x = xCoord;
                z = zCoord;
            }

            // append new tiles and/or update tile indices on grid 
            for (i = 0; i < width; i++) {

                for (j = 0; j < height; j++) {

                    swap.byte[0] = *ptr++;
                    swap.byte[1] = *ptr++;

                    tempIndex = (mm->mapGrid.mapWidth * (z + i)) + x + j;
                    
                    mm->mapGrid.gridToTileIndex[tempIndex] = swap.halfword;

                }
                
            }

            for (i = 0; i < width; i++) {

                for (j = 0; j < height; j++) {

                    swap.byte[0] = *ptr++;
                    
                    ptr2 = mm->gridToLevelInteractionIndex + 1;

                    tempIndex = (mm->mapGrid.mapWidth * (z + i)) + x + j;

                    ptr2[tempIndex] = swap.byte[0];

                }
                
            }
            
            result = TRUE;
            
        }
        
    }

    return result;
    
}

// takes in rotated entity coordinates and returns index for interactable object/exit from rodata array per level
u8 getLevelInteractionIndexFromPosition(u16 mapIndex, f32 x, f32 z) {
   
    MainMap *mm = &mainMap[mapIndex];

    Vec3f vec1;
    Vec3f vec2;
    u8 levelInteractionIndex = 0;
    u8* ptr;
    
    if (mapIndex == MAIN_MAP_INDEX) {
        
        if (mm->mapState.flags & MAP_ACTIVE) {
        
            vec2.x = (x + mm->mapState.mapOriginX) / mm->mapGrid.tileSizeX; 
            vec2.y = 0;
            vec2.z = (z + mm->mapState.mapOriginZ) / mm->mapGrid.tileSizeZ;

            vec1 = vec2;

            ptr = mm->gridToLevelInteractionIndex + 1; 

            levelInteractionIndex = (ptr + (mm->mapGrid.mapWidth * (u8)vec1.z))[(u8)vec1.x];
            
        }
        
    }

    return levelInteractionIndex;
    
}

// unused
// manually set level interaction index on grid
// bool setLevelInteractionIndexAtPosition(u16 mapIndex, u8 levelInteractionIndex, f32 x, f32 z) {

//     Vec3f vec1;
//     Vec3f vec2;

//     u8 *ptr;
    
//     bool result = FALSE;

//     if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

//         vec2.x = ((x + mainMap[mapIndex].mapState.mapOriginX) / mainMap[mapIndex].mapGrid.tileSizeX);
//         vec2.y = 0;
//         vec2.z = ((z + mainMap[mapIndex].mapState.mapOriginZ) / mainMap[mapIndex].mapGrid.tileSizeZ);

//         vec1 = vec2;

//         ptr = mainMap[mapIndex].gridToLevelInteractionIndex + 1;
        
//         (ptr + (mainMap[mapIndex].mapGrid.mapWidth * (u8)vec1.z))[(u8)vec1.x] = levelInteractionIndex;

//         result = TRUE;
        
//     }

//     return result;
    
// }

Vec3f convertWorldToTileCoordinates(u16 mapIndex, f32 x, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    Vec3f tileCoordinates;
    Vec3f cameraTiles;

    tileCoordinates.x = 0.0f;
    tileCoordinates.z = 0.0f;
    tileCoordinates.y = 65535.0f;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        cameraTiles.x = (x + mm->mapState.mapOriginX) / mm->mapGrid.tileSizeX;
        cameraTiles.y = 0;
        cameraTiles.z = (z + mm->mapState.mapOriginZ) / mm->mapGrid.tileSizeZ;

        tileCoordinates = cameraTiles; 

    }
 
    return tileCoordinates;

}

Vec3f getMapGroundObjectCoordinates(u16 mapIndex, f32 x, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    Vec3f vec;
    Vec3f vec2;

    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        vec2.x = (x + mm->mapState.mapOriginX) / mm->mapGrid.tileSizeX;
        vec2.y = 0;
        vec2.z = (z + mm->mapState.mapOriginZ) / mm->mapGrid.tileSizeZ;
        
        vec = vec2;
        
        if (mm->groundObjects.x < vec.x && mm->groundObjects.z < vec.z && vec.x < (mm->groundObjects.x + 0x14) && vec.z < (mm->groundObjects.z + 0x18)) {
            vec.x -= mm->groundObjects.x;
            vec.z -= mm->groundObjects.z;
        } else {
            vec.y = 65535.0f;
        }
    }

    return vec;
    
}

u16 getMapGroundObjectSpriteIndex(u16 mapIndex, f32 x, f32 z) {
    MainMap *mm = &mainMap[mapIndex];


    u16 result = 0;
    
    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE) {
        result = mm->groundObjects.gridToSpriteIndex[((u8)z * 20) + (u8)x];        
    }

    return result;
    
}

bool setMapGroundObjectSpriteIndexFromFloat(u16 mapIndex, u16 spriteIndex, f32 x, f32 z) {
    MainMap *mm = &mainMap[mapIndex];

    
    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE) {

        // FIXME: array indexing
        mm->groundObjects.gridToSpriteIndex[(u8)z * 20 + (u8)x] = spriteIndex;    
        result = TRUE;
        
    }

    return result;

}

bool checkMapRGBADone(u16 mapIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;
     
    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        result = (mm->mapState.flags >> 3) & 1;
    }

    return result;

}

void initializeMesh(MainMap* mainMap) {

    u16 i, j;
    
    u16 currentVtx;
    u16 triCount;

    u8* ptr;

    TileRenderingInfo tileRenderingInfo[32]; 

    currentVtx = 0;
    i = 0;
  
    if (mainMap->mapGrid.tileCount) {
        
        do {

            ptr = setTileVertexData(&mainMap->tiles[i], getTileVtxPtrFromCount(i, mainMap->mesh));

            j = 0;
            
            while (TRUE) {

                ptr = func_800374C0(&tileRenderingInfo[j], ptr);
    
                if (tileRenderingInfo[j].flags & 0x80) {
                    mainMap->tiles[i].textureIndex |= 0x80;
                }

                if (tileRenderingInfo[j++].flags & 0x10) {
                    break;
                } 

            } 

            mainMap->tiles[i].renderingCommandsOffset = currentVtx;

            // set coloring and triangles
            triCount = buildTileRenderingCommands(&mainMap->tileRenderingCommands[currentVtx], mainMap, tileRenderingInfo);

            currentVtx += triCount;
            mainMap->tiles[i].triCount = triCount;
            
            i++;
            
        } while (i < mainMap->mapGrid.tileCount);

    }  

} 

// implements a linked list for tile textures to grid positions to allow for batch rendering
// i.e., tiles are rendered by texture order, not by grid position or tile number
void setGridToTileTextureMappings(u16 mapIndex) {

    MainMap *mm = &mainMap[mapIndex];

    u8 i, j, k;
    u16 gridPosition;
    u16 tileIndex;
    u32 index;

    u32 temp;

    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {

        previousGridPositionForTileTexture[i] = 0xFFFF;
        mm->textureToFirstGrid[i] = 0xFFFF;
        
    }

    j = 0;
    k = 0;
    gridPosition = 0;
    
    for (j = 0; j < mm->mapGrid.mapHeight; j++) {

        for (k = 0; k < mm->mapGrid.mapWidth; k++) {

            tileIndex = getTileIndexFromGrid(mapIndex, k, j);
            
            if (tileIndex != 0xFFFF) {

                if (!(mm->tiles[tileIndex].textureIndex & 0x80)) {
                    index = MAX_TILE_TEXTURES;
                } else {
                    index = mm->tiles[tileIndex].textureIndex & 0x7F;
                }

                temp = index & 0xFF;

                if (previousGridPositionForTileTexture[temp] == 0xFFFF) {
                    mm->textureToFirstGrid[temp] = gridPosition;
                } else {
                    mm->nextGridPositionWithSharedTile[previousGridPositionForTileTexture[temp]] = gridPosition;
                }
                
                temp = index & 0xFF;

                previousGridPositionForTileTexture[temp] = gridPosition;
                
            }
            
            gridPosition++;
            
        }
        
    }

    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {
        
        if (previousGridPositionForTileTexture[i] != 0xFFFF) {
            mm->nextGridPositionWithSharedTile[previousGridPositionForTileTexture[i]] = 0xFFFF;
        } 
        
    }
    
}

void setGroundObjects(u16 mapIndex) {

    MainMap *mm = &mainMap[mapIndex];

    u16 tempArr[0x40];

    u16 j;
    u8 k, m;
    u16 l;
    u16 spriteIndex;
    u16 temp;
    s16 tileOffX, tileOffZ;

    for (j = 0; j < GROUND_OBJECT_GRID_SIZE; j++) {
        mm->groundObjects.previousGridToSpriteIndex[j] = 0;
        mm->groundObjects.nextGridToSpriteIndex[j] = 0;
    }

    for (k = 0; k < MAX_GROUND_OBJECTS; k++) {
        mm->groundObjects.spriteIndexToGrid[k] = 0xFFFF;
        tempArr[k] = 0xFFFF;
    }

    for (l = 0; l < GROUND_OBJECT_GRID_SIZE; l++) {

        spriteIndex = mm->groundObjects.gridToSpriteIndex[l];

        if (spriteIndex && spriteIndex != 0xFFFF) {

            if (mm->groundObjects.spriteIndexToGrid[spriteIndex] == 0xFFFF) {

                mm->groundObjects.spriteIndexToGrid[spriteIndex] = l;
                tempArr[spriteIndex] = l;
                mm->groundObjects.previousGridToSpriteIndex[l] = 0xFFFF;

            } else {

                temp = tempArr[spriteIndex];
                tempArr[spriteIndex] = l;
                mm->groundObjects.nextGridToSpriteIndex[temp] = l;
                mm->groundObjects.previousGridToSpriteIndex[l] = temp;

            }

        }

    }

    for (m = 0; m < MAX_GROUND_OBJECTS; m++) {

        if (tempArr[m] != 0xFFFF) {
            mm->groundObjects.nextGridToSpriteIndex[tempArr[m]] = 0xFFFF;
        }

    }

    if (!mm->groundObjects.y && (mm->mapState.flags & MAP_ACTIVE)) {

        tileOffX = (s16)((-(mm->mapGrid.mapWidth * mm->mapGrid.tileSizeX) / 2)
                 + (mm->mapGrid.tileSizeX * mm->groundObjects.x) - (mm->mapGrid.tileSizeX / 2));

        tileOffZ = (s16)((-(mm->mapGrid.mapHeight * mm->mapGrid.tileSizeZ) / 2)
                 + (mm->mapGrid.tileSizeZ * mm->groundObjects.z) - (mm->mapGrid.tileSizeZ / 2));
        
        for (l = 0; l < GROUND_OBJECT_GRID_SIZE; l++) {
        
            spriteIndex = mm->groundObjects.gridToSpriteIndex[l];
        
            if (spriteIndex && spriteIndex != 0xFFFF) {
                groundObjectTerrainHeightCache[l] = getTerrainHeightAtPosition(mapIndex,
                    tileOffX + (gridIndexToTileIndexX[l] * 32),
                    tileOffZ + (gridIndexToTileIndexZ[l] * 32));
            }
        
        }

    }

}

void setMapGrid(MapGrid* mapGrid, u8* data) {

    Swap16 swap;
    
    mapGrid->tileSizeX = data[4];
    mapGrid->tileSizeZ = data[5];
    mapGrid->mapWidth = data[6];
    mapGrid->mapHeight = data[7];

    swap.byte[1] = data[8];
    swap.byte[0] = data[9];
    
    mapGrid->unused = swap.halfword;

    swap.byte[1] = data[10];
    swap.byte[0] = data[11];
        
    mapGrid->tileCount = swap.halfword;

    // set ptr
    mapGrid->gridToTileIndex = data + 12;
    
}

// unused
// u8* func_80037350(TileRenderingInfo* tileRenderingInfo, u8* data) {

//     // arg1 = &*(arg1+4);
//     // skip header
//     data = &data[4];
    
//     tileRenderingInfo->data2[0] = *data++;
//     tileRenderingInfo->data2[1] = *data++;
//     tileRenderingInfo->data2[2] = *data++;
//     tileRenderingInfo->data2[3] = *data++;

//     return data;
    
// }

// unused or inline
// u8* func_80037388(TileRenderingInfo* tileRenderingInfo, u8* data, u8 arg2) {
    
//     Swap16 swap;

//     tileRenderingInfo->data1[0] = *data++;
//     tileRenderingInfo->data2[0] = *data++;
//     tileRenderingInfo->data3[0] = *data++;

//     swap.byte[1] = *data++;
//     swap.byte[0] = *data++;
    
//     tileRenderingInfo->triangle1Bitfield = swap.halfword;

//     if (arg2) {

//         swap.byte[1] = *data++;
//         swap.byte[0] = *data++;
        
//         tileRenderingInfo->triangle2Bitfield = swap.halfword;
        
//     }
    
//     return data;
    
// }

inline u8* func_80037400_US(TileRenderingInfo* tileRenderingInfo, u8* data, bool flag) {
    
    Swap16 swap;
    u8 i;
        
    for (i = 0; i < 3; i++) {
        tileRenderingInfo->data1[i] = *data++;
        tileRenderingInfo->data2[i] = *data++;
        tileRenderingInfo->data3[i] = *data++;
    }

    if (flag) {
        tileRenderingInfo->data1[3] = *data++;
        tileRenderingInfo->data2[3] = *data++;
        tileRenderingInfo->data3[3] = *data++;
    }
    
    swap.byte[1] = *data++;
    swap.byte[0] = *data++;

    tileRenderingInfo->triangle1Bitfield = swap.halfword;

    if (flag) {

        swap.byte[1] = *data++;
        swap.byte[0] = *data++;

        tileRenderingInfo->triangle2Bitfield = swap.halfword;
        
    }
    
    return data;
    
}

static inline u8* getTriangle2Bitfield(TileRenderingInfo* tileRenderingInfo, u8* data, u8 flag) {

    u16 temp;
    u8 temp1, temp2;
    
    if (flag) {

        temp1 = data[1];
        temp2 = data[0];

        temp = temp1 << 8 | temp2;

        tileRenderingInfo->triangle2Bitfield = temp;
        
        // skip end padding
        data += 2;
        
    }
    
    return data;
    
}

u8* func_800374C0(TileRenderingInfo* tileRenderingInfo, u8* data) {

    Swap16 swap;
    
    u8 i;
    u8 flags;
    
    tileRenderingInfo->flags = *data++;
    
    if (tileRenderingInfo->flags & 0x20) {
        tileRenderingInfo->unused1 = *data++;
        tileRenderingInfo->unused2 = *data++;
    }

    flags = tileRenderingInfo->flags;

    if (tileRenderingInfo->flags & 0x80) {

        data = func_80037400_US(tileRenderingInfo, data, flags & 0x40);
        
    } else {

        tileRenderingInfo->data1[0] = data[0];
        tileRenderingInfo->data2[0] = data[1];
        tileRenderingInfo->data3[0] = data[2];

        swap.byte[1] = data[3];
        swap.byte[0] = data[4];

        tileRenderingInfo->triangle1Bitfield = swap.halfword;
        
        data = getTriangle2Bitfield(tileRenderingInfo, data + 5, flags & 0x40);
                
    }

    return data;
    
}

u8* setTileVertexData(Tile* tile, u8* data) {

    u8 *ptr;
    
    tile->yOffset = data[4];
    tile->fallbackHeight = data[5];
    tile->textureIndex = data[6];
    tile->verticesPerTile = data[7];

    data += 8;
    ptr = data;
    
    tile->coordinates = ptr;
    
    return ptr + tile->verticesPerTile * 3; 
    
} 

u16* getTileVtxPtrFromCount(u16 count, void* vtxDataPtr) {

    u32* ptr = (u32*)vtxDataPtr;
    u32 offset = ptr[count];
    
    return (u16*)(vtxDataPtr + offset);

}

// alternate for reference
/*
s32 getTileVtxPtrFromCount(u16 arg0, s32 arg1) {
    return arg1 + *(s32*)(arg0*4 + arg1);
}
*/

// alternate
/*
u16* getTileVtxPtrFromCount(u16 arg0, void *arg1) {
    return (u16*)(arg1 + *(u32*)(arg1 + arg0*4));
}
*/

u32 setTileVertices(MainMap* mainMap, u16 tileIndex, f32 x, f32 y, f32 z) {

    u8 count = 0;
    u16 vtxNumber;
    s8* vtx;

    vtx = mainMap->tiles[tileIndex].coordinates;

    vtxNumber = mainMap->mapState.startingVertex + mainMap->mapState.renderedVertexCount; 
    
    if (mainMap->tiles[tileIndex].verticesPerTile) {
        
        do {
            
            tileVertices[gGraphicsBufferIndex][vtxNumber].v.ob[0] = *vtx + x;
            vtx++;
 
            tileVertices[gGraphicsBufferIndex][vtxNumber].v.ob[1] = *(u8*)vtx + y;
            vtx++;

            tileVertices[gGraphicsBufferIndex][vtxNumber].v.ob[2] = *vtx + z;
            vtx++;

            tileVertices[gGraphicsBufferIndex][vtxNumber].v.cn[0] = mainMap->mapGlobals.currentRGBA.r;
            tileVertices[gGraphicsBufferIndex][vtxNumber].v.cn[1] = mainMap->mapGlobals.currentRGBA.g;
            tileVertices[gGraphicsBufferIndex][vtxNumber].v.cn[2] = mainMap->mapGlobals.currentRGBA.b;
            tileVertices[gGraphicsBufferIndex][vtxNumber].v.cn[3] = mainMap->mapGlobals.currentRGBA.a;
            
            vtxNumber++;
            count++;
            
        } while (count < mainMap->tiles[tileIndex].verticesPerTile);

    }

    return count;
    
}

Gfx* prepareTileTextures(Gfx* dl, MainMap* mainMap, u8 textureIndex) {

    TileBitmap bitmap;

    setBitmapFormat((BitmapObject*)&bitmap, getTexturePtr(textureIndex, mainMap->tileTextures), getPalettePtrType1(textureIndex, mainMap->tilePalettes));

    gDPLoadTextureTile_4b(dl++, bitmap.timg, bitmap.fmt, bitmap.width, bitmap.height, 0, 0, bitmap.width - 1, bitmap.height - 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(dl++, 0, bitmap.pal);

    return dl++;

}

Gfx* renderTiles(Gfx* dl, MainMap* mainMap, u16 gridIndex, u8 textureIndex) {

    u16 tileIndex;

    do {

        if (checkTileVisible(mainMap, gridPositionToX[gridIndex], gridPositionToZ[gridIndex])) {

            mainMap->visibilityGrid[gridPositionToZ[gridIndex]][gridPositionToX[gridIndex]] = TRUE;

            // only load texture once for every tile that shares the texture
            if (textureIndex != MAX_TILE_TEXTURES) {
                dl = prepareTileTextures(dl, mainMap, textureIndex);
                textureIndex = MAX_TILE_TEXTURES;
            }

            tileIndex = swap16TileIndex((Swap16)mainMap->mapGrid.gridToTileIndex[gridIndex]);
            
            dl = appendTileToDL(dl, 
                    mainMap,
                    tileIndex, 
                    (gridPositionToX[gridIndex] - mainMap->mapCameraView.cameraTileX) * mainMap->mapGrid.tileSizeX,
                    mainMap->tiles[tileIndex].yOffset,
                    (gridPositionToZ[gridIndex] - mainMap->mapCameraView.cameraTileZ) * mainMap->mapGrid.tileSizeZ
                );
        
        } else {
            mainMap->visibilityGrid[gridPositionToZ[gridIndex]][gridPositionToX[gridIndex]] = FALSE;
        }

        // get next grid position that shares the tile
        gridIndex = mainMap->nextGridPositionWithSharedTile[gridIndex];
        
    } while (gridIndex != 0xFFFF);

    return dl;
    
}

inline Gfx* buildMapDisplayList(Gfx* dl, MainMap* mainMap, u16 startingVertex) {

    u8 i;
    u16 gridIndex;
    
    mainMap->mapState.renderedVertexCount = 0;
    mainMap->mapState.startingVertex = startingVertex;

    // gsDPSetCombineMode(G_CC_MODULATEIA, G_CC_MODULATEIA)
    *dl++ = D_8011ED68; 
    // gsDPSetRenderMode(G_RM_RA_ZB_OPA_SURF, G_RM_RA_ZB_OPA_SURF2)
    *dl++ = D_8011ED70;
    // gsDPSetTextureFilter(G_TF_BILERP)
    *dl++ = D_8011ED78; 

    // loop through all possible tile texture slots and for each iteration, process every tile that shares the texture of the given tile 
    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {
  
        gridIndex = mainMap->textureToFirstGrid[i];
        
        // if this texture is used
        if (gridIndex != 0xFFFF) {
            dl = renderTiles(dl, mainMap, gridIndex, i);
        }

    } 

    // gsSPEndDisplayList()
    *dl++ = D_8011ED80;

    mainMap->mapState.totalVertexCount = mainMap->mapState.renderedVertexCount;
    
    return dl;
    
} 

// setup modify vertex and triangle rendering commands to append to main display list
u16 buildTileRenderingCommands(Gfx* dl, MainMap* mainMap, TileRenderingInfo tileRenderingInfo[]) {
    
    u16 i = 0;
    u16 count = 0;
    
    u8 flags;
    
    do {

        // update texture coordinates for vertice
        if (tileRenderingInfo[i].flags & 0x80) {

            count++;

            // gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON)
            *dl++ = D_8011ED88;
            // gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA)
            *dl++ = D_8011ED90;
            
            gSPModifyVertex(dl++, tileRenderingInfo[i].data1[0], G_MWO_POINT_ST, (tileRenderingInfo[i].data2[0] << 0x16) | (tileRenderingInfo[i].data3[0] << 6));
            gSPModifyVertex(dl++, tileRenderingInfo[i].data1[1], G_MWO_POINT_ST, (tileRenderingInfo[i].data2[1] << 0x16) | (tileRenderingInfo[i].data3[1] << 6));
            gSPModifyVertex(dl++, tileRenderingInfo[i].data1[2], G_MWO_POINT_ST, (tileRenderingInfo[i].data2[2] << 0x16) | (tileRenderingInfo[i].data3[2] << 6));

            count += 4;
            
            // render quad with 2 triangles (add 4th vertex)
            if (tileRenderingInfo[i].flags & 0x40) {
                
                count++;

                gSPModifyVertex(dl++, tileRenderingInfo[i].data1[3], G_MWO_POINT_ST, (tileRenderingInfo[i].data2[3] << 0x16) | (tileRenderingInfo[i].data3[3] << 6));

            } 
        
        // render solid color for tile instead of using a texture
        } else {
            
            count += 3;
            
            // gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF)
            *dl++ = D_8011ED98;
            // gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0)
            *dl++ = D_8011EDA0;
    
            gDPSetPrimColor(dl++, 0, 0, tileRenderingInfo[i].data1[0], tileRenderingInfo[i].data2[0], tileRenderingInfo[i].data3[0], 255);
            
        } 
        
        if (tileRenderingInfo[i].flags & 0x40) {
            
            gSP2Triangles(dl++, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x7C00) >> 10, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x3E0) >> 5, 
                tileRenderingInfo[i].triangle1Bitfield & 0x1F, 
                (tileRenderingInfo[i].flags & 0xC) >> 2,  
                (tileRenderingInfo[i].triangle2Bitfield & 0x7C00) >> 10,
                (tileRenderingInfo[i].triangle2Bitfield & 0x3E0) >> 5,
                tileRenderingInfo[i].triangle2Bitfield & 0x1F,
                tileRenderingInfo[i].flags & 3);

        } else {
            
            gSP1Triangle(dl++, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x7C00) >> 10, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x3E0) >> 5, 
                tileRenderingInfo[i].triangle1Bitfield & 0x1F, 
                (tileRenderingInfo[i].flags & 0xC) >> 2);
                
        }

        count++;
        
        *dl++ = D_8011EDA8;

        count++;

    } while (!(tileRenderingInfo[i++].flags & 0x10));

    return count;
    
}

Gfx* appendTileToDL(Gfx* dl, MainMap* mainMap, u16 tileIndex, f32 x, f32 y, f32 z) {

    u16 i;
    
    u32 count;
    
    Gfx* triangles;

    count = setTileVertices(mainMap, tileIndex, x, y, z);

    gSPVertex(dl++, &tileVertices[gGraphicsBufferIndex][mainMap->mapState.startingVertex + mainMap->mapState.renderedVertexCount], mainMap->tiles[tileIndex].verticesPerTile, 0);
    
    mainMap->mapState.renderedVertexCount += count;

    // get and appends modify vertex and triangle commands
    triangles = &mainMap->tileRenderingCommands[mainMap->tiles[tileIndex].renderingCommandsOffset];
    
    for (i = 0; i < mainMap->tiles[tileIndex].triCount; i++) {
        *dl++ = *triangles++;
    }

    return dl++;
    
}

// empty function 
// void func_80038514(void) {}

void setCoreMapObjects(MainMap* mainMap) {

    u16 i, j;
    u8 temp;
    u16 count = 0;
    u8 *coreMapObjectDataPtr;
    
    count = 0;
    i = 0;
    
    // skip header
    mainMap->mapState.coreMapObjectsCount = *(mainMap->coreMapObjects + 4);
    
    while (i < mainMap->mapState.coreMapObjectsCount) {

        // skip header
        coreMapObjectDataPtr = mainMap->coreMapObjects + 4;
        coreMapObjectDataPtr = getCoreMapObjectPtrFromCount(i, coreMapObjectDataPtr);

        setCoreMapObjectsMetadata(&mainMap->coreMapObjectsMetadata[i], coreMapObjectDataPtr);

        mainMap->coreMapObjectsMetadata[i].unk_0 = count;
        j = 0;
        
        coreMapObjectDataPtr += 2;
        
        while (j < mainMap->coreMapObjectsMetadata[i].repeatObjectCount) {

            setCoreMapObject(&coreMapObjects[count], coreMapObjectDataPtr);
            
            coreMapObjectDataPtr += 7;
            count++;
            j++;

        }
        
        i++;
            
    }
    
}

void setCoreMapObject(CoreMapObject* coreMapObject, u8* data) {

    coreMapObject->flags = data[0];
    
    coreMapObject->coordinates.x = (s16)(data[1] | (data[2] << 8));
    coreMapObject->coordinates.y = (s16)(data[3] | (data[4] << 8));
    coreMapObject->coordinates.z = (s16)(data[5] | (data[6] << 8));

}

void setCoreMapObjectsMetadata(CoreMapObjectsMetadata* metadata, u8* data) {
    metadata->spriteIndex = data[0];
    metadata->repeatObjectCount = data[1];
}

u8* getCoreMapObjectPtrFromCount(u16 objectCount, u8* ptr) {

    CoreMapObjectsMetadata metadata;
    u16 i;
    u8 temp;

    ptr++;

    for (i = 0; i < objectCount; i++) {
        
        metadata.spriteIndex = ptr[0];
        temp = ptr[1];
        
        ptr += 2;
        ptr += (temp *  7);
        
        metadata.repeatObjectCount = temp;
   
    }

    return ptr;

}

void setTerrainQuad(TerrainQuad* quad, u8* quadPtr, u16 tileIndex) {

    u8* arr;

    // skip header
    arr = quadPtr + 4;

    arr += tileIndex * sizeof(TerrainQuad);

    quad->baseHeight = arr[0];

    quad->triangle1[0][0] = arr[1];
    quad->triangle1[0][1] = arr[2];
    quad->triangle1[0][2] = arr[3];
    
    quad->triangle1[1][0] = arr[4];
    quad->triangle1[1][1] = arr[5];
    quad->triangle1[1][2] = arr[6];
    
    quad->triangle1[2][0] = arr[7];
    quad->triangle1[2][1] = arr[8];
    quad->triangle1[2][2] = arr[9];

    quad->triangle2[0][0] = arr[10];
    quad->triangle2[0][1] = arr[11];
    quad->triangle2[0][2] = arr[12];
    
    quad->triangle2[1][0] = arr[13];
    quad->triangle2[1][1] = arr[14];
    quad->triangle2[1][2] = arr[15];
    
    quad->triangle2[2][0] = arr[16];
    quad->triangle2[2][1] = arr[17];
    quad->triangle2[2][2] = arr[18];
    
}

// inline or unused
// u32* func_800387E0(u16 arg0, u32* arg1) {
//     return (u8*)arg1 + arg1[arg0];
// }

// // inline or unused
// u32* func_800387F8(u16 arg0, u32* arg1) {
//     return (u8*)arg1 + arg1[arg0];
// }

bool updateGroundObjects(u16 mapIndex) {

    MainMap *mm = &mainMap[mapIndex];

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        
        if (!(mm->mapState.flags & MAP_GROUND_OBJECTS_LOADED)) {
            mm->mapState.flags |= MAP_GROUND_OBJECTS_LOADED;
            setGroundObjects(MAIN_MAP_INDEX);
            result = TRUE;
        }

    }

    return result;

}

bool resetGroundObjectsLoaded(u16 mapIndex) {

    MainMap *mm = &mainMap[mapIndex];

    bool result  = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        mm->mapState.flags &= ~MAP_GROUND_OBJECTS_LOADED;
        result = TRUE;
    }
    
    return result;
    
}

u8* getMapAdditionsMetadataPtrFromIndex(u16 mapAdditionIndex, u8 *ptr) {

    u16 i;
    u32 size;
    u32 temp;
    
    // skip header
    ptr += 6;

    i = 0;

    while (i < mapAdditionIndex) {
            
        ptr += 2;
    
        size = *ptr++;

        temp = *ptr++;
        temp *= size;

        ptr += (temp * 2);
        
        i++;

        ptr += temp;
            
    } 

    return ptr;
    
}

// alternate 
/*
u8* getMapAdditionsMetadataPtrFromIndex(u16 arg0, u8 *arg1) {
    
    u16 i;

    u32 temp1;
    u32 temp2;
    
    arg1 += 6;
    
    i = 0;
    
    if (arg0) {

        do {
            
            arg1 += 2;
            
            temp1 = *arg1;
            
            arg1++;
            
            temp2 = *arg1;
            temp2 = temp2 * temp1;

            arg1++;
            
            arg1 += temp2 * 2;
            arg1 += temp2;

            i++;
            
        } while (i < arg0);
    }
    
    return arg1;

}
*/

bool setMapAdditionSequenceStep(u16 mapIndex, u16 mapAdditionIndex, u16 arg2, u16 arg3, u16 arg4) {
    
    MainMap *mm = &mainMap[mapIndex];

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE) {

        if (mapAdditionIndex < 32 && !(mm->mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {

            if (arg2 < 16) {
                mm->mapAdditions[mapAdditionIndex].modificationSequence[arg2] = arg3;
                mm->mapAdditions[mapAdditionIndex].processingDelays[arg2] = arg4;
                result = TRUE;
            }

        }

    }
    
    return result;

}

bool activateMapAddition(u16 mapIndex, u16 mapAdditionIndex, bool loopFlag) {
    
    MainMap *mm = &mainMap[mapIndex];

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE && mapAdditionIndex < 32) {

        if (!(mm->mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {

            mm->mapAdditions[mapAdditionIndex].flags = MAP_ADDITION_ACTIVE;
            mm->mapAdditions[mapAdditionIndex].processingTimer = 0;
            mm->mapAdditions[mapAdditionIndex].currentStep = 0;

            result = TRUE;

            if (loopFlag) {
                mm->mapAdditions[mapAdditionIndex].flags = MAP_ADDITION_ACTIVE | MAP_ADDITION_LOOPING;
                // reset cache for overlay screens (toolbox, freezer, cabinet)
                mapControllers[MAIN_MAP_INDEX].flags &= ~MAP_CONTROLLER_DATA_CACHED;
            }

        }

    }

    return result;

}

// used by unused entity function
// bool initializeMapAdditionAtPosition(u16 mapIndex, u16 mapAdditionIndex, u8 x, u8 z) {

//     MainMap *mm = &mainMap[mapIndex];

//     bool result = FALSE;

//     if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE && mapAdditionIndex < 32) {

//         if (!(mm->mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {
            
//             mm->mapAdditions[mapAdditionIndex].flags = 0;
//             mm->mapAdditions[mapAdditionIndex].processingTimer = 0;
//             mm->mapAdditions[mapAdditionIndex].currentStep = 0;
//             mm->mapAdditions[mapAdditionIndex].x = x;
//             mm->mapAdditions[mapAdditionIndex].z = z;

//             mm->mapAdditions[mapAdditionIndex].flags |= (MAP_ADDITION_ACTIVE | 2);
            
//             result = TRUE;

//         }
        
//     }
    
//     return result;

// }

bool setStaticMapAddition(u16 mapIndex, u16 mapAdditionIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mm->mapState.flags & MAP_ACTIVE) {

        updateGridsWithMapAdditions(MAIN_MAP_INDEX, mm->mapAdditions[mapAdditionIndex].modificationSequence[0], mm->mapAdditions[mapAdditionIndex].x, mm->mapAdditions[mapAdditionIndex].z, 0);
        result = TRUE;

    }
    
    return result;
    
}

bool setMapAdditionIndexFromCoordinates(u16 mapIndex, u16 mapAdditionIndex, u8 x, u8 z) {
    MainMap *mm = &mainMap[mapIndex];

    
    bool result  = 0;

    if (mapIndex == MAIN_MAP_INDEX && (mm->mapState.flags & MAP_ACTIVE)) {
        updateGridsWithMapAdditions(MAIN_MAP_INDEX, mm->mapAdditions[mapAdditionIndex].modificationSequence[0], x , z, 2);
        result = TRUE;
    }
    
    return result;
    
}

static inline u8* getTexturePtrInline(u8 spriteIndex, u32* textureIndex) {
    return (u8*)textureIndex + textureIndex[spriteIndex];
}

static inline u8 *getPalettePtrTypeInline(u8 index, u32 *paletteIndex) {
    return (u8*)paletteIndex + paletteIndex[index];
}

void setupCoreMapObjectSprites(MainMap* mainMap) {
    
    Vec3f vec;
    Vec3f vec2;

    MainMap* mapPtr;
    
    f32 coordinateX, coordinateY, coordinateZ;
    f32 rotationX, rotationY, rotationZ;
    f32 scaleX, scaleY;
    f32 xPosition, yPosition, zPosition;
    f32 tileOffsetX, tileOffsetZ;
    f32 cameraWorldX, cameraWorldZ;
    f32 mapWorldCenterX, mapWorldCenterZ;

    u16 bitmapIndex;
    u16 spriteIndex;    
    u32* textureIndexPtr;
    u32* paletteIndexPtr;
    u8* texturePtr;
    u16* palettePtr;
    u8 total;

    u16 i, j, k;

    i = 0;

    while (i < mainMap->mapState.coreMapObjectsCount) {

        j = 0;
        k = mainMap->coreMapObjectsMetadata[i].unk_0;

        total = mainMap->coreMapObjectsMetadata[i].repeatObjectCount;  
        
        while (j < total) {

            coordinateX = coreMapObjects[k].coordinates.x;
            
            coordinateY = coreMapObjects[k].coordinates.y;
            yPosition = coordinateY;
        
            mapWorldCenterX = (mainMap->mapGrid.mapWidth * mainMap->mapGrid.tileSizeX) / 2;
            mapWorldCenterZ = (mainMap->mapGrid.mapHeight * mainMap->mapGrid.tileSizeZ) / 2;

            coordinateZ = coreMapObjects[k].coordinates.z;
            
            tileOffsetX = mainMap->mapGrid.tileSizeX / 2;
            tileOffsetZ = mainMap->mapGrid.tileSizeZ / 2;

            cameraWorldX = mainMap->mapCameraView.cameraTileX * mainMap->mapGrid.tileSizeX;
            cameraWorldZ = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;

            xPosition = (coordinateX + mapWorldCenterX) - tileOffsetX;
            zPosition = (coordinateZ + mapWorldCenterZ) - tileOffsetZ;
            
            xPosition -= cameraWorldX;
            zPosition -= cameraWorldZ;

            xPosition += mainMap->mapCameraView.viewOffset.x;
            yPosition += mainMap->mapCameraView.viewOffset.y;
            zPosition += mainMap->mapCameraView.viewOffset.z;

            vec2.x = ((coordinateX - tileOffsetX) + mainMap->mapState.mapOriginX) / mainMap->mapGrid.tileSizeX;
            vec2.y = 0;
            vec2.z = ((coordinateZ - tileOffsetZ) + mainMap->mapState.mapOriginZ) / mainMap->mapGrid.tileSizeZ;
            
            vec = vec2;

            if (mainMap->visibilityGrid[(u8)vec.z][(u8)vec.x]) {

                texturePtr = getTexturePtrInline(mainMap->coreMapObjectsMetadata[i].spriteIndex, mainMap->coreMapObjectsTextures);
                palettePtr = getPalettePtrTypeInline(mainMap->coreMapObjectsMetadata[i].spriteIndex, mainMap->coreMapObjectsPalettes);

                switch (coreMapObjects[k].flags & CORE_MAP_OBJECT_SPRITE_MODE_MASK) {

                    case 0:
                        scaleY = 1.0f;
                        scaleX = scaleY;
                        break;
                    
                    case 4:
                        scaleY = 2.0f;
                        scaleX = scaleY;
                        break;

                    case 8:
                        scaleY = 4.0f;
                        scaleX = scaleY;
                        break;

                    case 0xC:
                        scaleY = 8.0f;
                        scaleX = scaleY;
                        break;
                    
                }

                // for front-facing sprites (used with sprites rendered on walls, etc.)
                if (coreMapObjects[k].flags & CORE_MAP_OBJECT_APPLY_ROTATION) {

                    rotationX = mainMap->mapGlobals.rotation.x;
                    rotationY = mainMap->mapGlobals.rotation.y;
                    rotationZ = mainMap->mapGlobals.rotation.z;

                    switch (coreMapObjects[k].flags & CORE_MAP_OBJECT_ROTATION_MODE_MASK) {

                        case 0x70:
                            rotationY = (s32)(rotationY + 45.0f) % 360;
                            break;
                        case 0x10:
                            rotationY = (s32)(rotationY + 315.0f) % 360;
                            break;
                        case 0x20:
                            rotationY = (s32)(rotationY + 270.0f) % 360;
                            break;
                        case 0x30:
                            rotationY = (s32)(rotationY + 225.0f) % 360;
                            break;
                        case 0x40:
                            rotationY = (s32)(rotationY + 180.0f) % 360;
                            break;
                        case 0x50:
                            rotationY = (s32)(rotationY + 135.0f) % 360;
                            break;
                        case 0x60:
                            rotationY = (s32)(rotationY + 90.0f) % 360;
                            break;
                        case 0:
                            break;
                    
                    }
                
                // sprites with renders that are pre-rotated
                } else {
                    rotationX = 0.0f;
                    rotationY = 0.0f;
                    rotationZ = 0.0f;
                }

                bitmapIndex = setBitmap(texturePtr, palettePtr, (0x8 | SCENE_NODE_UPDATE_SCALE | SCENE_NODE_UPDATE_ROTATION));

                setBitmapViewSpacePosition(bitmapIndex, xPosition, yPosition, zPosition);
                setBitmapRotation(bitmapIndex, rotationX, rotationY, rotationZ);
                setBitmapScale(bitmapIndex, scaleX, scaleY, 1.0f);

                setBitmapTriangleWinding(bitmapIndex, 0);
                setBitmapAnchorAlignment(bitmapIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_NEGATIVE);
                setBitmapAxisMapping(bitmapIndex, 2);
                                        
                if (coreMapObjects[k].flags & CORE_MAP_OBJECT_ALPHA_BLEND) {
                    setBitmapBlendMode(bitmapIndex, SPRITE_BLEND_ALPHA_DECAL_NO_Z);
                } else {
                    setBitmapBlendMode(bitmapIndex, SPRITE_BLEND_ALPHA_DECAL);
                }

                setBitmapRGBA(bitmapIndex, mainMap->mapGlobals.currentRGBA.r, mainMap->mapGlobals.currentRGBA.g, mainMap->mapGlobals.currentRGBA.b, mainMap->mapGlobals.currentRGBA.a);
                setBitmapAnchor(bitmapIndex, 0, 0);
                
                bitmaps[bitmapIndex].flags |= BITMAP_USE_BILINEAR_FILTERING;
                    
            }
            
            j++;
            total = mainMap->coreMapObjectsMetadata[i].repeatObjectCount;  
            k++;
                
        } 

        i++;
        
    }
    
}

void setupMapObjectSprites(MainMap *mainMap) {
    
    u16 i;

    u8 flags;
    
    f32 xPosition, yPosition, zPosition;
    f32 tileOffsetX, tileOffsetZ;
    f32 cameraWorldX, cameraWorldZ;
    f32 mapWorldCenterX, mapWorldCenterZ;
    
    s32 screenWrapOffsetX, screenWrapOffsetZ;
    f32 tempF;
    
    for (i = 0; i < MAX_MAP_OBJECTS; i++) {

        flags = mainMap->mapObjects[i].flags; 
        
        if (flags & MAP_OBJECT_ACTIVE) {
            
            if (!(flags & MAP_OBJECT_ANIMATION_INITIALIZED)) {
                startSpriteAnimation(mainMap->mapObjects[i].spriteIndex, mainMap->mapObjects[i].animationIndex, mainMap->mapObjects[i].animationMode);
                mainMap->mapObjects[i].flags |= MAP_OBJECT_ANIMATION_INITIALIZED;
            }
             
            xPosition = mainMap->mapObjects[i].coordinates.x;
            zPosition = mainMap->mapObjects[i].coordinates.z;
             
            mapWorldCenterX = (mainMap->mapGrid.mapWidth * mainMap->mapGrid.tileSizeX) / 2;
            mapWorldCenterZ = (mainMap->mapGrid.mapHeight * mainMap->mapGrid.tileSizeZ) / 2;
            
            tileOffsetX = mainMap->mapGrid.tileSizeX / 2;
            tileOffsetZ = mainMap->mapGrid.tileSizeZ / 2;
            
            xPosition = (mainMap->mapObjects[i].coordinates.x + mapWorldCenterX) - tileOffsetX;
            yPosition = mainMap->mapObjects[i].coordinates.y;
            zPosition = (mainMap->mapObjects[i].coordinates.z + mapWorldCenterZ) - tileOffsetZ;
            
            cameraWorldX = mainMap->mapCameraView.cameraTileX * mainMap->mapGrid.tileSizeX;
            cameraWorldZ = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;
            
            xPosition -= cameraWorldX;
            zPosition -= cameraWorldZ;
            
            xPosition += mainMap->mapCameraView.viewOffset.x;
            zPosition += mainMap->mapCameraView.viewOffset.z;
            
            if (mainMap->mapObjects[i].flags & MAP_OBJECT_SCREEN_WRAP) {
    
                screenWrapOffsetX = (mainMap->mapCameraView.cameraTileX - (mainMap->mapGrid.mapWidth) / 2) * mainMap->mapGrid.tileSizeX;
                screenWrapOffsetZ = (mainMap->mapCameraView.cameraTileZ - (mainMap->mapGrid.mapHeight) / 2) * mainMap->mapGrid.tileSizeZ;
    
                if (screenWrapOffsetX >= 0) {
                    screenWrapOffsetX += ((mainMap->mapCameraView.viewExtentX * mainMap->mapGrid.tileSizeX) / 2); 
                } else {
                    screenWrapOffsetX -= ((mainMap->mapCameraView.viewExtentX * mainMap->mapGrid.tileSizeX) / 2); 
                }
    
                if (screenWrapOffsetZ >= 0) {
                    screenWrapOffsetZ += ((mainMap->mapCameraView.viewExtentZ * mainMap->mapGrid.tileSizeZ) / 2); 
                } else {
                    screenWrapOffsetZ -= ((mainMap->mapCameraView.viewExtentZ * mainMap->mapGrid.tileSizeZ) / 2); 
                }

                screenWrapOffsetX = (s32)((screenWrapOffsetX - xPosition) / 320) * 320;
                screenWrapOffsetZ = (s32)((screenWrapOffsetZ - zPosition) / 240) * 240;

                xPosition = (s32)xPosition + screenWrapOffsetX;
                yPosition = (s32)yPosition;
                zPosition = (s32)zPosition + screenWrapOffsetZ;

            }
        
            flags = mainMap->mapObjects[i].flags & 8;

            yPosition += mainMap->mapCameraView.viewOffset.y;
            
            if (flags) {
                
                if (globalBobbingFrameCounter < 24) {
                    globalBobbingYOffset++;
                } else {
                    globalBobbingYOffset--;
                }
                
                globalBobbingFrameCounter++;
                
                if (globalBobbingFrameCounter == 48) {
                    globalBobbingFrameCounter = 0;
                }
                
                yPosition += globalBobbingYOffset / 2;
            
            }
            
            setSpriteViewSpacePosition(mainMap->mapObjects[i].spriteIndex, xPosition, yPosition, zPosition);
            
            if (mainMap->mapObjects[i].unk_10 != 0xFF) {
                setSpriteRotation(mainMap->mapObjects[i].spriteIndex, mainMap->mapGlobals.rotation.x, mainMap->mapGlobals.rotation.y + mainMap->mapObjects[i].unk_10, mainMap->mapGlobals.rotation.z);
            }
            
            setSpriteColor(mainMap->mapObjects[i].spriteIndex, mainMap->mapGlobals.currentRGBA.r, mainMap->mapGlobals.currentRGBA.g, mainMap->mapGlobals.currentRGBA.b, mainMap->mapGlobals.currentRGBA.a);
            setBilinearFiltering(mainMap->mapObjects[i].spriteIndex, TRUE);
        
        }
    
    }
    
}

void setupWeatherSprites(MainMap* mainMap) {

    u16 i;

    s16 temp1;
    s32 temp2;
    s16 temp3;
    s32 temp4;
    
    f32 xPosition, yPosition, zPosition;
    f32 cameraWorldX, cameraWorldZ;
    f32 tileCenterOffsetX, tileCenterOffsetZ;
    f32 spriteWorldX, spriteWorldZ;
    f32 mapWorldCenterX, mapWorldCenterZ;
    f32 tileOffsetX, tileOffsetZ; 
    
    for (i = 0; i < MAX_WEATHER_SPRITES; i++) {

        if (mainMap->weatherSprites[i].flags & MAP_WEATHER_SPRITE_ACTIVE) {

            if (getSpriteAnimationStateChangedFlag(mainMap->weatherSprites[i].spriteIndex) || !(mainMap->weatherSprites[i].flags & MAP_WEATHER_SPRITE_ANIMATION_STARTED)) {
                
                resetAnimationState(mainMap->weatherSprites[i].spriteIndex);

                if (!(getRandomNumberInRange(0, 4))) {
                
                    globalSprites[mainMap->weatherSprites[i].spriteIndex].stateFlags &= ~SPRITE_ANIMATION_CYCLE_ENDED;
                    startSpriteAnimation(mainMap->weatherSprites[i].spriteIndex, mainMap->weatherSprites[i].animationIndex, 0xFE);
                    
                    mainMap->weatherSprites[i].flags |= MAP_WEATHER_SPRITE_ANIMATION_STARTED;
                    
                    temp1 = getRandomNumberInRange(0, 320);
                    temp2 = (((mainMap->mapCameraView.cameraTileX - (mainMap->mapGrid.mapWidth / 2)) * mainMap->mapGrid.tileSizeX)) - 160;

                    mainMap->weatherSprites[i].coordinates.x = temp1 + temp2;
                        
                    mainMap->weatherSprites[i].coordinates.y = 0;
                    
                    temp3 = getRandomNumberInRange(0, 240);
                    temp4 = (((mainMap->mapCameraView.cameraTileZ - (mainMap->mapGrid.mapHeight / 2)) * mainMap->mapGrid.tileSizeZ)) - 120;
                    
                    mainMap->weatherSprites[i].coordinates.z = temp3 + temp4;
                    
                }
            
            }

            mapWorldCenterX = (mainMap->mapGrid.mapWidth * mainMap->mapGrid.tileSizeX) / 2;
            mapWorldCenterZ = (mainMap->mapGrid.mapHeight * mainMap->mapGrid.tileSizeZ) / 2;

            tileOffsetX = mainMap->mapGrid.tileSizeX / 2;
            tileOffsetZ = mainMap->mapGrid.tileSizeZ / 2;

            cameraWorldX = mainMap->mapCameraView.cameraTileX * mainMap->mapGrid.tileSizeX;
            cameraWorldZ = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;

            spriteWorldX = mainMap->weatherSprites[i].coordinates.x;
            spriteWorldZ = mainMap->weatherSprites[i].coordinates.z;

            xPosition = spriteWorldX + mapWorldCenterX - tileOffsetX;
            zPosition = spriteWorldZ + mapWorldCenterZ - tileOffsetZ;
            
            xPosition -= cameraWorldX;
            zPosition -= cameraWorldZ;
            
            xPosition += mainMap->mapCameraView.viewOffset.x;
            zPosition += mainMap->mapCameraView.viewOffset.z;

            yPosition = mainMap->weatherSprites[i].coordinates.y;
            
            if (globalSprites[mainMap->weatherSprites[i].spriteIndex].renderingFlags & SPRITE_RENDERING_REVERSE_WINDING) {
                yPosition -= mainMap->mapCameraView.viewOffset.y;
            } else {
                yPosition += mainMap->mapCameraView.viewOffset.y;
            }

            setSpriteViewSpacePosition(mainMap->weatherSprites[i].spriteIndex,
                xPosition, yPosition, zPosition);

            setSpriteColor(mainMap->weatherSprites[i].spriteIndex, 
                   mainMap->mapGlobals.currentRGBA.r, 
                   mainMap->mapGlobals.currentRGBA.g, 
                   mainMap->mapGlobals.currentRGBA.b, 
                   mainMap->mapGlobals.currentRGBA.a);
            
            setBilinearFiltering(mainMap->weatherSprites[i].spriteIndex, TRUE);
                
        }
        
    }
    
}

void processMapSceneNode(u16 mapIndex, Gfx* dl) {
    MainMap *mm = &mainMap[mapIndex];


    u16 temp = addSceneNode(dl, (0x8 | SCENE_NODE_UPDATE_ROTATION));
    
    addSceneNodePosition(temp, mm->mapGlobals.translation.x + mm->mapCameraView.viewOffset.x, 
        mm->mapGlobals.translation.y + mm->mapCameraView.viewOffset.y, 
        mm->mapGlobals.translation.z + mm->mapCameraView.viewOffset.z);

    addSceneNodeScaling(temp, mm->mapGlobals.scale.x, mm->mapGlobals.scale.y, mm->mapGlobals.scale.z);
    
    addSceneNodeRotation(temp, mm->mapGlobals.rotation.x, mm->mapGlobals.rotation.y, mm->mapGlobals.rotation.z);

}

void processMapAdditions(u16 mapIndex) {
    MainMap *mm = &mainMap[mapIndex];


    bool mapAdditionAdded = FALSE;
    bool done = FALSE;
    u16 i = 0;

    do {

        if ((mm->mapAdditions[i].flags & MAP_ADDITION_ACTIVE) && !done) {
        
            do {

                if (mm->mapAdditions[i].processingTimer == 0) { 

                    if (mm->mapAdditions[i].modificationSequence[mm->mapAdditions[i].currentStep] != 0xFFFF) {
 
                        updateGridsWithMapAdditions(mapIndex, mm->mapAdditions[i].modificationSequence[mm->mapAdditions[i].currentStep], mm->mapAdditions[i].x, mm->mapAdditions[i].z, mm->mapAdditions[i].flags & MAP_ADDITION_OVERRIDE_POSITION);
                        mapAdditionAdded = TRUE;
                        
                    } else {
                        
                        if (mm->mapAdditions[i].flags & MAP_ADDITION_LOOPING) {
                            
                            mm->mapAdditions[i].processingTimer = 0;
                            mm->mapAdditions[i].currentStep = 0;
                            
                            updateGridsWithMapAdditions(mapIndex, mm->mapAdditions[i].modificationSequence[mm->mapAdditions[i].currentStep], mm->mapAdditions[i].x, mm->mapAdditions[i].z, mm->mapAdditions[i].flags & MAP_ADDITION_OVERRIDE_POSITION);
                            mapAdditionAdded = TRUE;
                            
                        } else {
                            mm->mapAdditions[i].flags &= ~MAP_ADDITION_ACTIVE;
                        }

                    }
                }
                
                if (mm->mapAdditions[i].processingTimer >= mm->mapAdditions[i].processingDelays[mm->mapAdditions[i].currentStep]) {

                    mm->mapAdditions[i].currentStep++;
                    
                    if (mm->mapAdditions[i].currentStep == 16) {
                        mm->mapAdditions[i].flags &= ~MAP_ADDITION_ACTIVE;
                        done = TRUE;
                    } 

                    mm->mapAdditions[i].processingTimer = 0;
                     
                } else {
                    mm->mapAdditions[i].processingTimer++;
                    done = TRUE;
                    
                }
                
            } while (!done);
            
        }

        i++;
            
    } while (i < MAX_MAP_ADDITIONS);

    if (mapAdditionAdded) {
        setGridToTileTextureMappings(MAIN_MAP_INDEX);
    }
    
}

static inline u8 updateMapRGBA(u16 i) {

    u8 count = 0;
    
    if (mainMap[i].mapGlobals.currentRGBA.r < mainMap[i].mapGlobals.targetRGBA.r) {
                
        mainMap[i].mapGlobals.currentRGBA.r += mainMap[i].mapGlobals.deltaRGBA.r; 
        
        if (mainMap[i].mapGlobals.targetRGBA.r <= mainMap[i].mapGlobals.currentRGBA.r) {
            mainMap[i].mapGlobals.currentRGBA.r = mainMap[i].mapGlobals.targetRGBA.r;
        } else {
            count = 1;
        } 
    }

    if (mainMap[i].mapGlobals.currentRGBA.r > mainMap[i].mapGlobals.targetRGBA.r) {
        
        mainMap[i].mapGlobals.currentRGBA.r -= mainMap[i].mapGlobals.deltaRGBA.r;

        if (mainMap[i].mapGlobals.currentRGBA.r <= mainMap[i].mapGlobals.targetRGBA.r) {
            mainMap[i].mapGlobals.currentRGBA.r = mainMap[i].mapGlobals.targetRGBA.r;
        } else {
            count += 1;
        } 
        
    }

    if (mainMap[i].mapGlobals.currentRGBA.g < mainMap[i].mapGlobals.targetRGBA.g) {
        
        mainMap[i].mapGlobals.currentRGBA.g += mainMap[i].mapGlobals.deltaRGBA.g; 
        
        if (mainMap[i].mapGlobals.targetRGBA.g <= mainMap[i].mapGlobals.currentRGBA.g) {
            mainMap[i].mapGlobals.currentRGBA.g = mainMap[i].mapGlobals.targetRGBA.g;
        } else {
            count += 1;
        } 
    }

    if (mainMap[i].mapGlobals.currentRGBA.g > mainMap[i].mapGlobals.targetRGBA.g) {
        
        mainMap[i].mapGlobals.currentRGBA.g -= mainMap[i].mapGlobals.deltaRGBA.g;

        if (mainMap[i].mapGlobals.currentRGBA.g <= mainMap[i].mapGlobals.targetRGBA.g) {
            mainMap[i].mapGlobals.currentRGBA.g = mainMap[i].mapGlobals.targetRGBA.g;
        } else {
            count += 1;
        } 
        
    }

    if (mainMap[i].mapGlobals.currentRGBA.b < mainMap[i].mapGlobals.targetRGBA.b) {
        
        mainMap[i].mapGlobals.currentRGBA.b += mainMap[i].mapGlobals.deltaRGBA.b; 
        
        if (mainMap[i].mapGlobals.targetRGBA.b <= mainMap[i].mapGlobals.currentRGBA.b) {
            mainMap[i].mapGlobals.currentRGBA.b = mainMap[i].mapGlobals.targetRGBA.b;
        } else {
            count += 1;
        } 
    }

    if (mainMap[i].mapGlobals.currentRGBA.b > mainMap[i].mapGlobals.targetRGBA.b) {
        
        mainMap[i].mapGlobals.currentRGBA.b -= mainMap[i].mapGlobals.deltaRGBA.b;

        if (mainMap[i].mapGlobals.currentRGBA.b <= mainMap[i].mapGlobals.targetRGBA.b) {
            mainMap[i].mapGlobals.currentRGBA.b = mainMap[i].mapGlobals.targetRGBA.b;
        } else {
            count += 1;
        } 
        
    }

    if (mainMap[i].mapGlobals.currentRGBA.a < mainMap[i].mapGlobals.targetRGBA.a) {
        
        mainMap[i].mapGlobals.currentRGBA.a += mainMap[i].mapGlobals.deltaRGBA.a; 
        
        if (mainMap[i].mapGlobals.targetRGBA.a <= mainMap[i].mapGlobals.currentRGBA.a) {
            mainMap[i].mapGlobals.currentRGBA.a = mainMap[i].mapGlobals.targetRGBA.a;
        } else {
            count += 1;
        } 
    }

    if (mainMap[i].mapGlobals.currentRGBA.a > mainMap[i].mapGlobals.targetRGBA.a) {
        
        mainMap[i].mapGlobals.currentRGBA.a -= mainMap[i].mapGlobals.deltaRGBA.a;

        if (mainMap[i].mapGlobals.currentRGBA.a <= mainMap[i].mapGlobals.targetRGBA.a) {
            mainMap[i].mapGlobals.currentRGBA.a = mainMap[i].mapGlobals.targetRGBA.a;
        } else {
            count += 1;
        } 
        
    }

    return count;
    
}

static inline void handleRotation(u16 i) {
    
    mainMap[i].mapCameraView.rotation.x = 0.0f;
    mainMap[i].mapCameraView.rotation.y = 360.0f - currentWorldRotationAngles.y;
    mainMap[i].mapCameraView.rotation.z = 0.0f;

    if (mainMap[i].mapCameraView.rotation.y < 0.0f) {
        mainMap[i].mapCameraView.rotation.y += 360.0f;
    }

    if (mainMap[i].mapCameraView.rotation.y >= 360.0f) {
        mainMap[i].mapCameraView.rotation.y -= 360.0f;
    }
    
}

void updateMapGraphics(void) {

    u16 startingCount = 0;
    u16 i;
    
    Gfx *dl = mapDisplayList[gGraphicsBufferIndex];
    Gfx *dlStartingPosition;
    
    for (i = 0; i < MAX_MAPS; i++) {

        if ((mainMap[i].mapState.flags & MAP_ACTIVE) && (mainMap[i].mapState.flags & MAP_GROUND_OBJECTS_LOADED)) {
            
            // map additions
            processMapAdditions(i);

            if (updateMapRGBA(i) == 0) {
                mainMap[i].mapState.flags |= MAP_RGBA_FINISHED;
            } else {
                mainMap[i].mapState.flags &= ~MAP_RGBA_FINISHED;
            }

            if (mainMap[i].mapGlobals.rotation.x < 0) {
                mainMap[i].mapGlobals.rotation.x += 360.0f;
            }

            if (mainMap[i].mapGlobals.rotation.x >= 360.0f) {
                mainMap[i].mapGlobals.rotation.x -= 360.0f;
            }
            
            if (mainMap[i].mapGlobals.rotation.y < 0) {
                mainMap[i].mapGlobals.rotation.y += 360.0f;
            }

            if (mainMap[i].mapGlobals.rotation.y >= 360.0f) {
                mainMap[i].mapGlobals.rotation.y -= 360.0f;
            }

            if (mainMap[i].mapGlobals.rotation.z < 0) {
                mainMap[i].mapGlobals.rotation.z += 360.0f;
            }

            if (mainMap[i].mapGlobals.rotation.z >= 360.0f) {
                mainMap[i].mapGlobals.rotation.z -= 360.0f;
            }

            handleRotation(i);
            
            dlStartingPosition = dl;
            
            // tiles
            dl = buildMapDisplayList(dlStartingPosition, &mainMap[i], startingCount);
            
            // these sprites are rendered via display lists in sprite.c
            setupCoreMapObjectSprites(&mainMap[i]);
            setupMapObjectSprites(&mainMap[i]);
            setupWeatherSprites(&mainMap[i]);
            
            processMapSceneNode(i, dlStartingPosition);

            renderGroundObjects(&mainMap[i]);

            startingCount += mainMap[i].mapState.totalVertexCount;

        }
        
    }

#ifdef DEBUG
    if (dl - mapDisplayList[gGraphicsBufferIndex] >= 0x1B00) {
        __assert("EX", "s:/system/map.c", 3912);
    }
#endif

}

inline Gfx* prepareGroundObjectBitmap(Gfx* dl, GroundObjectBitmap* sprite) {
    
    // gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA)
    *dl++ = D_8011ED90;
    // gsDPSetRenderMode(G_RM_TEX_EDGE, G_RM_TEX_EDGE2)
    *dl++ = D_8011EDC8;
    // gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON)
    *dl++ = D_8011EDD0;
    // gsDPSetTextureFilter(G_TF_BILERP)
    *dl++ = D_8011ED78;

    return loadBitmapTexture(dl++, (BitmapObject*)sprite, 0, sprite->height);
    
}

Gfx* renderGroundObject(Gfx* dl, MainMap* map, GroundObjectBitmap* bitmap, u16 vtxIndex) {

    setupBitmapVertices(&groundObjectVertices[gGraphicsBufferIndex][vtxIndex], 
        bitmap->width, 
        bitmap->height,
        bitmap->height, 
        0, 
        0,
        0, 
        0, 
        0, 
        (BITMAP_ANCHOR_H(SPRITE_ANCHOR_CENTER) | BITMAP_ANCHOR_V(SPRITE_ANCHOR_CENTER) | BITMAP_AXIS(SPRITE_BILLBOARD_XY)),
        map->mapGlobals.currentRGBA.r, 
        map->mapGlobals.currentRGBA.g, 
        map->mapGlobals.currentRGBA.b,
        map->mapGlobals.currentRGBA.a);
 
    gSPVertex(dl++, &groundObjectVertices[gGraphicsBufferIndex][vtxIndex][0], 4, 0);

    // gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0)
    *dl++ = D_8011EDD8;
    // gsDPPipeSync()
    *dl++ = D_8011EDA8;
    // gsSPEndDisplayList()
    *dl++ = D_8011ED80;
    
    return dl++;
    
}

Vec3f getGroundObjectWorldPosition(u16 mapIndex, u8 x, u8 z) {

    MainMap *mm = &mainMap[mapIndex];

    Vec3f vec;

    f32 temp1;
    f32 temp2;

    // these two statements have to be on the same line to match lmao (otherwise compiler inserts a nop)
    temp1 = mm->mapGrid.tileSizeX; vec.x = ((x *  temp1) - mm->mapState.mapOriginX) + (mm->mapGrid.tileSizeX / 2);

    temp2 = mm->mapGrid.tileSizeZ; vec.z = ((z * temp2) - mm->mapState.mapOriginZ) + (mm->mapGrid.tileSizeZ / 2);
    
    vec.y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, vec.x, vec.z);
    
    if (x < mm->groundObjects.x || z < mm->groundObjects.z || x >= mm->groundObjects.x + 20 || z >= mm->groundObjects.z + 24) {
        vec.y = 65535.0f;
    }
    
    return vec;
    
}

inline void addGroundObjectToSceneGraph(MainMap* map, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, Gfx* dl) {

    Vec3f vec;
    
    f32 x = (arg1 + map->mapState.mapOriginX + map->mapCameraView.viewOffset.x) - arg4;
    f32 y = arg2 + map->mapCameraView.viewOffset.y;
    f32 z = (arg3 + map->mapState.mapOriginZ + map->mapCameraView.viewOffset.z) - arg5;

    addSceneNodePosition(addSceneNode(dl, 8), x, y, z);

}

void renderGroundObjects(MainMap* mainMap) {

    Gfx* dl;
    Gfx* startingPositionDl;

    u16 i;
    u16 count;
    u16 gridIndex;

    s16 temp1;
    s16 temp2;

    f32 f1, f2, f3, terrainHeight, f5;
    
    f1 = mainMap->mapCameraView.cameraTileX * mainMap->mapGrid.tileSizeX;
    f2 = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;

    temp1 = mainMap->mapGrid.tileSizeX;
    temp1 = (-(mainMap->mapGrid.mapWidth * mainMap->mapGrid.tileSizeX) / 2) 
         + (temp1 * mainMap->groundObjects.x) - (mainMap->mapGrid.tileSizeX / 2);

    temp2 = mainMap->mapGrid.tileSizeZ;
    temp2 = ((-(mainMap->mapGrid.mapHeight * mainMap->mapGrid.tileSizeZ) / 2) 
         + (temp2 * mainMap->groundObjects.z)) - (mainMap->mapGrid.tileSizeZ / 2);

    count = 0;
    
    dl = groundObjectBitmapsDisplayList[gGraphicsBufferIndex];

     if (mainMap->groundObjects.y) {

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {

             if (mainMap->groundObjects.spriteIndexToGrid[i] != 0xFFFF) {

                 startingPositionDl = dl;
                 
                 dl = prepareGroundObjectBitmap(dl, &mainMap->groundObjectBitmaps[i]);

                 gridIndex = mainMap->groundObjects.spriteIndexToGrid[i];

                 do {

                     if (mainMap->visibilityGrid[gridIndexToTileIndexZ[gridIndex] + mainMap->groundObjects.z][gridIndexToTileIndexX[gridIndex] + mainMap->groundObjects.x]) {

                         dl = renderGroundObject(dl, mainMap, &mainMap->groundObjectBitmaps[i], count);

                         addGroundObjectToSceneGraph(mainMap, 
                            temp1 + (gridIndexToTileIndexX[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.x, 
                            mainMap->groundObjects.y + mainMap->groundObjectBitmaps[i].coordinates.y, 
                            temp2 + (gridIndexToTileIndexZ[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.z, 
                            f1, f2, startingPositionDl);
                         
                         count++;

                         startingPositionDl = dl;
                         
                     }
                     
                     gridIndex = mainMap->groundObjects.nextGridToSpriteIndex[gridIndex];
                     
                 } while (gridIndex != 0xFFFF);
 
             }
            
        }
            
    } else {

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {

             if (mainMap->groundObjects.spriteIndexToGrid[i] != 0xFFFF) {

                 startingPositionDl = dl;
                 
                dl = prepareGroundObjectBitmap(dl, &mainMap->groundObjectBitmaps[i]);
                
                gridIndex = mainMap->groundObjects.spriteIndexToGrid[i];

                do {

                    if (mainMap->visibilityGrid[gridIndexToTileIndexZ[gridIndex] + mainMap->groundObjects.z][gridIndexToTileIndexX[gridIndex] + mainMap->groundObjects.x]) {
                    
                        dl = renderGroundObject(dl, mainMap, &mainMap->groundObjectBitmaps[i], count);

                        f3 = temp1 + (gridIndexToTileIndexX[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.x;
                        f5 = temp2 + (gridIndexToTileIndexZ[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.z - 4.0f;

                        addGroundObjectToSceneGraph(mainMap,
                            f3,
                            groundObjectTerrainHeightCache[gridIndex],
                            f5,
                            f1, f2, startingPositionDl);
                        
                         count++;

                         startingPositionDl = dl;
                        
                    }
                    
                    gridIndex = mainMap->groundObjects.nextGridToSpriteIndex[gridIndex];
                    
                } while (gridIndex != 0xFFFF);

             }

        }
        
    }
    
#ifdef DEBUG
    if (dl - groundObjectBitmapsDisplayList[gGraphicsBufferIndex] >= 0x1000) {
        __assert("EX", "s:/system/map.c", 4221);
    }
#endif
    
}

static const Gfx D_8011ED68 = gsDPSetCombineMode(G_CC_MODULATEIA, G_CC_MODULATEIA);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED68);

static const Gfx D_8011ED70 = gsDPSetRenderMode(G_RM_RA_ZB_OPA_SURF, G_RM_RA_ZB_OPA_SURF2);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED70);

static const Gfx D_8011ED78 = gsDPSetTextureFilter(G_TF_BILERP);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED78);

static const Gfx D_8011ED80 = gsSPEndDisplayList();

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED80);

static const Gfx D_8011ED88 = gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED88);

static const Gfx D_8011ED90 = gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED90);

static const Gfx D_8011ED98 = gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011ED98);

static const Gfx D_8011EDA0 = gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDA0);

static const Gfx D_8011EDA8 = gsDPPipeSync();

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDB0);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDB4);

static const Gfx D_8011EDC8 = gsDPSetRenderMode(G_RM_TEX_EDGE, G_RM_TEX_EDGE2);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDC8);

static const Gfx D_8011EDD0 = gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDD0);

static const Gfx D_8011EDD8 = gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0);

//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDD8);