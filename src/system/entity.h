#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "common.h"

#include "system/globalSprites.h"

#define MAX_ENTITIES 49
#define MAX_ENTITY_ASSETS 102

/* flags */
#define ENTITY_ACTIVE 1
#define ENTITY_MOVEMENT_DISABLED 2
#define ENTITY_INITIALIZED 0x4
#define ENTITY_IS_CURRENTLY_ANIMATED 0x8
#define ENTITY_ANIMATION_TRACKS_DIRECTION 0x10
#define ENTITY_CAMERA_TRACKING 0x20
#define ENTITY_PAUSED 0x40 
#define ENTITY_Y_MOVEMENT 0x80
#define ENTITY_MAP_SPACE_INDEPENDENT 0x100
#define ENTITY_TRACKING_ACTIVE 0x200
#define ENTITY_NON_COLLIDABLE 0x400
#define ENTITY_TOUCHING_GROUND 0x800 // used by item entities
#define ENTITY_LOAD_PENDING 0x1000
#define ENTITY_PALETTE_SET 0x2000
#define ENTITY_COLLISION_EXEMPT 0x4000
#define ENTITY_SINGLE_COLLISION_CHECK 0x8000

#define ENTITY_ASSET_ACTIVE 1
#define ENTITY_ASSET_IS_TYPE_1_SPRITE 2

/* sentinels */
#define NO_ENTITY 0xFFFF
#define NO_SHADOW_SPRITE 0xFF

/* tracking modes; 0-7 = attachment offset rotated by that direction instead of the target's */
#define TRACKING_MODE_MATCH_DIRECTION 0xFE // offset rotates with the target, and its direction is copied
#define TRACKING_MODE_ROTATE_OFFSET 0xFF // offset rotates with the target

/* animation script values */
#define ENTITY_ANIMATION_OFFSET_MASK 0x1FFF
#define ENTITY_ANIMATION_TYPE_MASK 0x6000

/* terrain collision flags; sides relative to the movement direction */
#define TERRAIN_COLLISION_LEFT 0x2
#define TERRAIN_COLLISION_RIGHT 0x20
#define TERRAIN_COLLISION_FRONT_LEFT 0xF00
#define TERRAIN_COLLISION_FRONT_RIGHT 0xF000
#define TERRAIN_COLLISION_LEFT_MASK 0xF0F
#define TERRAIN_COLLISION_RIGHT_MASK 0xF0F0
#define TERRAIN_COLLISION_FRONT_MASK 0xFF00

typedef struct {
	u16 animationIndex;
	u16 nextAnimationIndex;
} AnimationIndices;

// 0x801FC160
typedef struct {
	u8 *vaddrTexture1; // 00
	u8 *vaddrTexture2; // 04
	u16 *vaddrPalette;  // 08
	AnimationFrameMetadata *vaddrAnimationMetadata; // 0C
	u32 *vaddrTextureToPaletteLookup; // 10
	u32 *vaddrSpritesheetIndex; // 14
	Vec3f attachmentOffset; // 18-20
	u16 targetEntityIndex; // 24, for tracking one sprite to another (holdable items, expression bubbles, etc.)
	u8 trackingMode; // 26
	Vec3f coordinates; // 28-30
	Vec3f movementVector; // 34-3C
	Vec3f viewSpacePosition;
	f32 speed;
	u16 entityAssetIndex; // 0x50
	u16 globalSpriteIndex;
	AnimationIndices animationIndices; // 0x54-0x58
	u16 entityCollidedWithIndex; 
	u16	buttonPressed;
	u16 collision; // 0x5C
	u16 proximityEntityIndex; // entity in proximity that did not press the button; used by animals
	u16 shadowSpriteIndex; // 0x60;
	u16 paletteIndex;
	s16 yOffset;
	u8 unk_66;
	u8 direction;  // 0x67
	bool applyWorldTransform; // 0x68
	u16 flags; // 0x6A
} Entity;

// 0x801584F0
typedef struct {
	u16 *animationScripts; /* 0x00 */ // data from 80119750-8011BCA0, related to animation; updateEntities
	void *romTextureStart; /* 0x04 */
	void *romTextureEnd; /* 0x08 */
	void *romAssetsIndexStart; /* 0x0C */
	void *romAssetsIndexEnd; /* 0x10 */
	void *romSpritesheetIndexStart; /* 0x14 */
	void *romSpritesheetIndexEnd; /* 0x18 */
	u16 spriteWidth; /* 0x1C */
	u16 spriteHeight; /* 0x1E */
	u8 collisionBufferX; /* 0x20 */
	u8 collisionBufferY; /* 0x21 */
	u8 shadowSpriteIndex; /* 0x22 */
	u16 flags; /* 0x24 */ // bit 2 = asset type
} EntityAssetDescriptor;

// 0x8016FFF8
// ci4 asset layout
typedef struct {
	void *romTextureStart;
	void *romTextureEnd;
	void *romAssetsIndexStart;
	void *romAssetsIndexEnd;
	void *vaddrSpritesheet;
	void *vaddrPalette;
	void *vaddrAnimationMetadata;
	void *vaddrTextureToPaletteLookup;
	u16 animationIndex;
	u16 frameIndex;
} ShadowSpriteDescriptor;

extern void initializeEntities(void);
extern bool initializeEntityAsset(u16 entityAssetIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, u8 isType1Sprite, u8 shadowSpriteIndex, u16* animationScripts);
extern bool initializeEntity(u16 entityIndex, u16 globalSpriteIndex, u16 shadowSpriteIndex, u8* vaddrTexture1, u8* vaddrTexture2, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u32* vaddrSpritesheetIndex);
extern bool initializeAnimalEntity(u16 index, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u32* vaddrSpritesheetIndex);
extern bool loadEntity(u16 index, u16 entityAssetIndex, u8 applyWorldTransform);      
extern void loadAllPendingEntities(void);
extern bool initializeShadowSprite(u16 index, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32* vaddrSpritesheet, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u16 animationIndex, u8 frameIndex);           
extern bool setEntityAttachmentOffset(u16 entityIndex, s16 x, s16 y, s16 z);
extern bool setMainMapIndex(u16 mapIndex);     
extern bool setEntityColor(u16 index, u8 r, u8 g, u8 b, u8 a);        
extern bool setEntityTrackingTarget(u16 index, u16 targetEntityIndex, u16 trackingMode);             
extern bool setEntityShadow(u16 index, u8 shadowSpriteIndex);
extern bool updateEntityRGBA(u16 entityIndex, u8 r, u8 g, u8 b, u8 a, s16 rate);
extern bool setEntityAnimation(u16 index, u16 animationIndex); 
extern bool setEntityDirection(u16 index, u8 direction);   
extern void pauseEntities();    
extern void unpauseEntities();               
extern void rotateAllEntities(s16 rotationDelta); 
extern void setEntitiesRGBA(u8 r, u8 g, u8 b, u8 a);               
extern void setEntitiesRGBAWithTransition(u8 r, u8 g, u8 b, u8 a, s16 rate);
extern bool deactivateEntity(u16 index);      
extern bool setEntityCoordinates(u16 entityIndex, f32 x, f32 y, f32 z);   
extern void pauseAllEntityLoads();
extern bool unpauseEntity(u16 index); 
extern bool pauseEntity(u16 index);
extern bool setEntityMapSpaceIndependent(u16 index, bool flag);  
extern bool checkEntityMapSpaceDependent(u16 entityIndex);
extern bool setEntityMovementVector(u16 entityIndex, f32 x, f32 y, f32 z, f32 speed);           
extern bool checkEntityAnimationStateChanged(u16 index); 
extern bool setEntityPaletteIndex(u16 entityIndex, u16 paletteIndex);
extern bool setCameraTrackingEntity(u16 entityIndex, u16 flag);
extern bool setEntityCollisionBuffers(u16 entityIndex, u8 xValue, u8 yValue);
extern bool setEntitySpriteDimensions(u16 entityAssetIndex, u8 spriteWidth, u8 spriteHeight);
extern bool setEntityYMovement(u16 entityIndex, bool flag);                                                   
extern bool checkEntityPaused(u16 entityIndex);        
extern void updateEntities(void);                          
extern bool setEntityCollidable(u16 index, u8 flag);                            
extern bool setEntityTracksCollisions(u16 index, u8 flag);                            
extern bool enableEntityMovement(u16 index, u8 flag);         
extern u16 checkEntityProximity(u16 entityIndex, f32 x, f32 z, u16 buttonPressed);
extern u8 getLevelInteractionIndexFromEntityPosition(u16 entityIndex, f32 x, f32 z);     
extern u16 getAnimationOffsetFromScript(u16* ptr, u16 offset);  
extern Vec3f getEntityRelativeGroundObjectCoords(u16 entityIndex, f32 x, f32 z);                  
extern bool setEntityHandlesMultipleCollisions(u16 index, u8 flag);
extern Vec3f getEntityTileCoordinates(u16 index);    
extern u8 detectEntityOverlap(Entity* entity, u16 entityIndex, f32 deltaX, f32 deltaZ, u16 collisionWidth, u16 collisionHeight);
extern bool checkEntityShouldPlaySoundEffect(u16 entityIndex);   
extern bool checkTerrainCollisionInDirection(u16 entityIndex, s16 z, u8 direction);        
extern Vec3f projectEntityPosition(u16 entityIndex, s16 z, u8 direction);
extern bool setEntityDirectionalAnimation(u16 entityIndex, u16 animationIndex);

extern Entity entities[MAX_ENTITIES];
extern EntityAssetDescriptor entityAssetDescriptors[MAX_ENTITY_ASSETS];

#endif