#include "common.h"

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
bool checkTileVisible(MainMap *map, u8 x, u8 z);       
bool updateGridsWithMapAdditions(u16, u16, u8, u8, u16);       
Vec3f getMapGroundObjectCoordinates(u16, f32, f32);                  
inline u16 getTileIndexFromGrid(u16 mapIndex, u8 x, u8 z);
Gfx* prepareTileTextures(Gfx* dl, MainMap* map, u8 textureIndex);
u16 getMapGroundObjectSpriteIndex(u16, f32, f32);  
void initializeMesh(MainMap*); 
void setGridToTileTextureMappings(u16 mapIndex);
void setMapGrid(MapGrid*, u8*);                 
u8* setTileRenderingInfo(TileRenderingInfo*, u8*);
u8* setTileVertexData(Tile* vtx, u8* data);    
u16* getTileVtxPtrFromCount(u16 count, void *vtxDataPtr);
u32 setTileVertices(MainMap*, u16, f32, f32, f32);
Gfx* renderTiles(Gfx*, MainMap*, u16, u8);
u16 buildTileRenderingCommands(Gfx*, MainMap*, TileRenderingInfo[]);  
Gfx* appendTileToDL(Gfx* dl, MainMap* mainMap, u16 tileIndex, f32 x, f32 y, f32 z);
void setCoreMapObjects(MainMap*);  
void setCoreMapObject(CoreMapObject* coreMapObject, u8* data);                        
void setCoreMapObjectsMetadata(CoreMapObjectsMetadata* metadata, u8* data); 
u8* getCoreMapObjectPtrFromCount(u16 objectCount, u8* ptr);     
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

CoreMapObject coreMapObjects[MAX_CORE_MAP_OBJECTS];

u8 globalBobbingYOffset;
u8 globalBobbingFrameCounter;

u8 gridPositionToX[MAX_MAP_WIDTH * MAX_MAP_HEIGHT];
u8 gridPositionToZ[MAX_MAP_WIDTH * MAX_MAP_HEIGHT];

Gfx mapDisplayList[2][6912] __attribute__((aligned(16)));
Vtx tileVertices[2][2560];

Vtx groundObjectVertices[2][320][4];
Gfx groundObjectBitmapsDisplayList[2][4096] __attribute__((aligned(16)));

// FIXME: fake volatile?
volatile u16 previousGridPositionForTileTexture[MAX_TILE_TEXTURES];

// data 

// unreferenced; same format as visibilityMask27, so probably also visibility grids
u8 D_80112A80[17][17] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
};

u8 D_80112BA4[19][19] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
};

// unused visibility grid values
u8 visibilityMask27[27][27] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01 },
    { 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00 },
    { 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
};

u8 gridIndexToTileIndexX[GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT] = {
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

u8 gridIndexToTileIndexZ[GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT] = {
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

static inline u16 swap16TileIndex(Swap16 halfword) {

    Swap16 swap; 
    
    swap.byte[1] = halfword.byte[0];
    swap.byte[0] = halfword.byte[1];

    swap.halfword -= 1;
    
    return swap.halfword; 

}

//INCLUDE_ASM("asm/nonmatchings/system/map", initializeMap);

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
            mainMap[i].tiles[j].renderingCommandCount = 0;
            mainMap[i].tiles[j].yOffset = 0;
            mainMap[i].tiles[j].fallbackHeight = 0;
            mainMap[i].tiles[j].textureIndex = 0;
            mainMap[i].tiles[j].verticesPerTile = 0;
        }
    
    }

} 

//INCLUDE_ASM("asm/nonmatchings/system/map", setupMap);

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

    bool result;

    u16 i, j, k;

    u8 centerTileX;
    u8 centerTileZ;

    result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && !(mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapState.flags = MAP_ACTIVE;
        mainMap[mapIndex].mapState.renderedVertexCount = 0;
        mainMap[mapIndex].mapState.mapObjectCount = 0;
        
        mainMap[mapIndex].mesh = mesh;
        mainMap[mapIndex].terrainQuads = terrainQuads;
        mainMap[mapIndex].gridToLevelInteractionIndex = gridToLevelInteractionIndex;
        mainMap[mapIndex].coreMapObjects = coreMapObjectsData;

        mainMap[mapIndex].tileTextures = tileTextures;
        mainMap[mapIndex].tilePalettes = tilePalettes;
        mainMap[mapIndex].coreMapObjectsTextures = coreMapObjectsTextures;
        mainMap[mapIndex].coreMapObjectsPalettes = coreMapObjectsPalettes;

        mainMap[mapIndex].mapAdditionsMetadataPtr = mapAdditionsMetadataPtr;

        for (j = 0; j < MAX_CORE_MAP_OBJECT_TYPES; j++) {

            mainMap[mapIndex].coreMapObjectsMetadata[j].spriteIndex = 0; 
            mainMap[mapIndex].coreMapObjectsMetadata[j].repeatObjectCount = 0; 
            mainMap[mapIndex].coreMapObjectsMetadata[j].firstObjectIndex = 0; 

        }

        for (k = 0; k < MAX_CORE_MAP_OBJECTS; k++) {
            coreMapObjects[k].flags = 0;
        }

        for (i = 0; i < MAX_MAP_OBJECTS; i++) {
            mainMap[mapIndex].mapObjects[i].flags = 0;
        }

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {
            mainMap[mapIndex].groundObjects.spriteIndexToFirstGrid[i] = GRID_POSITION_NONE;
        }

        for (i = 0; i < MAX_WEATHER_SPRITES; i++) {
            mainMap[mapIndex].weatherSprites[i].flags = 0;
        }

        for (i = 0; i < GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT; i++) {
            mainMap[mapIndex].groundObjects.gridToSpriteIndex[i] = 0;
            mainMap[mapIndex].groundObjects.previousGridPosition[i] = 0;
            mainMap[mapIndex].groundObjects.nextGridPosition[i] = 0;
        }

        for (i = 0; i < MAX_MAP_ADDITIONS; i++) {

            for (j = 0; j < MAX_MAP_ADDITION_STEPS; j++) {
                mainMap[mapIndex].mapAdditions[i].modificationSequence[j] = MAP_ADDITION_SEQUENCE_END;
                mainMap[mapIndex].mapAdditions[i].processingDelays[j] = 0;
            }
            
            mainMap[mapIndex].mapAdditions[i].processingTimer = 0;
            mainMap[mapIndex].mapAdditions[i].currentStep = 0;
            mainMap[mapIndex].mapAdditions[i].flags = 0;
            
        }

        setMapGrid(&mainMap[mapIndex].mapGrid, grid);

        initializeMesh(&mainMap[mapIndex]);
        setGridToTileTextureMappings(mapIndex);
        setCoreMapObjects(&mainMap[mapIndex]);

        // setup camera
        centerTileX = mainMap[mapIndex].mapGrid.mapWidth / 2;
        centerTileZ = mainMap[mapIndex].mapGrid.mapHeight / 2;

        setMapCameraView(mapIndex, centerTileX, centerTileZ, centerTileX, centerTileZ, 0.0f, 0.0f, 0.0f, TRUE);
        updateCameraViewBounds(&mainMap[mapIndex].mapCameraView);

        mainMap[mapIndex].mapState.mapOriginX = ((mainMap[mapIndex].mapGrid.mapWidth * mainMap[mapIndex].mapGrid.tileSizeX) / 2) + (mainMap[mapIndex].mapGrid.tileSizeX / 2);
        mainMap[mapIndex].mapState.mapOriginZ = ((mainMap[mapIndex].mapGrid.mapHeight * mainMap[mapIndex].mapGrid.tileSizeZ) / 2) + (mainMap[mapIndex].mapGrid.tileSizeZ / 2);

        for (i = 0; i < MAX_MAP_WIDTH * MAX_MAP_HEIGHT; i++) {
            gridPositionToX[i] = i % mainMap[mapIndex].mapGrid.mapWidth;
            gridPositionToZ[i] = i / mainMap[mapIndex].mapGrid.mapWidth;
        }
        
        result = TRUE;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", deactivateMapSprites);

bool deactivateMapSprites(u16 mapIndex) {

    bool result = FALSE;

    u8 i;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        globalBobbingFrameCounter = 0;
        globalBobbingYOffset = 0;

        for (i = 0; i < MAX_MAP_OBJECTS; i++) {
            
            if (mainMap[mapIndex].mapObjects[i].flags & MAP_OBJECT_ACTIVE) {
                deactivateSprite(mainMap[mapIndex].mapObjects[i].spriteIndex);
            }
            
            mainMap[mapIndex].mapObjects[i].flags = 0;

        }
        
        for (i = 0; i < MAX_WEATHER_SPRITES; i++) { 
            
            if (mainMap[mapIndex].weatherSprites[i].flags & MAP_WEATHER_SPRITE_ACTIVE) {
                deactivateSprite(mainMap[mapIndex].weatherSprites[i].spriteIndex);
            }

            mainMap[mapIndex].weatherSprites[i].flags = 0;

        }
        
        mainMap[mapIndex].mapState.flags = 0;

        result = TRUE;
        
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapTranslation);

bool setMapTranslation(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        mainMap[mapIndex].mapGlobals.translation.x = x;
        mainMap[mapIndex].mapGlobals.translation.y = y;
        mainMap[mapIndex].mapGlobals.translation.z = z;

        result = TRUE;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapScale);

bool setMapScale(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.scale.x = x;
        mainMap[mapIndex].mapGlobals.scale.y = y;
        mainMap[mapIndex].mapGlobals.scale.z = z;
        
        result = TRUE;

    }
    
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapRotation);

bool setMapRotation(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.rotation.x = x;
        mainMap[mapIndex].mapGlobals.rotation.y = y;
        mainMap[mapIndex].mapGlobals.rotation.z = z;
        
        result = TRUE;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapRGBA);

bool setMapRGBA(u16 mapIndex, u8 r, u8 g, u8 b, u8 a) {
    
    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.currentRGBA.r = r;
        mainMap[mapIndex].mapGlobals.currentRGBA.g = g;
        mainMap[mapIndex].mapGlobals.currentRGBA.b = b;
        mainMap[mapIndex].mapGlobals.currentRGBA.a = a;
        
        mainMap[mapIndex].mapGlobals.targetRGBA.r = r;
        mainMap[mapIndex].mapGlobals.targetRGBA.g = g;
        mainMap[mapIndex].mapGlobals.targetRGBA.b = b;
        mainMap[mapIndex].mapGlobals.targetRGBA.a = a;
    
        result = TRUE; 

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapCameraView);

bool setMapCameraView(u16 mapIndex, u8 cameraTileX, u8 cameraTileZ, u8 viewExtentX, u8 viewExtentZ, f32 x, f32 y, f32 z, bool updateCameraBounds) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        mainMap[mapIndex].mapCameraView.cameraTileX = cameraTileX;
        mainMap[mapIndex].mapCameraView.cameraTileZ = cameraTileZ;
        mainMap[mapIndex].mapCameraView.viewExtentX = viewExtentX;
        mainMap[mapIndex].mapCameraView.viewExtentZ = viewExtentZ;

        mainMap[mapIndex].mapCameraView.viewOffset.x = -x;
        mainMap[mapIndex].mapCameraView.viewOffset.y = -y;
        mainMap[mapIndex].mapCameraView.viewOffset.z = -z;
        
        if (updateCameraBounds == TRUE) {
            mainMap[mapIndex].mapState.flags |= MAP_CAMERA_BOUNDS_UPDATE;
        } else {
            mainMap[mapIndex].mapState.flags &= ~MAP_CAMERA_BOUNDS_UPDATE;
        }

        updateCameraViewBounds(&mainMap[mapIndex].mapCameraView);
        
        result = TRUE;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", adjustMapTranslation);

bool adjustMapTranslation(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.translation.x += x;
        mainMap[mapIndex].mapGlobals.translation.y += y;
        mainMap[mapIndex].mapGlobals.translation.z += z;
        
        result = TRUE;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", adjustMapScale);

// unused
bool adjustMapScale(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.scale.x += x;
        mainMap[mapIndex].mapGlobals.scale.y += y;
        mainMap[mapIndex].mapGlobals.scale.z += z;
        
        result = TRUE;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", adjustMapRotation);

bool adjustMapRotation(u16 mapIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.rotation.x += x;
        mainMap[mapIndex].mapGlobals.rotation.y += y;
        mainMap[mapIndex].mapGlobals.rotation.z += z;
        
        result = TRUE;

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", adjustMapRGBA);

bool adjustMapRGBA(u16 mapIndex, s8 r, s8 g, s8 b, s8 a) {

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].mapGlobals.currentRGBA.r += r;
        mainMap[mapIndex].mapGlobals.currentRGBA.g += g;
        mainMap[mapIndex].mapGlobals.currentRGBA.b += b;
        mainMap[mapIndex].mapGlobals.currentRGBA.a += a;
        
        result = TRUE;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapRGBAWithTransition);

bool setMapRGBAWithTransition(u16 mapIndex, u8 r, u8 g, u8 b, u8 a, s16 rate) {

    bool result;

    f32 difference;

    s16 absRate = getAbsoluteValue(rate);

    result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        mainMap[mapIndex].mapGlobals.targetRGBA.r = r;
        mainMap[mapIndex].mapGlobals.targetRGBA.g = g;
        mainMap[mapIndex].mapGlobals.targetRGBA.b = b;
        mainMap[mapIndex].mapGlobals.targetRGBA.a = a;

        mainMap[mapIndex].mapState.RGBARate = absRate;

        mainMap[mapIndex].mapState.flags &= ~MAP_RGBA_FINISHED;

        if (mainMap[mapIndex].mapGlobals.targetRGBA.r < mainMap[mapIndex].mapGlobals.currentRGBA.r) {
            difference = mainMap[mapIndex].mapGlobals.currentRGBA.r - mainMap[mapIndex].mapGlobals.targetRGBA.r;
        } else {
            difference = mainMap[mapIndex].mapGlobals.targetRGBA.r - mainMap[mapIndex].mapGlobals.currentRGBA.r;
        }

        mainMap[mapIndex].mapGlobals.deltaRGBA.r = (difference * absRate) / 255.0f;
        
        if (mainMap[mapIndex].mapGlobals.targetRGBA.g < mainMap[mapIndex].mapGlobals.currentRGBA.g) {
            difference = mainMap[mapIndex].mapGlobals.currentRGBA.g - mainMap[mapIndex].mapGlobals.targetRGBA.g;
        } else {
            difference = mainMap[mapIndex].mapGlobals.targetRGBA.g - mainMap[mapIndex].mapGlobals.currentRGBA.g;
        }

        mainMap[mapIndex].mapGlobals.deltaRGBA.g = (difference * absRate) / 255.0f;

        if (mainMap[mapIndex].mapGlobals.targetRGBA.b < mainMap[mapIndex].mapGlobals.currentRGBA.b) {
            difference = mainMap[mapIndex].mapGlobals.currentRGBA.b - mainMap[mapIndex].mapGlobals.targetRGBA.b;
        } else {
            difference = mainMap[mapIndex].mapGlobals.targetRGBA.b - mainMap[mapIndex].mapGlobals.currentRGBA.b;
        }

        mainMap[mapIndex].mapGlobals.deltaRGBA.b = (difference * absRate) / 255.0f;
        
        if (mainMap[mapIndex].mapGlobals.targetRGBA.a < mainMap[mapIndex].mapGlobals.currentRGBA.a) {
            difference = mainMap[mapIndex].mapGlobals.currentRGBA.a - mainMap[mapIndex].mapGlobals.targetRGBA.a;
        } else {
            difference = mainMap[mapIndex].mapGlobals.targetRGBA.a - mainMap[mapIndex].mapGlobals.currentRGBA.a;
        }

        mainMap[mapIndex].mapGlobals.deltaRGBA.a = (difference * absRate) / 255.0f;

        result = TRUE;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", adjustMapCameraView);

// unused
bool adjustMapCameraView(u16 mapIndex, s8 cameraTileX, s8 cameraTileZ, s8 viewExtentX, u8 viewExtentZ, f32 x, f32 y, f32 z) {

    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) { 

        mainMap[mapIndex].mapCameraView.cameraTileX += cameraTileX;

        mainMap[mapIndex].mapCameraView.frustumCorner0.y = 0;
        mainMap[mapIndex].mapCameraView.frustumCorner1.y = 0;
        mainMap[mapIndex].mapCameraView.frustumCorner2.y = 0;
        mainMap[mapIndex].mapCameraView.frustumCorner3.y = 0;
        
        mainMap[mapIndex].mapCameraView.cameraTileZ += cameraTileZ;
        mainMap[mapIndex].mapCameraView.viewExtentX += viewExtentX;
        mainMap[mapIndex].mapCameraView.viewExtentZ += viewExtentZ;

        mainMap[mapIndex].mapCameraView.viewOffset.x += x;
        mainMap[mapIndex].mapCameraView.viewOffset.y += y;
        mainMap[mapIndex].mapCameraView.viewOffset.z += z;

        mainMap[mapIndex].mapCameraView.frustumCorner0.x += cameraTileX;
        mainMap[mapIndex].mapCameraView.frustumCorner0.z += cameraTileZ;

        mainMap[mapIndex].mapCameraView.frustumCorner1.x += cameraTileX;
        mainMap[mapIndex].mapCameraView.frustumCorner1.z += cameraTileZ;

        mainMap[mapIndex].mapCameraView.frustumCorner2.x += cameraTileX;
        mainMap[mapIndex].mapCameraView.frustumCorner2.z += cameraTileZ;

        mainMap[mapIndex].mapCameraView.frustumCorner3.x += cameraTileX;
        mainMap[mapIndex].mapCameraView.frustumCorner3.z += cameraTileZ;
        
        result = TRUE;
    
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapObject);

bool setMapObject(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex, f32 x, f32 y, f32 z, u8 yRotationOffset, u8 animationMode, bool screenWrap, bool bobbing) {

    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
         
        mainMap[mapIndex].mapObjects[index].spriteIndex = spriteIndex; 
        mainMap[mapIndex].mapObjects[index].animationIndex = animationIndex;

        mainMap[mapIndex].mapObjects[index].coordinates.x = x;
        mainMap[mapIndex].mapObjects[index].coordinates.y = y;
        mainMap[mapIndex].mapObjects[index].coordinates.z = z;

        mainMap[mapIndex].mapObjects[index].yRotationOffset = yRotationOffset;
        mainMap[mapIndex].mapObjects[index].animationMode = animationMode;

        mainMap[mapIndex].mapObjects[index].flags |= MAP_OBJECT_ACTIVE;
        
        if (screenWrap) {
            mainMap[mapIndex].mapObjects[index].flags |= MAP_OBJECT_SCREEN_WRAP;
        }

        if (bobbing) {
            mainMap[mapIndex].mapObjects[index].flags |= MAP_OBJECT_BOBBING;
        }

        result = TRUE;
        
        mainMap[mapIndex].mapState.mapObjectCount++;

    }
    
    return result;

}
 
//INCLUDE_ASM("asm/nonmatchings/system/map", setMapWeatherSprite);

bool setMapWeatherSprite(u16 mapIndex, u8 index, u16 spriteIndex, u16 animationIndex) {

    bool result = FALSE;
 
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        mainMap[mapIndex].weatherSprites[index].spriteIndex = spriteIndex;
        mainMap[mapIndex].weatherSprites[index].animationIndex = animationIndex;
        mainMap[mapIndex].weatherSprites[index].flags = MAP_WEATHER_SPRITE_ACTIVE;

        result = TRUE;

    }

    return result; 
        
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapObjectAnimation);

bool setMapObjectAnimation(u16 mapIndex, u8 mapObjectIndex, u16 animationIndex) {

    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) { 
        
        resetAnimationState(mainMap[mapIndex].mapObjects[mapObjectIndex].spriteIndex);
        
        mainMap[mapIndex].mapObjects[mapObjectIndex].animationIndex = animationIndex;
        mainMap[mapIndex].mapObjects[mapObjectIndex].flags &= ~MAP_OBJECT_ANIMATION_INITIALIZED;

        result = TRUE;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", deactivateMapObject);

bool deactivateMapObject(u16 mapIndex, u8 index) {

    bool result = FALSE; 

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) { 

        if (mainMap[mapIndex].mapObjects[index].flags & MAP_OBJECT_ANIMATION_INITIALIZED) {
            deactivateSprite(mainMap[mapIndex].mapObjects[index].spriteIndex);
            mainMap[mapIndex].mapObjects[index].flags = 0;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", loadGroundObjects);

// load and set texture for map spawnable sprite
// called by level.c
bool loadGroundObjects(u16 mapIndex, u8 x, u8 z, u32* textureIndex, u32* paletteIndex, u8* spriteToPaletteIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u8 y) {

    bool result = FALSE;
    
    u32 assetIndex[8];

    u32 offset1;
    u32 offset2;
    u32 offset3;
    u32 offset4;
    u32 offset5;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        mainMap[mapIndex].groundObjects.textureIndex = textureIndex;
        mainMap[mapIndex].groundObjects.paletteIndex = paletteIndex;
        mainMap[mapIndex].groundObjects.spriteToPaletteIndex = spriteToPaletteIndex;

        // grid positions
        mainMap[mapIndex].groundObjects.x = x;
        mainMap[mapIndex].groundObjects.z = z;

        mainMap[mapIndex].groundObjects.y = y;
        
        nuPiReadRom(romAssetsIndexStart, assetIndex, romAssetsIndexEnd - romAssetsIndexStart);
        
        offset1 = assetIndex[0];
        offset2 = assetIndex[1];
        offset3 = assetIndex[2];
        offset4 = assetIndex[3];
        offset5 = assetIndex[4];
        
        nuPiReadRom(romTextureStart + offset1, mainMap[mapIndex].groundObjects.textureIndex, offset2 - offset1);
        nuPiReadRom(romTextureStart + offset2, mainMap[mapIndex].groundObjects.paletteIndex, offset3 - offset2);
        nuPiReadRom(romTextureStart + offset4, mainMap[mapIndex].groundObjects.spriteToPaletteIndex, offset5 - offset4);
        
        result = TRUE;

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapGroundObjectSpriteIndex);

bool setMapGroundObjectSpriteIndex(u16 mapIndex, u16 spriteIndex, u8 x, u8 z) {
    
    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        // FIXME: likely a multidimensional array
        mainMap[mapIndex].groundObjects.gridToSpriteIndex[z * GROUND_OBJECT_GRID_WIDTH + x] = spriteIndex;
        result = TRUE;

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setGroundObjectBitmap);

// used for maps with foragable items
bool setGroundObjectBitmap(u16 mapIndex, u16 bitmapIndex, u16 spriteIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
    
        if (bitmapIndex) {
            
            setBitmapFormat(&mainMap[mapIndex].groundObjectBitmaps[bitmapIndex], getTexturePtr(spriteIndex, mainMap[mapIndex].groundObjects.textureIndex), getPalettePtrType2(spriteIndex, mainMap[mapIndex].groundObjects.paletteIndex, mainMap[mapIndex].groundObjects.spriteToPaletteIndex));
              
            mainMap[mapIndex].groundObjectBitmaps[bitmapIndex].coordinates.x = x; 
            mainMap[mapIndex].groundObjectBitmaps[bitmapIndex].coordinates.y = y;
            mainMap[mapIndex].groundObjectBitmaps[bitmapIndex].coordinates.z = z;
            
            result = TRUE;

        }    
    }
    
    return result;

}

// FIXME: inline function used before it's defined means it doesn't properly inline; also can't use `swap16TileIndex` directly
static inline u16 getTileIndexFromGrid_static_inline(u16 mapIndex, u8 x, u8 z) {
    return swap16TileIndex((&mainMap[mapIndex].mapGrid.gridToTileIndex[mainMap[mapIndex].mapGrid.mapWidth * z])[x]);
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getTerrainHeightAtPosition);

f32 getTerrainHeightAtPosition(u16 mapIndex, f32 x, f32 z) {
    
    Vec3f heightResult;
    TerrainQuad quad;

    f32 result;

    f32 worldX, worldZ, tileX, tileZ;
    f32 tileOriginZ;
    f32 xRemainder, zRemainder;
    
    u8 tileIndexX, tileIndexZ;
    u16 tileIndex;

    result = 0.0f;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

        worldX = x + mainMap[mapIndex].mapState.mapOriginX;
        tileX = worldX / mainMap[mapIndex].mapGrid.tileSizeX;
        
        tileIndexX = (u8)tileX;
        
        worldZ = z + mainMap[mapIndex].mapState.mapOriginZ;
        tileZ = worldZ / mainMap[mapIndex].mapGrid.tileSizeZ;
        
        xRemainder = worldX - tileIndexX * mainMap[mapIndex].mapGrid.tileSizeX;
        
        tileIndexZ = (u8)tileZ; 
        
        tileOriginZ = tileIndexZ * mainMap[mapIndex].mapGrid.tileSizeZ;        

        tileIndex = getTileIndexFromGrid_static_inline(mapIndex, tileIndexX, tileIndexZ);
        
        zRemainder = worldZ - tileOriginZ;
        
        setTerrainQuad(&quad, mainMap[mapIndex].terrainQuads, tileIndex);
        
        heightResult = getTerrainHeight(&quad, xRemainder, zRemainder, mainMap[mapIndex].tiles[tileIndex].fallbackHeight);
        
        result = mainMap[mapIndex].tiles[tileIndex].yOffset + heightResult.y;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getTerrainHeight);

Vec3f getTerrainHeight(TerrainQuad *quad, f32 x, f32 z, u8 fallbackHeight) {
  
    Plane planeEquation;
    
    u32 padding[6];
    u8 padding2[16];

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

//INCLUDE_ASM("asm/nonmatchings/system/map", checkTileHasGroundObject);

bool checkTileHasGroundObject(u16 mapIndex, f32 x, f32 z) {

    Vec3f groundObjectCoordinates;
    
    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {

        groundObjectCoordinates = getMapGroundObjectCoordinates(MAIN_MAP_INDEX, x, z);

        if (groundObjectCoordinates.y != MAP_POSITION_INVALID_Y) {
            result = getMapGroundObjectSpriteIndex(MAIN_MAP_INDEX, groundObjectCoordinates.x, groundObjectCoordinates.z) != 0;
        }

    }
    
    return result;

}
 
//INCLUDE_ASM("asm/nonmatchings/system/map", getTileCoordinates);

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

inline Vec3f getTileCoordinates(MainMap* map, f32 x, f32 z) {
    
    Vec3f tileCoordinates;

    tileCoordinates.x = (x + map->mapState.mapOriginX) / map->mapGrid.tileSizeX;
    tileCoordinates.y = 0;
    tileCoordinates.z = (z + map->mapState.mapOriginZ) / map->mapGrid.tileSizeZ;

    return tileCoordinates;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", updateCameraViewBounds);

void updateCameraViewBounds(MapCameraView* mapCameraView) {

    Vec3f padding[3];
    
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

#define evaluateFrustumEdge(corner0, corner1, x, z, edgeCoefficient) \
    ((((corner0).z * ((corner1).x - (x))) + ((corner1).z * ((x) - (corner0).x))) + ((z) * (edgeCoefficient)))

//INCLUDE_ASM("asm/nonmatchings/system/map", checkTileVisible);

bool checkTileVisible(MainMap *map, u8 x, u8 z) {

    bool result = FALSE;

    if (-1.0f <= evaluateFrustumEdge(map->mapCameraView.frustumCorner0, map->mapCameraView.frustumCorner1, x, z, frustumEdgeCoefficient0)
        && -1.0f <= evaluateFrustumEdge(map->mapCameraView.frustumCorner1, map->mapCameraView.frustumCorner2, x, z, frustumEdgeCoefficient1)
        && -1.0f <= evaluateFrustumEdge(map->mapCameraView.frustumCorner2, map->mapCameraView.frustumCorner3, x, z, frustumEdgeCoefficient2)
        && -1.0f <= evaluateFrustumEdge(map->mapCameraView.frustumCorner3, map->mapCameraView.frustumCorner0, x, z, frustumEdgeCoefficient3)) {
        result = TRUE;
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", updateVisibilityGrid);

// unused
void updateVisibilityGrid(MainMap* mainMap) {

    u8 i, j;
    u8 startX, startZ, endX, endZ;
    
    mainMap->mapCameraView.viewExtentX = 13;
    mainMap->mapCameraView.viewExtentZ = 13;

    for (i = 0; i < MAX_MAP_HEIGHT; i++) {

        for (j = 0; j < MAX_MAP_WIDTH; j++) {
            mainMap->visibilityGrid[i][j] = 0;
        }
        
    }

    if (mainMap->mapCameraView.cameraTileX < mainMap->mapCameraView.viewExtentX) {
        startX = mainMap->mapCameraView.viewExtentX - mainMap->mapCameraView.cameraTileX;    
    } else {
        startX = 0;
    }

    if (mainMap->mapCameraView.cameraTileZ < mainMap->mapCameraView.viewExtentZ) {
        startZ = mainMap->mapCameraView.viewExtentZ - mainMap->mapCameraView.cameraTileZ;
    } else {    
        startZ = 0;
    }

    if ((mainMap->mapCameraView.cameraTileX + mainMap->mapCameraView.viewExtentX) >= mainMap->mapGrid.mapWidth) {
        endX = mainMap->mapCameraView.viewExtentX + (mainMap->mapGrid.mapWidth - mainMap->mapCameraView.cameraTileX);
    } else {
        endX = (mainMap->mapCameraView.viewExtentX * 2) | 1;
    } 

    if ((mainMap->mapCameraView.cameraTileZ + mainMap->mapCameraView.viewExtentZ) >= mainMap->mapGrid.mapHeight) {
        endZ = mainMap->mapCameraView.viewExtentZ + (mainMap->mapGrid.mapHeight - mainMap->mapCameraView.cameraTileZ);
    } else {
        endZ = (mainMap->mapCameraView.viewExtentZ * 2) | 1;
    } 

    for (i = startZ; i < endZ; i++) {
        
        for (j = startX; j < endX; j++) {
            mainMap->visibilityGrid[(mainMap->mapCameraView.cameraTileZ - mainMap->mapCameraView.viewExtentZ) + i][(mainMap->mapCameraView.cameraTileX - mainMap->mapCameraView.viewExtentX) + j] = visibilityMask27[i][j];
        } 
    }
        
}

//INCLUDE_ASM("asm/nonmatchings/system/map", updateGridsWithMapAdditions);
        
u8 updateGridsWithMapAdditions(u16 mapIndex, u16 mapAdditionIndex, u8 xCoord, u8 zCoord, u16 overridePosition) {

    Swap16 swap;
    
    bool result = FALSE;
    
    u8 i, j;
    u8 width, height;
    u8 x, z;
    
    u16 gridIndex;
    u16 temp2;
    
    u8 *metadataPtr;
    u8 *levelInteractionGrid;

    if (mapIndex  == MAIN_MAP_INDEX) {

        if (mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

            metadataPtr = getMapAdditionsMetadataPtrFromIndex(mapAdditionIndex, mainMap[mapIndex].mapAdditionsMetadataPtr);

            x = *metadataPtr++;
            z = *metadataPtr++;
            
            width = *metadataPtr++;
            height = *metadataPtr++;

            if (overridePosition) {
                x = xCoord;
                z = zCoord;
            }

            // append new tiles and/or update tile indices on grid 
            for (i = 0; i < height; i++) {

                for (j = 0; j < width; j++) {

                    swap.byte[0] = *metadataPtr++;
                    swap.byte[1] = *metadataPtr++;

                    gridIndex = (mainMap[mapIndex].mapGrid.mapWidth * (z + i)) + x + j;
                    
                    mainMap[mapIndex].mapGrid.gridToTileIndex[gridIndex] = swap.halfword;

                }
                
            }

            for (i = 0; i < height; i++) {

                for (j = 0; j < width; j++) {

                    swap.byte[0] = *metadataPtr++;
                    
                    levelInteractionGrid = mainMap[mapIndex].gridToLevelInteractionIndex + 1;

                    gridIndex = (mainMap[mapIndex].mapGrid.mapWidth * (z + i)) + x + j;

                    levelInteractionGrid[gridIndex] = swap.byte[0];

                }
                
            }
            
            result = TRUE;
            
        }
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getLevelInteractionIndexFromPosition);

// takes in rotated entity coordinates and returns index for interactable object/exit from rodata array per level
u8 getLevelInteractionIndexFromPosition(u16 mapIndex, f32 x, f32 z) {

    Vec3f tileCoordinates;
    u8 levelInteractionIndex = 0;
    u8* levelInteractionGrid;
    
    if (mapIndex == MAIN_MAP_INDEX) {
        
        if (mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {
        
            tileCoordinates = getTileCoordinates(&mainMap[mapIndex], x, z);

            levelInteractionGrid = mainMap[mapIndex].gridToLevelInteractionIndex + 1; 

            levelInteractionIndex = (levelInteractionGrid + (mainMap[mapIndex].mapGrid.mapWidth * (u8)tileCoordinates.z))[(u8)tileCoordinates.x];
            
        }
        
    }

    return levelInteractionIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setLevelInteractionIndexAtPosition);

// unused
// manually set level interaction index on grid
bool setLevelInteractionIndexAtPosition(u16 mapIndex, u8 levelInteractionIndex, f32 x, f32 z) {

    Vec3f tileCoordinates;

    u8 *levelInteractionGrid;
    
    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

        tileCoordinates = getTileCoordinates(&mainMap[mapIndex], x, z);

        levelInteractionGrid = mainMap[mapIndex].gridToLevelInteractionIndex + 1;
        
        (levelInteractionGrid + (mainMap[mapIndex].mapGrid.mapWidth * (u8)tileCoordinates.z))[(u8)tileCoordinates.x] = levelInteractionIndex;

        result = TRUE;
        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", convertWorldToTileCoordinates);

Vec3f convertWorldToTileCoordinates(u16 mapIndex, f32 x, f32 z) {

    Vec3f tileCoordinates;

    tileCoordinates.x = 0.0f;
    tileCoordinates.z = 0.0f;
    tileCoordinates.y = MAP_POSITION_INVALID_Y;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        tileCoordinates = getTileCoordinates(&mainMap[mapIndex], x, z);

    }
 
    return tileCoordinates;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", getMapGroundObjectCoordinates);

Vec3f getMapGroundObjectCoordinates(u16 mapIndex, f32 x, f32 z) {

    Vec3f vec;

    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        vec = getTileCoordinates(&mainMap[mapIndex], x, z);
        
        if (mainMap[mapIndex].groundObjects.x < vec.x && mainMap[mapIndex].groundObjects.z < vec.z && vec.x < (mainMap[mapIndex].groundObjects.x + GROUND_OBJECT_GRID_WIDTH) && vec.z < (mainMap[mapIndex].groundObjects.z + GROUND_OBJECT_GRID_HEIGHT)) {
            vec.x -= mainMap[mapIndex].groundObjects.x;
            vec.z -= mainMap[mapIndex].groundObjects.z;
        } else {
            vec.y = MAP_POSITION_INVALID_Y;
        }
    }

    return vec;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getMapGroundObjectSpriteIndex);

u16 getMapGroundObjectSpriteIndex(u16 mapIndex, f32 x, f32 z) {

    u32 padding[4];
    
    u16 result = 0;
    
    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {
        result = mainMap[mapIndex].groundObjects.gridToSpriteIndex[((u8)z * GROUND_OBJECT_GRID_WIDTH) + (u8)x];        
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapGroundObjectSpriteIndexFromFloat);

bool setMapGroundObjectSpriteIndexFromFloat(u16 mapIndex, u16 spriteIndex, f32 x, f32 z) {
    
    u32 padding[4];

    bool result = FALSE;
    
    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

        // FIXME: array indexing
        mainMap[mapIndex].groundObjects.gridToSpriteIndex[(u8)z * GROUND_OBJECT_GRID_WIDTH + (u8)x] = spriteIndex;    
        result = TRUE;
        
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", checkMapRGBADone);

bool checkMapRGBADone(u16 mapIndex) {

    bool result = FALSE;
     
    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        result = (mainMap[mapIndex].mapState.flags >> 3) & 1;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", initializeMesh);

void initializeMesh(MainMap* mainMap) {

    u16 i, j;
    
    u16 currentVtx;
    u16 renderingCommandCount;

    u8* ptr;

    TileRenderingInfo tileRenderingInfo[32]; 

    currentVtx = 0;
    i = 0;
  
    if (mainMap->mapGrid.tileCount) {
        
        do {

            ptr = setTileVertexData(&mainMap->tiles[i], getTileVtxPtrFromCount(i, mainMap->mesh));

            j = 0;
            
            while (TRUE) {

                ptr = setTileRenderingInfo(&tileRenderingInfo[j], ptr);
    
                if (tileRenderingInfo[j].flags & TILE_RENDERING_TEXTURED) {
                    mainMap->tiles[i].textureIndex |= TILE_HAS_TEXTURE;
                }

                if (tileRenderingInfo[j++].flags & TILE_RENDERING_LAST) {
                    break;
                } 

            } 

            mainMap->tiles[i].renderingCommandsOffset = currentVtx;

            // set coloring and triangles
            renderingCommandCount = buildTileRenderingCommands(&mainMap->tileRenderingCommands[currentVtx], mainMap, tileRenderingInfo);

            currentVtx += renderingCommandCount;
            mainMap->tiles[i].renderingCommandCount = renderingCommandCount;
            
            i++;
            
        } while (i < mainMap->mapGrid.tileCount);

    }  

} 

//INCLUDE_ASM("asm/nonmatchings/system/map", setGridToTileTextureMappings);

// implements a linked list for tile textures to grid positions to allow for batch rendering
// i.e., tiles are rendered by texture order, not by grid position or tile number
void setGridToTileTextureMappings(u16 mapIndex) {

    u16 padding[0x140];
    
    u8 i, j, k;
    u16 gridPosition;
    u16 tileIndex;

    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {

        previousGridPositionForTileTexture[i] = GRID_POSITION_NONE;
        mainMap[mapIndex].textureToFirstGrid[i] = GRID_POSITION_NONE;
        
    }

    j = 0;
    k = 0;
    gridPosition = 0;
    
    for (j = 0; j < mainMap[mapIndex].mapGrid.mapHeight; j++) {

        for (k = 0; k < mainMap[mapIndex].mapGrid.mapWidth; k++) {

            tileIndex = getTileIndexFromGrid(mapIndex, k, j);
            
            if (tileIndex != TILE_INDEX_NONE) {

                if (!(mainMap[mapIndex].tiles[tileIndex].textureIndex & TILE_HAS_TEXTURE)) {
                    i = MAX_TILE_TEXTURES;
                } else {
                    i = mainMap[mapIndex].tiles[tileIndex].textureIndex & TILE_TEXTURE_INDEX_MASK;
                }

                if (previousGridPositionForTileTexture[i] == GRID_POSITION_NONE) {
                    mainMap[mapIndex].textureToFirstGrid[i] = gridPosition;
                } else {
                    mainMap[mapIndex].nextGridPositionWithSharedTile[previousGridPositionForTileTexture[i]] = gridPosition;
                }
                
                previousGridPositionForTileTexture[i] = gridPosition;
                
            }
            
            gridPosition++;
            
        }
        
    }

    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {
        
        if (previousGridPositionForTileTexture[i] != GRID_POSITION_NONE) {
            
            mainMap[mapIndex].nextGridPositionWithSharedTile[previousGridPositionForTileTexture[i]] = GRID_POSITION_NONE;

        } 
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setGroundObjects);

void setGroundObjects(u16 mapIndex) {

    u16 lastGridPositions[MAX_GROUND_OBJECTS];
    
    u16 i, j;
    u8 k, m;
    u16 l;
    
    u16 previousGridPosition;

    for (i = 0; i < MAX_GROUND_OBJECTS; i++) {
        mainMap[mapIndex].groundObjects.spriteIndexToFirstGrid[i] = GRID_POSITION_NONE;
    }

    for (j = 0; j < GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT; j++) {
        mainMap[mapIndex].groundObjects.previousGridPosition[j] = 0;
        mainMap[mapIndex].groundObjects.nextGridPosition[j] = 0;
    }

    for (k = 0; k < MAX_GROUND_OBJECTS; k++) {
        mainMap[mapIndex].groundObjects.spriteIndexToFirstGrid[k] = GRID_POSITION_NONE;
        lastGridPositions[k] = GRID_POSITION_NONE;
    }
    
    for (l = 0; l < GROUND_OBJECT_GRID_WIDTH * GROUND_OBJECT_GRID_HEIGHT; l++) {

        if (mainMap[mapIndex].groundObjects.gridToSpriteIndex[l] && mainMap[mapIndex].groundObjects.gridToSpriteIndex[l] != 0xFFFF) {

            if (mainMap[mapIndex].groundObjects.spriteIndexToFirstGrid[mainMap[mapIndex].groundObjects.gridToSpriteIndex[l]] == GRID_POSITION_NONE) {

                mainMap[mapIndex].groundObjects.spriteIndexToFirstGrid[mainMap[mapIndex].groundObjects.gridToSpriteIndex[l]] = l;
                lastGridPositions[mainMap[mapIndex].groundObjects.gridToSpriteIndex[l]] = l;
                mainMap[mapIndex].groundObjects.previousGridPosition[l] = GRID_POSITION_NONE;
                
            } else {

                previousGridPosition = lastGridPositions[mainMap[mapIndex].groundObjects.gridToSpriteIndex[l]];
                
                lastGridPositions[mainMap[mapIndex].groundObjects.gridToSpriteIndex[l]] = l;
                
                mainMap[mapIndex].groundObjects.nextGridPosition[previousGridPosition] = l;
                mainMap[mapIndex].groundObjects.previousGridPosition[l] = previousGridPosition;

            }
            
        }
        
    }

    for (m = 0; m < MAX_GROUND_OBJECTS; m++) {

        if (lastGridPositions[m] != GRID_POSITION_NONE) {
            mainMap[mapIndex].groundObjects.nextGridPosition[lastGridPositions[m]] = GRID_POSITION_NONE;
        }
        
    }

}

//INCLUDE_ASM("asm/nonmatchings/system/map", getTileIndexFromGrid);

inline u16 getTileIndexFromGrid(u16 mapIndex, u8 x, u8 z) {
    return swap16TileIndex((&mainMap[mapIndex].mapGrid.gridToTileIndex[mainMap[mapIndex].mapGrid.mapWidth * z])[x]);
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapGrid);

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

//INCLUDE_ASM("asm/nonmatchings/system/map", func_80037350);

// unused
u8* func_80037350_US(TileRenderingInfo* tileRenderingInfo, u8* data) {

    // arg1 = &*(arg1+4);
    // skip header
    data = &data[4];
    
    tileRenderingInfo->textureSOrG[0] = *data++;
    tileRenderingInfo->textureSOrG[1] = *data++;
    tileRenderingInfo->textureSOrG[2] = *data++;
    tileRenderingInfo->textureSOrG[3] = *data++;

    return data;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setUntexturedTileRenderingInfo);

inline u8* setUntexturedTileRenderingInfo(TileRenderingInfo* tileRenderingInfo, u8* data, u8 hasSecondTriangle) {
    
    Swap16 swap;

    tileRenderingInfo->vtxIndexOrR[0] = *data++;
    tileRenderingInfo->textureSOrG[0] = *data++;
    tileRenderingInfo->textureTOrB[0] = *data++;

    swap.byte[1] = *data++;
    swap.byte[0] = *data++;
    
    tileRenderingInfo->triangle1Bitfield = swap.halfword;

    if (hasSecondTriangle) {

        swap.byte[1] = *data++;
        swap.byte[0] = *data++;
        
        tileRenderingInfo->triangle2Bitfield = swap.halfword;
        
    }
    
    return data;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", func_80037400);

inline u8* setTexturedTileRenderingInfo(TileRenderingInfo* tileRenderingInfo, u8* data, bool hasSecondTriangle) {
    
    Swap16 swap;
    u8 i;
        
    for (i = 0; i < 3; i++) {
        tileRenderingInfo->vtxIndexOrR[i] = *data++;
        tileRenderingInfo->textureSOrG[i] = *data++;
        tileRenderingInfo->textureTOrB[i] = *data++;
    }

    if (hasSecondTriangle) {
        tileRenderingInfo->vtxIndexOrR[3] = *data++;
        tileRenderingInfo->textureSOrG[3] = *data++;
        tileRenderingInfo->textureTOrB[3] = *data++;
    }
    
    swap.byte[1] = *data++;
    swap.byte[0] = *data++;

    tileRenderingInfo->triangle1Bitfield = swap.halfword;

    if (hasSecondTriangle) {

        swap.byte[1] = *data++;
        swap.byte[0] = *data++;

        tileRenderingInfo->triangle2Bitfield = swap.halfword;
        
    }
    
    return data;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setTileRenderingInfo);

u8* setTileRenderingInfo(TileRenderingInfo* tileRenderingInfo, u8* data) {

    tileRenderingInfo->flags = *data++;
    
    if (tileRenderingInfo->flags & TILE_RENDERING_UNUSED_DATA) {
        tileRenderingInfo->unused1 = *data++;
        tileRenderingInfo->unused2 = *data++;
    }

    if (tileRenderingInfo->flags & TILE_RENDERING_TEXTURED) {

        data = setTexturedTileRenderingInfo(tileRenderingInfo, data, tileRenderingInfo->flags & TILE_RENDERING_TWO_TRIANGLES);
        
    } else {

        data = setUntexturedTileRenderingInfo(tileRenderingInfo, data, tileRenderingInfo->flags & TILE_RENDERING_TWO_TRIANGLES);

    }

    return data;
    
}


//INCLUDE_ASM("asm/nonmatchings/system/map", setTileVertexData);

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

//INCLUDE_ASM("asm/nonmatchings/system/map", getTileVtxPtrFromCount);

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

//INCLUDE_ASM("asm/nonmatchings/system/map", setTileVertices);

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

//INCLUDE_ASM("asm/nonmatchings/system/map", prepareTileTextures);

Gfx* prepareTileTextures(Gfx* dl, MainMap* mainMap, u8 textureIndex) {

    TileBitmap bitmap;

    setBitmapFormat((BitmapObject*)&bitmap, getTexturePtr(textureIndex, mainMap->tileTextures), getPalettePtrType1(textureIndex, mainMap->tilePalettes));

    gDPLoadTextureTile_4b(dl++, bitmap.timg, bitmap.fmt, bitmap.width, bitmap.height, 0, 0, bitmap.width - 1, bitmap.height - 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(dl++, 0, bitmap.pal);

    return dl++;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", renderTiles);

Gfx* renderTiles(Gfx* dl, MainMap* mainMap, u16 gridIndex, u8 textureIndex) {

    Swap16 swap;
    
    u16 tileIndex;
    
    do {

        if (checkTileVisible(mainMap, gridPositionToX[gridIndex], gridPositionToZ[gridIndex])) {

            mainMap->visibilityGrid[gridPositionToZ[gridIndex]][gridPositionToX[gridIndex]] = TRUE;
            
            // only load texture once for every tile that shares the texture
            if (textureIndex != MAX_TILE_TEXTURES) {
                dl = prepareTileTextures(dl, mainMap, textureIndex);
                textureIndex = MAX_TILE_TEXTURES;
            }

            // FIXME: should be inline swap16TileIndex?
            swap.byte[1] = mainMap->mapGrid.gridToTileIndex[gridIndex] >> 8;
            swap.byte[0] = mainMap->mapGrid.gridToTileIndex[gridIndex];
        
            tileIndex = swap.halfword - 1;
            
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
        
    } while (gridIndex != GRID_POSITION_NONE);

    return dl;
    
}


//INCLUDE_ASM("asm/nonmatchings/system/map", buildMapDisplayList);

inline Gfx* buildMapDisplayList(Gfx* dl, MainMap* mainMap, u16 startingVertex) {

    u8 i;
    u16 gridIndex;
    
    mainMap->mapState.renderedVertexCount = 0;
    mainMap->mapState.startingVertex = startingVertex;

    *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIA, G_CC_MODULATEIA); 
    *dl++ = (Gfx)gsDPSetRenderMode(G_RM_RA_ZB_OPA_SURF, G_RM_RA_ZB_OPA_SURF2);
    *dl++ = (Gfx)gsDPSetTextureFilter(G_TF_BILERP); 

    // loop through all possible tile texture slots and for each iteration, process every tile that shares the texture of the given tile 
    for (i = 0; i < MAX_TILE_TEXTURES + 1; i++) {
  
        gridIndex = mainMap->textureToFirstGrid[i];
        
        // if this texture is used
        if (gridIndex != GRID_POSITION_NONE) {
            dl = renderTiles(dl, mainMap, gridIndex, i);
        }

    } 

    *dl++ = (Gfx)gsSPEndDisplayList();

    mainMap->mapState.totalVertexCount = mainMap->mapState.renderedVertexCount;
    
    return dl;
    
} 

//INCLUDE_ASM("asm/nonmatchings/system/map", buildTileRenderingCommands);

// setup modify vertex and triangle rendering commands to append to main display list
u16 buildTileRenderingCommands(Gfx* dl, MainMap* mainMap, TileRenderingInfo tileRenderingInfo[]) {
    
    u16 i = 0;
    u16 count = 0;
    
    u8 flags;
    
    do {

        // update texture coordinates for vertice
        if (tileRenderingInfo[i].flags & TILE_RENDERING_TEXTURED) {

            *dl++ = (Gfx)gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_ON); count++;
            *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA); count++;
            
            *dl++ = (Gfx)gsSPModifyVertex(tileRenderingInfo[i].vtxIndexOrR[0], G_MWO_POINT_ST, (tileRenderingInfo[i].textureSOrG[0] << 22) | (tileRenderingInfo[i].textureTOrB[0] << 6)); count++;
            
            *dl++ = (Gfx)gsSPModifyVertex(tileRenderingInfo[i].vtxIndexOrR[1], G_MWO_POINT_ST, (tileRenderingInfo[i].textureSOrG[1] << 22) | (tileRenderingInfo[i].textureTOrB[1] << 6)); count++;
            
            *dl++ = (Gfx)gsSPModifyVertex(tileRenderingInfo[i].vtxIndexOrR[2], G_MWO_POINT_ST, (tileRenderingInfo[i].textureSOrG[2] << 22) | (tileRenderingInfo[i].textureTOrB[2] << 6)); count++;

            // render quad with 2 triangles (add 4th vertex)
            if (tileRenderingInfo[i].flags & TILE_RENDERING_TWO_TRIANGLES) {

                *dl++ = (Gfx)gsSPModifyVertex(tileRenderingInfo[i].vtxIndexOrR[3], G_MWO_POINT_ST, (tileRenderingInfo[i].textureSOrG[3] << 22) | (tileRenderingInfo[i].textureTOrB[3] << 6)); count++;
                
            } 
        
        // render solid color for tile instead of using a texture
        } else {

            *dl++ = (Gfx)gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF); count++;
            *dl++ = (Gfx)gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0); count++;
    
            *dl++ = (Gfx)gsDPSetPrimColor(0, 0, tileRenderingInfo[i].vtxIndexOrR[0], tileRenderingInfo[i].textureSOrG[0], tileRenderingInfo[i].textureTOrB[0], 255); count++;
            
        } 
        
        if (tileRenderingInfo[i].flags & TILE_RENDERING_TWO_TRIANGLES) {
            
            *dl++ = (Gfx)gsSP2Triangles(
                (tileRenderingInfo[i].triangle1Bitfield & 0x7C00) >> 10, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x3E0) >> 5, 
                tileRenderingInfo[i].triangle1Bitfield & 0x1F, 
                (tileRenderingInfo[i].flags & 0xC) >> 2,  
                (tileRenderingInfo[i].triangle2Bitfield & 0x7C00) >> 10,
                (tileRenderingInfo[i].triangle2Bitfield & 0x3E0) >> 5,
                tileRenderingInfo[i].triangle2Bitfield & 0x1F,
                tileRenderingInfo[i].flags & 3); count++;

        } else {

            *dl++ = (Gfx)gsSP1Triangle(
                (tileRenderingInfo[i].triangle1Bitfield & 0x7C00) >> 10, 
                (tileRenderingInfo[i].triangle1Bitfield & 0x3E0) >> 5, 
                tileRenderingInfo[i].triangle1Bitfield & 0x1F, 
                (tileRenderingInfo[i].flags & 0xC) >> 2); count++;

        }

        *dl++ = (Gfx)gsDPPipeSync(); count++;

    } while (!(tileRenderingInfo[i++].flags & TILE_RENDERING_LAST));

    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", appendTileToDL);

Gfx* appendTileToDL(Gfx* dl, MainMap* mainMap, u16 tileIndex, f32 x, f32 y, f32 z) {

    u16 i;
    
    u32 count;
    
    Gfx* tempDl;

    count = setTileVertices(mainMap, tileIndex, x, y++, z);

    *dl++ = (Gfx)gsSPVertex(&tileVertices[gGraphicsBufferIndex][mainMap->mapState.startingVertex + mainMap->mapState.renderedVertexCount], mainMap->tiles[tileIndex].verticesPerTile, 0);
    
    mainMap->mapState.renderedVertexCount += count;

    // get and appends modify vertex and triangle commands
    tempDl = &mainMap->tileRenderingCommands[mainMap->tiles[tileIndex].renderingCommandsOffset];
    
    for (i = 0; i < mainMap->tiles[tileIndex].renderingCommandCount; i++) {
        *dl++ = *tempDl++;
    }

    return dl++;
    
}

// empty function 
void func_80038514(void) {}

//INCLUDE_ASM("asm/nonmatchings/system/map", setCoreMapObjects);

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

        mainMap->coreMapObjectsMetadata[i].firstObjectIndex = count;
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

//INCLUDE_ASM("asm/nonmatchings/system/map", setCoreMapObject);

void setCoreMapObject(CoreMapObject* coreMapObject, u8* data) {

    Swap16 swap;
    
    coreMapObject->flags = data[0];
    
    swap.byte[1] = data[1];
    swap.byte[0] = data[2];
    coreMapObject->coordinates.x = (s16)swap.halfword;

    swap.byte[1] = data[3];
    swap.byte[0] = data[4];
    coreMapObject->coordinates.y = (s16)swap.halfword;

    swap.byte[1] = data[5];
    swap.byte[0] = data[6];
    coreMapObject->coordinates.z = (s16)swap.halfword;


}

//INCLUDE_ASM("asm/nonmatchings/system/map", setCoreMapObjectsMetadata);

void setCoreMapObjectsMetadata(CoreMapObjectsMetadata* metadata, u8* data) {
    metadata->spriteIndex = data[0];
    metadata->repeatObjectCount = data[1];
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getCoreMapObjectPtrFromCount);

u8* getCoreMapObjectPtrFromCount(u16 objectCount, u8* ptr) {

    CoreMapObjectsMetadata metadata;
    u16 i;
    u8 repeatObjectCount;

    ptr++;

    for (i = 0; i < objectCount; i++) {
        
        metadata.spriteIndex = ptr[0];
        repeatObjectCount = ptr[1];
        
        ptr += 2;
        ptr += (repeatObjectCount *  7);
        
        metadata.repeatObjectCount = repeatObjectCount;
   
    }

    return ptr;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setTerrainQuad);
 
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

//INCLUDE_ASM("asm/nonmatchings/system/map", getCoreMapObjectTexturePtr);

inline u8* getCoreMapObjectTexturePtr(u16 spriteIndex, u32* textureIndex) {
    return (u8*)textureIndex + textureIndex[spriteIndex];
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getCoreMapObjectPalettePtr);

inline u8* getCoreMapObjectPalettePtr(u16 spriteIndex, u32* paletteIndex) {
    return (u8*)paletteIndex + paletteIndex[spriteIndex];
}

//INCLUDE_ASM("asm/nonmatchings/system/map", updateGroundObjects);

bool updateGroundObjects(u16 mapIndex) {

    bool result;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        
        if (!(mainMap[mapIndex].mapState.flags & MAP_GROUND_OBJECTS_LOADED)) {
            mainMap[mapIndex].mapState.flags |= MAP_GROUND_OBJECTS_LOADED;
            setGroundObjects(MAIN_MAP_INDEX);
        }

    }

    // never initialized; whoops
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", resetGroundObjectsLoaded);

bool resetGroundObjectsLoaded(u16 mapIndex) {
    
    bool result  = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        mainMap[mapIndex].mapState.flags &= ~MAP_GROUND_OBJECTS_LOADED;
        result = TRUE;
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getMapAdditionsMetadataPtrFromIndex);

u8* getMapAdditionsMetadataPtrFromIndex(u16 mapAdditionIndex, u8 *ptr) {

    u16 i;
    u32 size;
    u32 tileCount;
    
    // skip header
    ptr += 6;

    i = 0;

    while (i < mapAdditionIndex) {
            
        ptr += 2;
    
        size = *ptr++;

        tileCount = *ptr++;
        tileCount *= size;

        ptr += (tileCount * 2);
        
        i++;

        ptr += tileCount;
            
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

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapAdditionSequenceStep);

// called by func_800735FC
bool setMapAdditionSequenceStep(u16 mapIndex, u16 mapAdditionIndex, u16 step, u16 metadataIndex, u16 delay) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

        if (mapAdditionIndex < MAX_MAP_ADDITIONS && !(mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {

            if (step < MAX_MAP_ADDITION_STEPS) {
                mainMap[mapIndex].mapAdditions[mapAdditionIndex].modificationSequence[step] = metadataIndex;
                mainMap[mapIndex].mapAdditions[mapAdditionIndex].processingDelays[step] = delay;
                result = TRUE;
            }

        }

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", activateMapAddition);

bool activateMapAddition(u16 mapIndex, u16 mapAdditionIndex, bool loopFlag) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE && mapAdditionIndex < MAX_MAP_ADDITIONS) {

        if (!(mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {

            mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags = MAP_ADDITION_ACTIVE;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].processingTimer = 0;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].currentStep = 0;

            result = TRUE;

            if (loopFlag) {
                mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags = MAP_ADDITION_ACTIVE | MAP_ADDITION_LOOPING;
            }

        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", initializeMapAdditionAtPosition);

// used by unused entity function
bool initializeMapAdditionAtPosition(u16 mapIndex, u16 mapAdditionIndex, u8 x, u8 z) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE && mapAdditionIndex < MAX_MAP_ADDITIONS) {

        if (!(mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags & MAP_ADDITION_ACTIVE)) {
            
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags = 0;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].processingTimer = 0;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].currentStep = 0;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].x = x;
            mainMap[mapIndex].mapAdditions[mapAdditionIndex].z = z;

            mainMap[mapIndex].mapAdditions[mapAdditionIndex].flags |= (MAP_ADDITION_ACTIVE | MAP_ADDITION_OVERRIDE_POSITION);
            
            result = TRUE;

        }
        
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapAddition);

bool setStaticMapAddition(u16 mapIndex, u16 mapAdditionIndex) {

    bool result = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && mainMap[mapIndex].mapState.flags & MAP_ACTIVE) {

        updateGridsWithMapAdditions(MAIN_MAP_INDEX, mainMap[mapIndex].mapAdditions[mapAdditionIndex].modificationSequence[0], mainMap[mapIndex].mapAdditions[mapAdditionIndex].x, mainMap[mapIndex].mapAdditions[mapAdditionIndex].z, 0);
        result = TRUE;

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setMapAdditionIndexFromCoordinates);

bool setMapAdditionIndexFromCoordinates(u16 mapIndex, u16 mapAdditionIndex, u8 x, u8 z) {
    
    bool result  = FALSE;

    if (mapIndex == MAIN_MAP_INDEX && (mainMap[mapIndex].mapState.flags & MAP_ACTIVE)) {
        updateGridsWithMapAdditions(MAIN_MAP_INDEX, mainMap[mapIndex].mapAdditions[mapAdditionIndex].modificationSequence[0], x , z, MAP_ADDITION_OVERRIDE_POSITION);
        result = TRUE;
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setupCoreMapObjectSprites);

void setupCoreMapObjectSprites(MainMap* mainMap) {
    
    Vec3f tileCoordinates;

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

    u16 i, j, k;

    i = 0;

    while (i < mainMap->mapState.coreMapObjectsCount) {

        j = 0;
        k = mainMap->coreMapObjectsMetadata[i].firstObjectIndex;

        while (j < mainMap->coreMapObjectsMetadata[i].repeatObjectCount) {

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

            tileCoordinates = getTileCoordinates(mainMap, coordinateX - tileOffsetX, coordinateZ - tileOffsetZ);

            if (mainMap->visibilityGrid[(u8)tileCoordinates.z][(u8)tileCoordinates.x]) {

                texturePtr = getCoreMapObjectTexturePtr(mainMap->coreMapObjectsMetadata[i].spriteIndex, mainMap->coreMapObjectsTextures);
                palettePtr = getCoreMapObjectPalettePtr(mainMap->coreMapObjectsMetadata[i].spriteIndex, mainMap->coreMapObjectsPalettes);

                switch (coreMapObjects[k].flags & CORE_MAP_OBJECT_SCALE_MASK) {

                    case CORE_MAP_OBJECT_SCALE_1X:
                        scaleY = 1.0f;
                        scaleX = scaleY;
                        break;
                    
                    case CORE_MAP_OBJECT_SCALE_2X:
                        scaleY = 2.0f;
                        scaleX = scaleY;
                        break;

                    case CORE_MAP_OBJECT_SCALE_4X:
                        scaleY = 4.0f;
                        scaleX = scaleY;
                        break;

                    case CORE_MAP_OBJECT_SCALE_8X:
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

                        case CORE_MAP_OBJECT_ROTATION_45:
                            rotationY = (s32)(rotationY + 45.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_315:
                            rotationY = (s32)(rotationY + 315.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_270:
                            rotationY = (s32)(rotationY + 270.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_225:
                            rotationY = (s32)(rotationY + 225.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_180:
                            rotationY = (s32)(rotationY + 180.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_135:
                            rotationY = (s32)(rotationY + 135.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_90:
                            rotationY = (s32)(rotationY + 90.0f) % 360;
                            break;
                        case CORE_MAP_OBJECT_ROTATION_0:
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

                setBitmapTriangleWinding(bitmapIndex, FALSE);
                setBitmapAnchorAlignment(bitmapIndex, SPRITE_ANCHOR_CENTER, SPRITE_ANCHOR_NEGATIVE);
                setBitmapAxisMapping(bitmapIndex, SPRITE_BILLBOARD_XY);
                                        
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
            k++;
                
        } 

        i++;
        
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setupMapObjectSprites);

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
            
            // FIXME: fake
            tempF = mainMap->mapCameraView.viewOffset.z;
            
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

                screenWrapOffsetX = (s32)((screenWrapOffsetX - xPosition) / SCREEN_WD) * SCREEN_WD;
                screenWrapOffsetZ = (s32)((screenWrapOffsetZ - zPosition) / SCREEN_HT) * SCREEN_HT;

                xPosition = (s32)xPosition + screenWrapOffsetX;
                yPosition = (s32)yPosition;
                zPosition = (s32)zPosition + screenWrapOffsetZ;

            }
        
            tempF = mainMap->mapCameraView.viewOffset.y;
            flags = mainMap->mapObjects[i].flags & MAP_OBJECT_BOBBING;

            // FIXME: likely fake
            do {
                
                yPosition += tempF;
                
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
                
            } while (0);
        
            setSpriteViewSpacePosition(mainMap->mapObjects[i].spriteIndex, xPosition, yPosition, zPosition);
            
            if (mainMap->mapObjects[i].yRotationOffset != MAP_OBJECT_NO_ROTATION) {
                setSpriteRotation(mainMap->mapObjects[i].spriteIndex, mainMap->mapGlobals.rotation.x, mainMap->mapGlobals.rotation.y + mainMap->mapObjects[i].yRotationOffset, mainMap->mapGlobals.rotation.z);
            }
            
            setSpriteColor(mainMap->mapObjects[i].spriteIndex, mainMap->mapGlobals.currentRGBA.r, mainMap->mapGlobals.currentRGBA.g, mainMap->mapGlobals.currentRGBA.b, mainMap->mapGlobals.currentRGBA.a);
            setBilinearFiltering(mainMap->mapObjects[i].spriteIndex, TRUE);
        
        }
    
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", setupWeatherSprites);

void setupWeatherSprites(MainMap* mainMap) {

    u16 i;

    s16 randomX;
    s32 screenEdgeX;
    s16 randomZ;
    s32 screenEdgeZ;
    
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
                    startSpriteAnimation(mainMap->weatherSprites[i].spriteIndex, mainMap->weatherSprites[i].animationIndex, SPRITE_ANIMATION_MODE_LOOP);
                    
                    mainMap->weatherSprites[i].flags |= MAP_WEATHER_SPRITE_ANIMATION_STARTED;
                    
                    randomX = getRandomNumberInRange(0, SCREEN_WD);
                    screenEdgeX = (((mainMap->mapCameraView.cameraTileX - (mainMap->mapGrid.mapWidth / 2)) * mainMap->mapGrid.tileSizeX)) - (SCREEN_WD / 2);

                    mainMap->weatherSprites[i].coordinates.x = randomX + screenEdgeX;
                        
                    mainMap->weatherSprites[i].coordinates.y = 0;
                    
                    randomZ = getRandomNumberInRange(0, SCREEN_HT);
                    screenEdgeZ = (((mainMap->mapCameraView.cameraTileZ - (mainMap->mapGrid.mapHeight / 2)) * mainMap->mapGrid.tileSizeZ)) - (SCREEN_HT / 2);
                    
                    mainMap->weatherSprites[i].coordinates.z = randomZ + screenEdgeZ;
                    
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

//INCLUDE_ASM("asm/nonmatchings/system/map", processMapSceneNode);

void processMapSceneNode(u16 mapIndex, Gfx* dl) {

    u16 sceneNodeIndex = addSceneNode(dl, (0x8 | SCENE_NODE_UPDATE_ROTATION));
    
    addSceneNodePosition(sceneNodeIndex, mainMap[mapIndex].mapGlobals.translation.x + mainMap[mapIndex].mapCameraView.viewOffset.x, 
        mainMap[mapIndex].mapGlobals.translation.y + mainMap[mapIndex].mapCameraView.viewOffset.y, 
        mainMap[mapIndex].mapGlobals.translation.z + mainMap[mapIndex].mapCameraView.viewOffset.z);

    addSceneNodeScaling(sceneNodeIndex, mainMap[mapIndex].mapGlobals.scale.x, mainMap[mapIndex].mapGlobals.scale.y, mainMap[mapIndex].mapGlobals.scale.z);
    
    addSceneNodeRotation(sceneNodeIndex, mainMap[mapIndex].mapGlobals.rotation.x, mainMap[mapIndex].mapGlobals.rotation.y, mainMap[mapIndex].mapGlobals.rotation.z);

}

//INCLUDE_ASM("asm/nonmatchings/system/map", processMapAdditions);

void processMapAdditions(u16 mapIndex) {

    bool mapAdditionAdded = FALSE;
    bool done = FALSE;
    u16 i = 0;

    do {

        if ((mainMap[mapIndex].mapAdditions[i].flags & MAP_ADDITION_ACTIVE) && !done) {
        
            do {

                if (mainMap[mapIndex].mapAdditions[i].processingTimer == 0) { 

                    if (mainMap[mapIndex].mapAdditions[i].modificationSequence[mainMap[mapIndex].mapAdditions[i].currentStep] != MAP_ADDITION_SEQUENCE_END) {
 
                        updateGridsWithMapAdditions(mapIndex, mainMap[mapIndex].mapAdditions[i].modificationSequence[mainMap[mapIndex].mapAdditions[i].currentStep], mainMap[mapIndex].mapAdditions[i].x, mainMap[mapIndex].mapAdditions[i].z, mainMap[mapIndex].mapAdditions[i].flags & MAP_ADDITION_OVERRIDE_POSITION);
                        mapAdditionAdded = TRUE;
                        
                    } else {
                        
                        if (mainMap[mapIndex].mapAdditions[i].flags & MAP_ADDITION_LOOPING) {
                            
                            mainMap[mapIndex].mapAdditions[i].processingTimer = 0;
                            mainMap[mapIndex].mapAdditions[i].currentStep = 0;
                            
                            updateGridsWithMapAdditions(mapIndex, mainMap[mapIndex].mapAdditions[i].modificationSequence[mainMap[mapIndex].mapAdditions[i].currentStep], mainMap[mapIndex].mapAdditions[i].x, mainMap[mapIndex].mapAdditions[i].z, mainMap[mapIndex].mapAdditions[i].flags & MAP_ADDITION_OVERRIDE_POSITION);
                            mapAdditionAdded = TRUE;
                            
                        } else {
                            mainMap[mapIndex].mapAdditions[i].flags &= ~MAP_ADDITION_ACTIVE;
                        }

                    }
                }
                
                if (mainMap[mapIndex].mapAdditions[i].processingTimer >= mainMap[mapIndex].mapAdditions[i].processingDelays[mainMap[mapIndex].mapAdditions[i].currentStep]) {

                    mainMap[mapIndex].mapAdditions[i].currentStep++;
                    
                    if (mainMap[mapIndex].mapAdditions[i].currentStep == MAX_MAP_ADDITION_STEPS) {
                        mainMap[mapIndex].mapAdditions[i].flags &= ~MAP_ADDITION_ACTIVE;
                        done = TRUE;
                    } 

                    mainMap[mapIndex].mapAdditions[i].processingTimer = 0;
                     
                } else {
                    mainMap[mapIndex].mapAdditions[i].processingTimer++;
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

//INCLUDE_ASM("asm/nonmatchings/system/map", updateMapGraphics);

void updateMapGraphics(void) {

    u16 startingCount = 0;
    u16 i;
    
    Gfx *dl = mapDisplayList[gGraphicsBufferIndex];
    Gfx *dlStartingPosition;
    
    // FIXME: unused, but the stack space is needed
    Vec3f vec;
    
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

    if (dl - mapDisplayList[gGraphicsBufferIndex] >= 6912) {
        __assert("EX", "s:/system/map.c", 3912);
    }

}

//INCLUDE_ASM("asm/nonmatchings/system/map", prepareGroundObjectBitmap);

inline Gfx* prepareGroundObjectBitmap(Gfx* dl, GroundObjectBitmap* sprite) {
    
    *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
    *dl++ = (Gfx)gsDPSetRenderMode(G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    *dl++ = (Gfx)gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    *dl++ = (Gfx)gsDPSetTextureFilter(G_TF_BILERP);

    return loadBitmapTexture(dl++, (BitmapObject*)sprite, 0, sprite->height);
    
}
 
//INCLUDE_ASM("asm/nonmatchings/system/map", renderGroundObject);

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
 
    *dl++ = (Gfx)gsSPVertex(&groundObjectVertices[gGraphicsBufferIndex][vtxIndex][0], 4, 0);
    
    *dl++ = (Gfx)gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0);
    *dl++ = (Gfx)gsDPPipeSync();
    *dl++ = (Gfx)gsSPEndDisplayList();
    
    return dl++;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", getGroundObjectWorldPosition);

Vec3f getGroundObjectWorldPosition(u16 mapIndex, u8 x, u8 z) {

    Vec3f vec;

    vec.x = (((f32)x * mainMap[mapIndex].mapGrid.tileSizeX) - mainMap[mapIndex].mapState.mapOriginX) + (mainMap[mapIndex].mapGrid.tileSizeX / 2);
    vec.z = (((f32)z * mainMap[mapIndex].mapGrid.tileSizeZ) - mainMap[mapIndex].mapState.mapOriginZ) + (mainMap[mapIndex].mapGrid.tileSizeZ / 2);
    
    vec.y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, vec.x, vec.z);
    
    if (x < mainMap[mapIndex].groundObjects.x || z < mainMap[mapIndex].groundObjects.z || x >= mainMap[mapIndex].groundObjects.x + GROUND_OBJECT_GRID_WIDTH || z >= mainMap[mapIndex].groundObjects.z + GROUND_OBJECT_GRID_HEIGHT) {
        vec.y = MAP_POSITION_INVALID_Y;
    }
    
    return vec;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/map", addGroundObjectToSceneGraph);

inline void addGroundObjectToSceneGraph(MainMap* map, f32 worldX, f32 worldY, f32 worldZ, f32 cameraX, f32 cameraZ, Gfx* dl) {

    Vec3f vec;
    
    f32 x = (worldX + map->mapState.mapOriginX + map->mapCameraView.viewOffset.x) - cameraX;
    f32 y = worldY + map->mapCameraView.viewOffset.y;
    f32 z = (worldZ + map->mapState.mapOriginZ + map->mapCameraView.viewOffset.z) - cameraZ;

    addSceneNodePosition(addSceneNode(dl, 8), x, y, z);

}

//INCLUDE_ASM("asm/nonmatchings/system/map", renderGroundObjects);

void renderGroundObjects(MainMap* mainMap) {

    // FIXME
    Vec3f unused1;
    Vec2f unused2;

    Vec3f position;
    Vec2f camera; // x, z

    Gfx* dl;
    Gfx* startingPositionDl;

    u16 i;
    u16 count;
    u16 gridIndex;
    u32 index;

    s16 gridOriginX;
    s16 gridOriginZ;
    
    camera.x = mainMap->mapCameraView.cameraTileX * mainMap->mapGrid.tileSizeX;

    // FIXME: dead code
    index = gGraphicsBufferIndex;
    
    if (index) {
        camera.y = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;
    } else {
        camera.y = mainMap->mapCameraView.cameraTileZ * mainMap->mapGrid.tileSizeZ;
    }

    gridOriginX = mainMap->mapGrid.tileSizeX;
    gridOriginX = (-(mainMap->mapGrid.mapWidth * mainMap->mapGrid.tileSizeX) / 2) 
         + (gridOriginX * mainMap->groundObjects.x) - (mainMap->mapGrid.tileSizeX / 2);

    gridOriginZ = mainMap->mapGrid.tileSizeZ;
    gridOriginZ = ((-(mainMap->mapGrid.mapHeight * mainMap->mapGrid.tileSizeZ) / 2) 
         + (gridOriginZ * mainMap->groundObjects.z)) - (mainMap->mapGrid.tileSizeZ / 2);

    count = 0;
    
    dl = groundObjectBitmapsDisplayList[index];

     if (mainMap->groundObjects.y) {

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {

             if (mainMap->groundObjects.spriteIndexToFirstGrid[i] != GRID_POSITION_NONE) {

                 startingPositionDl = dl;
                 
                 dl = prepareGroundObjectBitmap(dl, &mainMap->groundObjectBitmaps[i]);

                 gridIndex = mainMap->groundObjects.spriteIndexToFirstGrid[i];

                 do {

                     if (mainMap->visibilityGrid[gridIndexToTileIndexZ[gridIndex] + mainMap->groundObjects.z][gridIndexToTileIndexX[gridIndex] + mainMap->groundObjects.x]) {

                         dl = renderGroundObject(dl, mainMap, &mainMap->groundObjectBitmaps[i], count);

                         addGroundObjectToSceneGraph(mainMap, 
                            gridOriginX + (gridIndexToTileIndexX[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.x, 
                            mainMap->groundObjects.y + mainMap->groundObjectBitmaps[i].coordinates.y, 
                            gridOriginZ + (gridIndexToTileIndexZ[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.z, 
                            camera.x, camera.y, startingPositionDl);
                         
                         count++;

                         startingPositionDl = dl;
                         
                     }
                     
                     gridIndex = mainMap->groundObjects.nextGridPosition[gridIndex];
                     
                 } while (gridIndex != GRID_POSITION_NONE);
 
             }
            
        }
            
    } else {

        for (i = 0; i < MAX_GROUND_OBJECTS; i++) {

             if (mainMap->groundObjects.spriteIndexToFirstGrid[i] != GRID_POSITION_NONE) {

                 startingPositionDl = dl;
                 
                 dl = prepareGroundObjectBitmap(dl, &mainMap->groundObjectBitmaps[i]);
                
                gridIndex = mainMap->groundObjects.spriteIndexToFirstGrid[i];

                do {

                    if (mainMap->visibilityGrid[gridIndexToTileIndexZ[gridIndex] + mainMap->groundObjects.z][gridIndexToTileIndexX[gridIndex] + mainMap->groundObjects.x]) {
                    
                        dl = renderGroundObject(dl, mainMap, &mainMap->groundObjectBitmaps[i], count);

                        position.x = gridOriginX + (gridIndexToTileIndexX[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.x - 0.0f;
                        position.z = gridOriginZ + (gridIndexToTileIndexZ[gridIndex] * 32) + mainMap->groundObjectBitmaps[i].coordinates.z - 4.0f;
                         
                        position.y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, 
                            position.x,
                            position.z); 

                        addGroundObjectToSceneGraph(mainMap, 
                            position.x, 
                            position.y, 
                            position.z, 
                            camera.x, camera.y, startingPositionDl);
                        
                         count++;

                         startingPositionDl = dl;
                        
                    }
                    
                    gridIndex = mainMap->groundObjects.nextGridPosition[gridIndex];
                    
                } while (gridIndex != GRID_POSITION_NONE);

             }

        }
        
    }
    
    if (dl - groundObjectBitmapsDisplayList[gGraphicsBufferIndex] >= 4096) {
        __assert("EX", "s:/system/map.c", 4221);
    }
    
}


//INCLUDE_RODATA("asm/nonmatchings/systemmap", D_8011EDD8);