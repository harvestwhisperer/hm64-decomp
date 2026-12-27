#include "common.h"

#include "system/entity.h"

#include "system/controller.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"

#include "game/npc.h"

#include "mainproc.h"

#include "data/animation/entityAnimationScripts/entityAnimationScripts.h"

// bss
Entity entities[MAX_ENTITIES];
EntityAssetDescriptor entityAssetDescriptors[MAX_ENTITY_ASSETS];
ShadowSpriteDescriptor shadowSpriteDescriptors[3];

// forward declarations
Vec3f getEntityRelativeTilePosition(u16, f32, f32);  
u16 checkTerrainMovementCollision(Entity*, f32, f32, u8); 
u8 detectEntityOverlap(Entity*, u16, f32, f32, u16, u16);
void updateEntityPhysics(u16);

//INCLUDE_ASM("asm/nonmatchings/system/entity", initializeEntities);

void initializeEntities(void) {
    
    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        entities[i].flags = 0;
        entities[i].globalSpriteIndex = 0;
        entities[i].animationIndices.animationIndex = 0;
        entities[i].animationIndices.nextAnimationIndex = 0xFFFF;
        entities[i].direction = 0;
        entities[i].entityCollidedWithIndex = NO_ENTITY;
        entities[i].buttonPressed = 0;
        entities[i].collision = NO_ENTITY;
        entities[i].coordinates.x = 0;
        entities[i].coordinates.y = 0;
        entities[i].coordinates.z = 0;
        entities[i].movementVector.x = 0;
        entities[i].movementVector.y = 0;
        entities[i].movementVector.z = 0;
        entities[i].speed = 0.0f;
        entities[i].yOffset = 0;
        entities[i].paletteIndex = 0;
 
    }
    
    for (i = 0; i < MAX_ENTITIES; i++) {
        entityAssetDescriptors[i].collisionBufferX = 0;
        entityAssetDescriptors[i].collisionBufferY = 0;
        entityAssetDescriptors[i].spriteWidth = 0;
        entityAssetDescriptors[i].spriteHeight = 0;
        entityAssetDescriptors[i].flags = 0; 
    } 
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", initializeEntityAsset);

bool initializeEntityAsset(u16 entityAssetIndex, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, u8 isType1Sprite, u8 shadowSpriteIndex, u16* animationScripts) {

    bool result = FALSE;

    if (entityAssetIndex < MAX_ENTITY_ASSETS) {

        if (!(entityAssetDescriptors[entityAssetIndex].flags & ENTITY_ASSET_ACTIVE)) {

            entityAssetDescriptors[entityAssetIndex].romTextureStart = romTextureStart;
            entityAssetDescriptors[entityAssetIndex].romTextureEnd = romTextureEnd;
            entityAssetDescriptors[entityAssetIndex].romAssetsIndexStart = romAssetsIndexStart;
            entityAssetDescriptors[entityAssetIndex].romAssetsIndexEnd = romAssetsIndexEnd;
            entityAssetDescriptors[entityAssetIndex].romSpritesheetIndexStart = romSpritesheetIndexStart;
            entityAssetDescriptors[entityAssetIndex].romSpritesheetIndexEnd = romSpritesheetIndexEnd;
            entityAssetDescriptors[entityAssetIndex].shadowSpriteIndex = shadowSpriteIndex;
            entityAssetDescriptors[entityAssetIndex].animationScripts = animationScripts;

            entityAssetDescriptors[entityAssetIndex].collisionBufferX = 0;
            entityAssetDescriptors[entityAssetIndex].collisionBufferY = 0;

            entityAssetDescriptors[entityAssetIndex].spriteWidth = 0;
            entityAssetDescriptors[entityAssetIndex].spriteHeight = 0;

            entityAssetDescriptors[entityAssetIndex].flags = ENTITY_ASSET_ACTIVE;

            if (isType1Sprite) {
                entityAssetDescriptors[entityAssetIndex].flags = (ENTITY_ASSET_ACTIVE | ENTITY_ASSET_IS_TYPE_1_SPRITE);
            }
            
            result = TRUE;
            
        }
    }
    
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", initializeSpriteInstance);

bool initializeEntity(u16 entityIndex, u16 globalSpriteIndex, u16 shadowSpriteIndex, u8* vaddrTexture1, u8* vaddrTexture2, 
    u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u32* vaddrSpritesheetIndex) {

    bool set = FALSE;
    
    if (entityIndex < MAX_ENTITIES) {

        if (!(entities[entityIndex].flags & ENTITY_ACTIVE)) {

            entities[entityIndex].flags = ENTITY_ACTIVE;

            entities[entityIndex].globalSpriteIndex = globalSpriteIndex;
            entities[entityIndex].shadowSpriteIndex = shadowSpriteIndex;

            entities[entityIndex].vaddrTexture1 = vaddrTexture1;
            entities[entityIndex].vaddrTexture2 = vaddrTexture2;
            entities[entityIndex].vaddrPalette = vaddrPalette;
            entities[entityIndex].vaddrAnimationMetadata = vaddrAnimationMetadata;
            entities[entityIndex].vaddrSpritesheetIndex = vaddrSpritesheetIndex;
            entities[entityIndex].vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

            entities[entityIndex].coordinates.x = 0;
            entities[entityIndex].coordinates.y = 0;
            entities[entityIndex].coordinates.z = 0;

            entities[entityIndex].movementVector.x = 0;
            entities[entityIndex].movementVector.y = 0;
            entities[entityIndex].movementVector.z = 0;

            entities[entityIndex].speed = 0;

            entities[entityIndex].entityCollidedWithIndex = NO_ENTITY;

            entities[entityIndex].yOffset = 0;
        
            set = TRUE;
            
        }
    }

    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", initializeAnimalEntity);

bool initializeAnimalEntity(u16 index, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u32* vaddrSpritesheetIndex) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        result = TRUE;

        entities[index].vaddrSpritesheetIndex = vaddrSpritesheetIndex;

        entities[index].flags = ENTITY_ACTIVE;

        entities[index].vaddrPalette = vaddrPalette;
        entities[index].vaddrAnimationMetadata = vaddrAnimationMetadata;
        entities[index].vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;

        entities[index].coordinates.x = 0;
        entities[index].coordinates.y = 0;
        entities[index].coordinates.z = 0;

        entities[index].movementVector.x = 0;
        entities[index].movementVector.y = 0;
        entities[index].movementVector.z = 0;

        entities[index].speed = 0.0f;
        entities[index].entityCollidedWithIndex = NO_ENTITY;
        entities[index].yOffset = 0;
        
    }

    return result;
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", forceDeactivateEntity);

// unused; deactivate sprite without checking flags
bool forceDeactivateEntity(u16 index) {

    bool result = FALSE;
    
    if (index < MAX_ENTITIES) {
        
        entities[index].flags = 0;

        deactivateSprite(entities[index].globalSpriteIndex);
        
        if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
            deactivateSprite(entities[index].shadowSpriteIndex);
        }
        
        result = TRUE;
    
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", deactivateSprite);
 
void deactivateSprites(void) {

    u16 i = 0;
    u16 temp;

    while (i < MAX_ENTITIES) {

        temp = i;

        if (temp < MAX_ENTITIES) {

            entities[i].flags = 0;
        
            deactivateSprite(entities[i].globalSpriteIndex);
            
            // toggle flag on shadow sprite
            if (entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                deactivateSprite(entities[i].shadowSpriteIndex);
            } 
        }
        
        i++;
      
    }
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", loadEntity);

bool loadEntity(u16 index, u16 entityAssetIndex, bool applyWorldTransform) {

    bool result = FALSE;
    
    if (index < MAX_ENTITIES) {
        
        if (entities[index].flags & ENTITY_ACTIVE) {

            entities[index].entityAssetIndex = entityAssetIndex;
            entities[index].applyWorldTransform = applyWorldTransform;

            if (entityAssetDescriptors[entities[index].entityAssetIndex].flags & ENTITY_ASSET_IS_TYPE_1_SPRITE) {

                dmaSprite(entities[index].globalSpriteIndex, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romTextureStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romTextureEnd, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romAssetsIndexStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romAssetsIndexEnd, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romSpritesheetIndexStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romSpritesheetIndexEnd, 
                    entities[index].vaddrTexture1,
                    entities[index].vaddrTexture2,
                    entities[index].vaddrPalette,
                    entities[index].vaddrAnimationMetadata,
                    entities[index].vaddrTextureToPaletteLookup,
                    entities[index].vaddrSpritesheetIndex,
                    1,
                    entities[index].applyWorldTransform                    
                    );
                
            } else {
                
                dmaSprite(entities[index].globalSpriteIndex, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romTextureStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romTextureEnd, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romAssetsIndexStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romAssetsIndexEnd, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romSpritesheetIndexStart, 
                    entityAssetDescriptors[entities[index].entityAssetIndex].romSpritesheetIndexEnd, 
                    entities[index].vaddrTexture1,
                    NULL,
                    entities[index].vaddrPalette,
                    entities[index].vaddrAnimationMetadata,
                    entities[index].vaddrTextureToPaletteLookup,
                    NULL,
                    entityAssetDescriptors[entities[index].entityAssetIndex].flags & ENTITY_ASSET_IS_TYPE_1_SPRITE == TRUE,
                    entities[index].applyWorldTransform                    
                    );
                
            }

            if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                
                dmaSprite(entities[index].shadowSpriteIndex, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].romTextureStart, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].romTextureEnd, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].romAssetsIndexStart, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].romAssetsIndexEnd, 
                    NULL, 
                    NULL, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].vaddrSpritesheet, 
                    NULL, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].vaddrPalette, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].vaddrAnimationMetadata, 
                    shadowSpriteDescriptors[entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex].vaddrTextureToPaletteLookup, 
                    NULL, 
                    NULL, 
                    entities[index].applyWorldTransform
                    );

                setSpriteBlendMode(entities[index].shadowSpriteIndex, SPRITE_BLEND_ALPHA_MODULATED);
            
            }

            entities[index].animationIndices.nextAnimationIndex = 0xFFFF;
            entities[index].flags |= ENTITY_INITIALIZED;

            setBilinearFiltering(entities[index].globalSpriteIndex, TRUE);
            setEntityMovementVector(index, 0.0f, 0.0f, 0.0f, 0.0f);
            setEntityColor(index, currentMapLightingRGBA.r, currentMapLightingRGBA.g, currentMapLightingRGBA.b, currentMapLightingRGBA.a);

            if (!(checkMapRGBADone(mapControllers[gMainMapIndex].mainMapIndex))) {
 
                updateEntityRGBA(index, 
                    mainMap[mapControllers[gMainMapIndex].mainMapIndex].mapGlobals.targetRGBA.r, 
                    mainMap[mapControllers[gMainMapIndex].mainMapIndex].mapGlobals.targetRGBA.g, 
                    mainMap[mapControllers[gMainMapIndex].mainMapIndex].mapGlobals.targetRGBA.b, 
                    mainMap[mapControllers[gMainMapIndex].mainMapIndex].mapGlobals.targetRGBA.a, 
                    mainMap[mapControllers[gMainMapIndex].mainMapIndex].mapState.RGBARate);
                
            }
            
            result = TRUE;
            
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", initializeShadowSprite);

bool initializeShadowSprite(u16 index, u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32* vaddrSpritesheet, u16* vaddrPalette, AnimationFrameMetadata* vaddrAnimationMetadata, u32* vaddrTextureToPaletteLookup, u16 animationIndex, u8 frameIndex) {

    bool result = FALSE;
    
    if (index < MAX_SHADOW_SPRITES) {
        result = TRUE;
        shadowSpriteDescriptors[index].romTextureStart = romTextureStart;
        shadowSpriteDescriptors[index].romTextureEnd = romTextureEnd;
        shadowSpriteDescriptors[index].romAssetsIndexStart = romAssetsIndexStart;
        shadowSpriteDescriptors[index].romAssetsIndexEnd = romAssetsIndexEnd;
        shadowSpriteDescriptors[index].vaddrSpritesheet = vaddrSpritesheet;
        shadowSpriteDescriptors[index].vaddrPalette = vaddrPalette;
        shadowSpriteDescriptors[index].vaddrAnimationMetadata = vaddrAnimationMetadata;
        shadowSpriteDescriptors[index].vaddrTextureToPaletteLookup = vaddrTextureToPaletteLookup;
        shadowSpriteDescriptors[index].animationIndex = animationIndex;
        shadowSpriteDescriptors[index].frameIndex = frameIndex;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityTrackingTarget);

bool setEntityTrackingTarget(u16 index, u16 targetEntityIndex, u16 trackingMode) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {

            entities[index].targetEntityIndex = targetEntityIndex;
            entities[index].trackingMode = trackingMode;

            if (targetEntityIndex == NO_ENTITY) {
                entities[index].flags &= ~ENTITY_TRACKING_ACTIVE;
            } else {
                entities[index].flags |= ENTITY_TRACKING_ACTIVE;
                entities[index].flags &= ~ENTITY_PAUSED;
            }

            result = TRUE;
        }
    }
     
    return result;
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityPaletteIndex);

// likely set a palette index if shared asset has multiple palettes (animals, itemHandlers, and cutscenes)
bool setEntityPaletteIndex(u16 index, u16 paletteIndex) {
    
    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        if (entities[index].flags & ENTITY_ACTIVE) {
            entities[index].paletteIndex = paletteIndex;
            entities[index].flags |= ENTITY_PALETTE_SET;
            result = TRUE; 
        }
    }
    
    return result;

}
 
//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityAttachmentOffset);

// used by animals, npcs, item handlers, and cutscenes
bool setEntityAttachmentOffset(u16 index, s16 x, s16 y, s16 z) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {
            result = TRUE;
            entities[index].attachmentOffset.x = x;
            entities[index].attachmentOffset.y = y;
            entities[index].attachmentOffset.z = z;
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setMainMapIndex);

// used by level.c and cutscene.c
bool setMainMapIndex(u16 mapIndex) {

    bool result = FALSE;

    if ((mapIndex == MAIN_MAP_INDEX) && (mapControllers[mapIndex].flags & MAP_CONTROLLER_INITIALIZED) && (mapControllers[mapIndex].flags & MAP_CONTROLLER_ASSETS_LOADED)) {
        gMainMapIndex = mapIndex;
        result = TRUE;
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityViewSpacePosition);

bool setEntityViewSpacePosition(u16 entityIndex, f32 x, f32 y, f32 z) {

    bool set = FALSE;

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && (entities[entityIndex].flags & ENTITY_INITIALIZED)) {
            setSpriteViewSpacePosition(entities[entityIndex].globalSpriteIndex, x, y, z);
            set = TRUE;
        }
        
    }
    
    return set;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", adjustEntityViewSpacePosition);

bool adjustEntityViewSpacePosition(u16 index, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {
            adjustSpriteViewSpacePosition(entities[index].globalSpriteIndex, x, y, z);
            result = TRUE;
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityColor);

bool setEntityColor(u16 index, u8 r, u8 g, u8 b, u8 a) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        
        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {
            
            setSpriteColor(entities[index].globalSpriteIndex, r, g, b, a);
            
            if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {

                setSpriteColor(entities[index].shadowSpriteIndex, r, g, b, SHADOW_ALPHA);
                
            }

            result = TRUE;
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityShadow);

bool setEntityShadow(u16 index, u8 shadowSpriteIndex) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {
            
            entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex = shadowSpriteIndex;

            if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex == NO_SHADOW_SPRITE) {

                resetAnimationState(entities[index].shadowSpriteIndex);

            }

            result = TRUE;
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", updateEntityRGBA);

bool updateEntityRGBA(u16 index, u8 r, u8 g, u8 b, u8 a, s16 rate) {

    bool result = FALSE;
    
    if (index < MAX_ENTITIES) {
        
        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {

            updateSpriteRGBA(entities[index].globalSpriteIndex, r, g, b, a, rate);

            if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                updateSpriteRGBA(entities[index].shadowSpriteIndex, r, g, b, SHADOW_ALPHA, rate);
            }
            
            result = TRUE;
        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityAnimation);

bool setEntityAnimation(u16 index, u16 animationIndex) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        
        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED) && !(entities[index].flags & ENTITY_LOAD_PENDING)) {

            entities[index].animationIndices.animationIndex = animationIndex;
            
            entities[index].flags |= ENTITY_IS_CURRENTLY_ANIMATED;
            entities[index].flags &= ~ENTITY_ANIMATION_TRACKS_DIRECTION; 

            globalSprites[entities[index].globalSpriteIndex].stateFlags &= ~SPRITE_ANIMATION_CYCLE_ENDED;
            globalSprites[entities[index].globalSpriteIndex].audioTrigger = FALSE;
            
            result = TRUE;
            
        }
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityDirectionalAnimation);

bool setEntityDirectionalAnimation(u16 index, u16 animationIndex) {
    
    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED) && !(entities[index].flags & ENTITY_LOAD_PENDING)) {     
        
            entities[index].animationIndices.animationIndex = animationIndex;
            entities[index].flags |= (ENTITY_IS_CURRENTLY_ANIMATED | ENTITY_ANIMATION_TRACKS_DIRECTION);
    
            globalSprites[entities[index].globalSpriteIndex].stateFlags &= ~SPRITE_ANIMATION_CYCLE_ENDED;
    
            result = TRUE;
    
            globalSprites[entities[index].globalSpriteIndex].audioTrigger = FALSE;
    
        }
        
    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", loadPendingEntity);

bool loadPendingEntity(u16 index) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED) && (entities[index].flags & ENTITY_LOAD_PENDING)) {
            
            loadEntity(index, entities[index].entityAssetIndex, entities[index].applyWorldTransform);

            entities[index].flags |= ENTITY_IS_CURRENTLY_ANIMATED;
            entities[index].flags &= ~ENTITY_LOAD_PENDING;

            result = TRUE;

        } 
        
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", pauseEntityLoad);

bool pauseEntityLoad(u16 index) {

    bool result = FALSE;
    u16 paletteSetFlag;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED)) {
            
            if (entities[index].flags & ENTITY_IS_CURRENTLY_ANIMATED) {

                setEntityMovementVector(index, 0.0f, 0.0f, 0.0f, 0.0f);
                
                paletteSetFlag = entities[index].flags & ENTITY_PALETTE_SET;
                entities[index].flags |= ENTITY_LOAD_PENDING;

                deactivateEntity(index);
                
                entities[index].flags |= paletteSetFlag;
                
                result = TRUE;
        
            } else {
                entities[index].flags &= ~ENTITY_LOAD_PENDING;
            }

        }

    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityDirection);

bool setEntityDirection(u16 index, u8 direction) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_INITIALIZED) && !(entities[index].flags & ENTITY_LOAD_PENDING)) {
        
            entities[index].direction = direction;
            result = TRUE;

        } 
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", pauseEntities);

void pauseEntities(void) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        pauseEntity(i);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", unpauseEntities);

void unpauseEntities(void) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        unpauseEntity(i);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", rotateAllEntities);

// increment/decrement rotation; used by map controller
void rotateAllEntities(s16 rotationDelta) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        entities[i].direction += rotationDelta;
        entities[i].direction &= MAX_DIRECTIONS;
    }

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntitiesRGBA);

void setEntitiesRGBA(u8 r, u8 g, u8 b, u8 a) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {

        if (entities[i].flags & ENTITY_ACTIVE && entities[i].flags & ENTITY_IS_CURRENTLY_ANIMATED) {

            if (i < MAX_ENTITIES && entities[i].flags & ENTITY_INITIALIZED) {

                setSpriteColor(entities[i].globalSpriteIndex, r, g, b, a);

                if (entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                    setSpriteColor(entities[i].shadowSpriteIndex, r, g, b, SHADOW_ALPHA);
                }

            }

        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntitiesRGBAWithTransition);

void setEntitiesRGBAWithTransition(u8 r, u8 g, u8 b, u8 a, s16 rate) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {

        if ((entities[i].flags & ENTITY_ACTIVE) && (entities[i].flags & ENTITY_IS_CURRENTLY_ANIMATED)) {
        
            if (i < MAX_ENTITIES && entities[i].flags & ENTITY_INITIALIZED) {
        
                updateSpriteRGBA(entities[i].globalSpriteIndex, r, g, b, a, rate);
        
                if (entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                    updateSpriteRGBA(entities[i].shadowSpriteIndex, r, g, b, SHADOW_ALPHA, rate);
                }
        
            }

        }

    }

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", deactivateEntity);

bool deactivateEntity(u16 index) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_IS_CURRENTLY_ANIMATED)) {
            
            entities[index].flags &= ~(ENTITY_IS_CURRENTLY_ANIMATED | ENTITY_PALETTE_SET);
            deactivateSprite(entities[index].globalSpriteIndex);
            
            if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                deactivateSprite(entities[index].shadowSpriteIndex);
            }

            result = TRUE;

        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", deactivateEntities);

// unused
void deactivateEntities(void) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        deactivateEntity(i);
    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", pauseAllEntityLoads);

// called by pause function
void pauseAllEntityLoads(void) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        pauseEntityLoad(i);
    }

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", loadAllPendingEntities);

void loadAllPendingEntities(void) {

    u16 i;

    for (i = 0; i < MAX_ENTITIES; i++) {
        loadPendingEntity(i);
    }

}


//INCLUDE_ASM("asm/nonmatchings/system/entity", pauseEntity);

bool pauseEntity(u16 index) {

    bool result = FALSE;
    
    if (index < MAX_ENTITIES) {

        if (entities[index].flags & ENTITY_ACTIVE) {
            
            entities[index].flags |= ENTITY_PAUSED;
            pauseSpriteAnimation(entities[index].globalSpriteIndex);
            
            result = TRUE;

        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", unpauseEntity);

bool unpauseEntity(u16 index) {
    
    bool result = FALSE;
    u16 temp;

    if (index < MAX_ENTITIES) {

        if (entities[index].flags & ENTITY_ACTIVE) {
        
            entities[index].flags &= ~ENTITY_PAUSED;
            resumeSpriteAnimation(entities[index].globalSpriteIndex);
        
            result = TRUE;
        
        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityMapSpaceIndependent);

bool setEntityMapSpaceIndependent(u16 index, bool flag) {
    
    bool result = FALSE;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_IS_CURRENTLY_ANIMATED)) {

            if (flag) {
                entities[index].flags &= ~ENTITY_MAP_SPACE_INDEPENDENT;
            } else {
                entities[index].flags |= ENTITY_MAP_SPACE_INDEPENDENT;
            }

            result = TRUE;

        }
    
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityMapSpaceDependent);

// only used by main game loop callback
bool checkEntityMapSpaceDependent(u16 index) {
    
    bool result = FALSE;
    u16 mapSpaceIndependent;

    if (index < MAX_ENTITIES) {

        if ((entities[index].flags & ENTITY_ACTIVE) && (entities[index].flags & ENTITY_IS_CURRENTLY_ANIMATED)) {
            mapSpaceIndependent = entities[index].flags & ENTITY_MAP_SPACE_INDEPENDENT;
            result = !mapSpaceIndependent;
        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntitycoordinates);

bool setEntityCoordinates(u16 entityIndex, f32 x, f32 y, f32 z) {

    bool result = FALSE;
    
    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_LOAD_PENDING)) {
            
            entities[entityIndex].coordinates.x = x;
            entities[entityIndex].coordinates.y = y;
            entities[entityIndex].coordinates.z = z;
            
            result = TRUE;

        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityMovementVector);

// manually set movement vector 
// animals, player, item handlers, cutscene
bool setEntityMovementVector(u16 entityIndex, f32 x, f32 y, f32 z, f32 speed) {

    bool result = FALSE;
    
    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && (entities[entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) && !(entities[entityIndex].flags & ENTITY_LOAD_PENDING)) {
            
            entities[entityIndex].movementVector.x = x;
            entities[entityIndex].movementVector.y = y;
            entities[entityIndex].movementVector.z = z;
            entities[entityIndex].speed = speed / 2.0f;
            
            result = TRUE;

        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityAnimationStateChanged);

bool checkEntityAnimationStateChanged(u16 index) {

    bool result = FALSE;
    
    if (index < MAX_ENTITIES) {

        if (entities[index].flags & ENTITY_ACTIVE) {
            result = checkSpriteAnimationCycleEnded(entities[index].globalSpriteIndex);
        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setCameraTrackingEntity);

bool setCameraTrackingEntity(u16 entityIndex, u16 flag) {

    bool result = FALSE;

    if (entityIndex < MAX_ENTITIES) {

        if (entities[entityIndex].flags & ENTITY_ACTIVE) { 

            if (flag) {
                entities[entityIndex].flags |= ENTITY_CAMERA_TRACKING;
            } else {
                entities[entityIndex].flags &= ~ENTITY_CAMERA_TRACKING;
            }

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityCollisionBuffers);

bool setEntityCollisionBuffers(u16 entityIndex, u8 xValue, u8 yValue) {
    
    bool result = FALSE;
    
    if (entityIndex < MAX_ENTITY_ASSETS) {
    
        if (entityAssetDescriptors[entityIndex].flags & ENTITY_ASSET_ACTIVE) {
            entityAssetDescriptors[entityIndex].collisionBufferX = xValue;
            entityAssetDescriptors[entityIndex].collisionBufferY = yValue;
            result = TRUE;
        }

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntitySpriteDimensions);

bool setEntitySpriteDimensions(u16 entityAssetIndex, u8 spriteWidth, u8 spriteHeight) {

    bool result = FALSE;

    if (entityAssetIndex < MAX_ENTITY_ASSETS) {

        if (entityAssetDescriptors[entityAssetIndex].flags & ENTITY_ASSET_ACTIVE) {
            entityAssetDescriptors[entityAssetIndex].spriteWidth = spriteWidth;
            entityAssetDescriptors[entityAssetIndex].spriteHeight = spriteHeight;
            result = TRUE;
        }

    }

    return result;
    

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityYMovement);

bool setEntityYMovement(u16 index, bool flag) {

    bool result = FALSE;

    if (flag == TRUE) {
        
        entities[index].flags &= ~ENTITY_Y_MOVEMENT;
        result = TRUE;

    } else {

        if (index < MAX_ENTITIES && entities[index].flags & ENTITY_ACTIVE) {
            entities[index].flags |= ENTITY_Y_MOVEMENT;
            result = TRUE;
        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityHandlesMultipleCollisions);

// only used by farm animals and misc. animals
bool setEntityHandlesMultipleCollisions(u16 index, u8 flag) {

    bool result = FALSE;

    if (flag == TRUE) {
        entities[index].flags &= ~ENTITY_SINGLE_COLLISION_CHECK;
        result = TRUE;
    } else {
        if (index < MAX_ENTITIES && entities[index].flags & ENTITY_ACTIVE) {
            entities[index].flags |= ENTITY_SINGLE_COLLISION_CHECK;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityCollidable);

bool setEntityCollidable(u16 index, bool flag) {

    bool result = FALSE;

    if (flag == TRUE) {
        entities[index].flags &= ~ENTITY_NON_COLLIDABLE;
        result = TRUE;
    } else {
        if (index < MAX_ENTITIES && entities[index].flags & ENTITY_ACTIVE) {
            entities[index].flags |= ENTITY_NON_COLLIDABLE;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setEntityTracksCollisions);

bool setEntityTracksCollisions(u16 index, bool flag) {

    bool result = FALSE;

    if (flag == TRUE) {
        entities[index].flags &= ~ENTITY_COLLISION_EXEMPT;
        result = TRUE;
    } else {
        if (index < MAX_ENTITIES && entities[index].flags & ENTITY_ACTIVE) {
            entities[index].flags |= ENTITY_COLLISION_EXEMPT;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", enableEntityMovement);

bool enableEntityMovement(u16 index, bool flag) {

    bool result = FALSE;

    if (flag == TRUE) {
        entities[index].flags &= ~ENTITY_MOVEMENT_DISABLED;
        result = TRUE;
    } else {
        if (index < MAX_ENTITIES && entities[index].flags & ENTITY_ACTIVE) {
            entities[index].flags |= ENTITY_MOVEMENT_DISABLED;
            result = TRUE;
        }
    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityPaused);

bool checkEntityPaused(u16 index) {

    bool result = FALSE;

    if (index < MAX_ENTITIES) {
        
        if (entities[index].flags & ENTITY_ACTIVE) {
            result = (entities[index].flags >> 6) & 1;
        }

    }
    
    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityToEntityCollision);

u16 checkEntityToEntityCollision(u16 entityIndex, f32 x, f32 z, u16 buttonPressed, u16 entityCount) {

    u32 padding[4];
    
    u16 i;
    u16 count = 0;
    
    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED)) {

            for (i = 0; i < entityCount; i++) {
                
                if (i != entityIndex) {
                    
                    if (!(entities[i].flags & ENTITY_COLLISION_EXEMPT)) {

                        count = detectEntityOverlap(&entities[entityIndex], i, x, z, entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteWidth, entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteHeight);
                        
                        if (count) {

                            entities[i].entityCollidedWithIndex = entityIndex;
                            // seems to imply plans to support different interactions with entities based on button pressed
                            entities[i].buttonPressed = buttonPressed;
                            entities[entityIndex].collision = i;
                            
                            i = MAX_ENTITIES;
                            
                        } else {

                            entities[i].entityCollidedWithIndex = NO_ENTITY;
                            entities[i].buttonPressed = 0;
                            entities[entityIndex].collision = NO_ENTITY;
                            
                        }

                    }

                }

            }   

        }

    }
    
    return count;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityProximity);

u16 checkEntityProximity(u16 index, f32 x, f32 z, u16 buttonPressed) {

    Vec3f worldCoordinates;
    Vec3f rotatedPosition;
    Vec3f rotationAngles;
    
    u16 result = 0;
    bool set = FALSE;
    u32 overlap;
    u16 i;

    if (index < MAX_ENTITIES) {
        
        if (entities[index].flags & ENTITY_ACTIVE) {
            
            if (!(entities[index].flags & ENTITY_PAUSED)) {
                
                worldCoordinates.x = x;
                worldCoordinates.y = 0;
                worldCoordinates.z = z;

                rotationAngles.x = 0;
                rotationAngles.y = getSpriteYValueFromDirection(convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex));
                rotationAngles.z = 0;

                rotateVector3D(worldCoordinates, &rotatedPosition, rotationAngles);

                for (i = 0; i < MAX_ENTITIES; i++) {

                    if (i != index && !(entities[i].flags & ENTITY_TRACKING_ACTIVE)) {
                        
                        if (overlap = detectEntityOverlap(&entities[index], i, rotatedPosition.x, rotatedPosition.z, entityAssetDescriptors[entities[index].entityAssetIndex].spriteWidth, entityAssetDescriptors[entities[index].entityAssetIndex].spriteHeight)) {
                           
                            result |= overlap;
                            
                            if (checkButtonPressed(CONTROLLER_1, buttonPressed) || !buttonPressed) {

                                if (!set) {

                                    entities[i].entityCollidedWithIndex = index;
                                    entities[i].buttonPressed = buttonPressed;

                                    if (!(entities[i].flags & ENTITY_COLLISION_EXEMPT)) {
                                        entities[index].collision = i;    
                                    } else {
                                        entities[index].collision = NO_ENTITY;
                                    }

                                    entities[i].proximityEntityIndex = NO_ENTITY;
                                    set = TRUE;
                                    
                                    continue;

                                }
                            }

                            entities[i].proximityEntityIndex = index;
                            
                        } else {

                            entities[i].proximityEntityIndex = NO_ENTITY;
                            entities[i].entityCollidedWithIndex = NO_ENTITY;
                            entities[i].buttonPressed = 0;
                            
                            if (!set) {
                                entities[index].collision = NO_ENTITY;
                            }
                            
                        }       

                    }

                }

            }

        }

    }
    
    return result;
   
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityInteractionAtPosition);

// unused; check if position has level interaction
bool checkEntityInteractionAtPosition(u16 entityIndex, f32 deltaX, f32 deltaZ) {
    
    bool result = FALSE; 

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED)) {
            result = getLevelInteractionIndexFromPosition(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x + deltaX, entities[entityIndex].coordinates.z + deltaZ);
        }

    }

    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getLevelInteractionIndexFromEntityPosition);

u8 getLevelInteractionIndexFromEntityPosition(u16 entityIndex, f32 x, f32 z) {
    
    Vec3f worldCoordinates;
    Vec3f rotatedPosition;
    Vec3f rotation;

    u8 levelInteractionIndex = 0;

    if ((entityIndex < MAX_ENTITIES)) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE)) {
            
            if (!(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

                worldCoordinates.x = x;
                worldCoordinates.y = 0;
                worldCoordinates.z = z;

                rotation.x = 0;
                rotation.y = getSpriteYValueFromDirection(convertScreenDirectionToWorldDirection(entities[entityIndex].direction, gMainMapIndex));
                rotation.z = 0;
                
                rotateVector3D(worldCoordinates, &rotatedPosition, rotation);

                levelInteractionIndex = getLevelInteractionIndexFromPosition(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x + rotatedPosition.x, entities[entityIndex].coordinates.z + rotatedPosition.z);
                
            }
        }
        
    } 
    
    return levelInteractionIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityAnimationOffset);

// returns param 2 of startSpriteAnimation
inline u16 getEntityAnimationOffset(u16 entityIndex, u16 offset) {

    u16 animationIndex = 0xFFFF;

    if (entityIndex < MAX_ENTITIES) {
        if (entities[entityIndex].flags & ENTITY_ACTIVE) {
            animationIndex = entityAssetDescriptors[entities[entityIndex].entityAssetIndex].animationScripts[offset] & ENTITY_ANIMATION_OFFSET_MASK;
        }
    }
    
    return animationIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getAnimationOffsetFromScript);

// alternate get animation offset from animation scripts
// used by shop and overlay screens
u16 getAnimationOffsetFromScript(u16* vaddr, u16 offset) {
    return vaddr[offset] & ENTITY_ANIMATION_OFFSET_MASK;
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityAnimationType);

inline u16 getEntityAnimationType(u16 entityIndex, u16 offset) {

    u16 flags = 0xFFFF;

    if (entityIndex < MAX_ENTITIES) {
        if (entities[entityIndex].flags & ENTITY_ACTIVE) {
            flags = entityAssetDescriptors[entities[entityIndex].entityAssetIndex].animationScripts[offset] & ENTITY_ANIMATION_TYPE_MASK;
        }
    }
    
    return flags;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityAnimationHorizontalFlip);

inline u16 getEntityAnimationHorizontalFlip(u16 entityIndex, u16 offset) {

    u16 flipHorizontal = 0xFFFF;

    if (entityIndex < MAX_ENTITIES) {
        if (entities[entityIndex].flags & ENTITY_ACTIVE) {
            flipHorizontal = entityAssetDescriptors[entities[entityIndex].entityAssetIndex].animationScripts[offset] & FLIP_HORIZONTAL;
        }
    }
    
    return flipHorizontal;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getGroundObjectAtEntityPosition);

// unused or inline
u16 getGroundObjectAtEntityPosition(u16 entityIndex, f32 x, f32 z) {

    Vec3f padding[4];
    
    Vec3f groundObjectCoordinates;

    u16 spriteIndex = 0xFFFF;

    if (entityIndex < MAX_ENTITIES) {
        
        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {
            
            groundObjectCoordinates = getEntityRelativeGroundObjectCoords(entityIndex, x, z);

            if (groundObjectCoordinates.y != MAP_POSITION_INVALID_Y) {
                spriteIndex = getMapGroundObjectSpriteIndex(mapControllers[gMainMapIndex].mainMapIndex, groundObjectCoordinates.x, groundObjectCoordinates.z);
            }
            
        }
    }
    
    return spriteIndex;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setGroundObjectAtEntityPosition);

// unused or inline
// map ground objects
bool setGroundObjectAtEntityPosition(u16 entityIndex, f32 x, f32 z, u16 spriteIndex) {

    // FIXME: shouldn't be necessary
    Vec3f padding[4];
    Vec3f groundObjectCoordinates;
    
    if ((entityIndex < MAX_ENTITIES) && (entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {
            
        groundObjectCoordinates = getEntityRelativeGroundObjectCoords(entityIndex, x, z);
        
        if (groundObjectCoordinates.y != MAP_POSITION_INVALID_Y) {
            setMapGroundObjectSpriteIndexFromFloat(mapControllers[gMainMapIndex].mainMapIndex, spriteIndex, groundObjectCoordinates.x, groundObjectCoordinates.z);
        }
        
    }
    
    return FALSE;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityRelativeGroundObjectCoords);

Vec3f getEntityRelativeGroundObjectCoords(u16 entityIndex, f32 x, f32 z) {

    Vec3f offset;
    Vec3f rotatedPosition;
    Vec3f rotation;
    Vec3f groundObjectCoordinates;

    groundObjectCoordinates.x = 0.0f;
    groundObjectCoordinates.y = MAP_POSITION_INVALID_Y;
    groundObjectCoordinates.z = 0.0f;

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

            offset.x = x;
            offset.y = 0;
            offset.z = z;

            rotation.x = 0;
            rotation.y = getSpriteYValueFromDirection(convertScreenDirectionToWorldDirection(entities[entityIndex].direction, gMainMapIndex));
            rotation.z = 0;

            rotateVector3D(offset, &rotatedPosition, rotation);

            groundObjectCoordinates = getMapGroundObjectCoordinates(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x + rotatedPosition.x, entities[entityIndex].coordinates.z + rotatedPosition.z);
            
        }
        
    }

    return groundObjectCoordinates;
    
}


//INCLUDE_ASM("asm/nonmatchings/system/entity", getTerrainAtEntityPosition);

// unused
u16 getTerrainAtEntityPosition(u16 entityIndex, f32 x, f32 z) {

    u32 padding[11];

    Vec3f tileCoordinates;
    
    u16 terrainIndex = 0xFFFF;

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

            tileCoordinates = getEntityRelativeTilePosition(entityIndex, x, z);

            if (tileCoordinates.y != MAP_POSITION_INVALID_Y) {   
                terrainIndex = getTileIndexFromGrid(mapControllers[gMainMapIndex].mainMapIndex, tileCoordinates.x, tileCoordinates.z);
            }
        }
    
    }

    return terrainIndex;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", setMapAdditionAtEntityPosition);

// unused or inline
bool setMapAdditionAtEntityPosition(u16 entityIndex, f32 x, f32 z, u16 mapAdditionIndex) {

    // FIXME: shouldn't be necessary
    Vec3f padding[4];
    
    Vec3f tileCoordinates;
    
    bool set = FALSE;

     if (entityIndex < MAX_ENTITIES) {
        
        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

            tileCoordinates = getEntityRelativeTilePosition(entityIndex, x, z);

            if (tileCoordinates.y != MAP_POSITION_INVALID_Y) {

                // set map additions
                initializeMapAdditionAtPosition(mapControllers[gMainMapIndex].mainMapIndex, mapAdditionIndex, tileCoordinates.x, tileCoordinates.z);
                set = TRUE;

            }
            
        }
     }
    
    return set;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkEntityShouldPlaySoundEffect);

bool checkEntityShouldPlaySoundEffect(u16 entityIndex) {
    
    bool result = FALSE; 

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED)) {
            result = globalSprites[entities[entityIndex].globalSpriteIndex].audioTrigger;
        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityRelativeTilePosition);

Vec3f getEntityRelativeTilePosition(u16 entityIndex, f32 x, f32 z) {

    Vec3f worldCoordinates;
    Vec3f rotatedCoordinates;
    Vec3f rotation;
    Vec3f tileCoordinates;

    tileCoordinates.x = 0.0f;
    tileCoordinates.y = MAP_POSITION_INVALID_Y;
    tileCoordinates.z = 0.0f;

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

            worldCoordinates.x = x;
            worldCoordinates.y = 0;
            worldCoordinates.z = z;

            rotation.x = 0;
            rotation.y = getSpriteYValueFromDirection(convertScreenDirectionToWorldDirection(entities[entityIndex].direction, gMainMapIndex));
            rotation.z = 0;

            rotateVector3D(worldCoordinates, &rotatedCoordinates, rotation);

            tileCoordinates = convertWorldToTileCoordinates(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x + rotatedCoordinates.x, entities[entityIndex].coordinates.z + rotatedCoordinates.z);
            
        }
        
    }

    return tileCoordinates;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityTileCoordinates);

Vec3f getEntityTileCoordinates(u16 entityIndex) {

    // FIXME: shouldn't be necessary
    u32 padding[11];
    
    Vec3f tileCoordinates;

    tileCoordinates.x = 0;
    tileCoordinates.z = 0;
    tileCoordinates.y = MAP_POSITION_INVALID_Y;
    
    if (entityIndex < MAX_ENTITIES) {
        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {
            tileCoordinates = convertWorldToTileCoordinates(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x, entities[entityIndex].coordinates.z);
        } 
    }

    return tileCoordinates;

}

// alternate
// Vec3f getEntityTileCoordinates(u16 index) {
    
//     int padding[11];

//     Vec3f vec;

//     vec.x = 0;
//     vec.z = 0;
//     vec.y = MAP_POSITION_INVALID_Y;
    
//     if (index < MAX_ENTITIES) {
//         if ((entities[index].flags & ENTITY_ACTIVE) && !(entities[index].flags & ENTITY_PAUSED) && !(entities[index].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {
//             convertWorldToTileCoordinates(&vec, mapControllers[gMainMapIndex].mainMapIndex, entities[index].coordinates.x, entities[index].coordinates.z);
//         } 
//     }
 
//     return vec;
// }

//INCLUDE_ASM("asm/nonmatchings/system/entity", getEntityRelativeTileCoords);

// unused
Vec3f getEntityRelativeTileCoords(u16 entityIndex, f32 x, f32 z) {

    Vec3f position;
    Vec3f rotatedCoordinates;
    Vec3f rotation;
    Vec3f tileCoordinates;

    tileCoordinates.x = 0.0f;
    tileCoordinates.y = MAP_POSITION_INVALID_Y;
    tileCoordinates.z = 0.0f;

    if (entityIndex < MAX_ENTITIES) {

        if ((entities[entityIndex].flags & ENTITY_ACTIVE) && !(entities[entityIndex].flags & ENTITY_PAUSED) && !(entities[entityIndex].flags & ENTITY_MAP_SPACE_INDEPENDENT)) {

            position.x = x;
            position.y = 0;
            position.z = z;

            rotation.x = 0;
            rotation.y = getSpriteYValueFromDirection(convertScreenDirectionToWorldDirection(entities[entityIndex].direction, gMainMapIndex));
            rotation.z = 0;

            rotateVector3D(position, &rotatedCoordinates, rotation);
            tileCoordinates = convertWorldToTileCoordinates(mapControllers[gMainMapIndex].mainMapIndex, entities[entityIndex].coordinates.x, entities[entityIndex].coordinates.z);
            
            tileCoordinates.x += rotatedCoordinates.x;
            tileCoordinates.z += rotatedCoordinates.z;

        }
        
    }

    return tileCoordinates;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkTerrainCollisionInDirection);

bool checkTerrainCollisionInDirection(u16 index, s16 moveDistance, u8 direction) {

    Vec3f projectedPosition;
    
    f32 terrainHeight;
    f32 entityTopBound;
    f32 entityLowerBound;
    
    bool result = FALSE;
    
    u8 isGroundTooLow;
    u8 isGroundTooHigh;
    
    entityTopBound = entities[index].coordinates.y + 24.0f;
    entityLowerBound = entities[index].coordinates.y - 24.0f;
    
    projectedPosition = projectEntityPosition(index, moveDistance, direction);
    terrainHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, projectedPosition.x, projectedPosition.z);

    isGroundTooHigh = TRUE;
    
    if (!(entityTopBound <= terrainHeight)) {
        isGroundTooHigh = FALSE;
    }

    isGroundTooLow = TRUE;
    
    if (!(terrainHeight <= entityLowerBound)) {
        isGroundTooLow = FALSE;
    }

    if (isGroundTooLow || isGroundTooHigh) {
        result = TRUE;
    }
    
    return result;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", projectEntityPosition);

Vec3f projectEntityPosition(u16 index, s16 zDisplacement, u8 direction) {

    Vec3f offset;
    Vec3f rotatedOffset;
    Vec3f rotation;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = zDisplacement;

    rotation.x = 0;
    rotation.y = getSpriteYValueFromDirection(direction % 8);
    rotation.z = 0;

    rotateVector3D(offset, &rotatedOffset, rotation);

    offset.x = entities[index].coordinates.x + rotatedOffset.x;
    offset.y = entities[index].coordinates.y + rotatedOffset.y;
    offset.z = entities[index].coordinates.z + rotatedOffset.z;

    return offset;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", checkTerrainMovementCollision);

u16 checkTerrainMovementCollision(Entity* entity, f32 deltaX, f32 deltaZ, u8 direction) {

    Vec3f collisionOffset;
    Vec3f rotatedCollisionPoint;
    Vec3f rotationVector;

    f32 entityCurrentY;
    f32 entityTopBound;
    f32 entityLowerBound;
    f32 directionAngle;
    f32 terrainHeight;

    u8 isGroundTooLow;
    u8 isGroundTooHigh;

    u16 collisionFlags;

    entityCurrentY = entity->coordinates.y;

    // upper and lower bounds; 48-unit collision box
    entityTopBound = entityCurrentY + 24.0f;
    entityLowerBound = entityCurrentY - 24.0f;

    directionAngle = getSpriteYValueFromDirection(direction % 8);
    
    collisionOffset.x = 0;
    collisionOffset.y = 0;
    collisionOffset.z = entityAssetDescriptors[entity->entityAssetIndex].collisionBufferY;

    rotationVector.x = 0;
    rotationVector.y = directionAngle + 8.0f;
    rotationVector.z = 0;
    
    rotateVector3D(collisionOffset, &rotatedCollisionPoint, rotationVector);
    
    terrainHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ);

    collisionFlags = 0;
    isGroundTooHigh = TRUE;
    
    if (!(entityTopBound <= terrainHeight)) {
        isGroundTooHigh = FALSE;
    }

    isGroundTooLow = TRUE;
    
    if (!(terrainHeight <= entityLowerBound)) {
        isGroundTooLow = FALSE;
    }

    if ((isGroundTooHigh | isGroundTooLow) || (checkTileHasGroundObject(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ))) {
        collisionFlags = TERRAIN_COLLISION_FRONT_LEFT;
    }

    rotationVector.y = directionAngle - 8.0f;

    rotateVector3D(collisionOffset, &rotatedCollisionPoint, rotationVector);

    terrainHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ);

    isGroundTooHigh = TRUE;
    
    if (!(entityTopBound <= terrainHeight)) {
        isGroundTooHigh = FALSE;
    }

    isGroundTooLow = TRUE;
    
    if (!(terrainHeight <= entityLowerBound)) {
        isGroundTooLow = FALSE;
    }

    if ((isGroundTooHigh | isGroundTooLow) || (checkTileHasGroundObject(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ))) {
        collisionFlags |= TERRAIN_COLLISION_FRONT_RIGHT;
    }
    
    rotationVector.y = directionAngle + 45.0f;

    rotateVector3D(collisionOffset, &rotatedCollisionPoint, rotationVector);

    terrainHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ);

    isGroundTooHigh = TRUE;
    
    if (!(entityTopBound <= terrainHeight)) {
        isGroundTooHigh = FALSE;
    }

    isGroundTooLow = TRUE;
    
    if (!(terrainHeight <= entityLowerBound)) {
        isGroundTooLow = FALSE;
    }

    if ((isGroundTooHigh | isGroundTooLow) || (checkTileHasGroundObject(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ))) {
        collisionFlags |= TERRAIN_COLLISION_LEFT;
    }
    
    rotationVector.y = (directionAngle + 360.f) - 45.0f;
    
    rotateVector3D(collisionOffset, &rotatedCollisionPoint, rotationVector);

    terrainHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ);
    
    isGroundTooHigh = TRUE;
    
    if (!(entityTopBound <= terrainHeight)) {
        isGroundTooHigh = FALSE;
    }

    isGroundTooLow = TRUE;
    
    if (!(terrainHeight <= entityLowerBound)) {
        isGroundTooLow = FALSE;
    }

    if ((isGroundTooHigh | isGroundTooLow) || (checkTileHasGroundObject(MAIN_MAP_INDEX, rotatedCollisionPoint.x + entity->coordinates.x + deltaX, rotatedCollisionPoint.z + entity->coordinates.z + deltaZ))) {
        collisionFlags |= TERRAIN_COLLISION_RIGHT;
    }
    
    return collisionFlags;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", detectEntityOverlap);

u8 detectEntityOverlap(Entity* entity, u16 entityIndex, f32 deltaX, f32 deltaZ, u16 entityWidth, u16 entityHeight) {

    u32 padding[12];
 
    f32 dimensionX;           
    f32 dimensionZ;           

    f32 distanceX;            
    f32 distanceZ;            
    
    f32 adjustedX;            
    f32 adjustedZ;            

    f32 xBoundaryHalf;       
    f32 zBoundaryHalf;       
    
    u8 counter = 0;
    u8 result = 0;
    
    if (entityIndex < MAX_ENTITIES && entities[entityIndex].flags & ENTITY_ACTIVE && entities[entityIndex].flags & ENTITY_IS_CURRENTLY_ANIMATED) { 

        adjustedX = entity->coordinates.x + deltaX;
        adjustedZ = entity->coordinates.z + deltaZ;

        if (entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteWidth < entityWidth) {
            dimensionX = entityWidth;
        } else {
            dimensionX = entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteWidth;
        }

        if (entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteHeight < entityHeight) {
            dimensionZ = entityHeight;
        } else {
            dimensionZ = entityAssetDescriptors[entities[entityIndex].entityAssetIndex].spriteHeight;
        }

        if (adjustedX <= entities[entityIndex].coordinates.x) {
            
            xBoundaryHalf = (2.0f * dimensionX) - 1.0f;
            distanceX = (entities[entityIndex].coordinates.x - adjustedX) + xBoundaryHalf;

            if (deltaX < 0.0f) {
                counter++;
            }
            
            if (deltaX == 0.0f) {
                counter++;
            }
            
        } else {

            xBoundaryHalf = (2.0f * dimensionX) - 1.0f;
            distanceX = (adjustedX - entities[entityIndex].coordinates.x) + xBoundaryHalf;
        
            if (0.0f < deltaX) {
                counter++;
            }
            
            if (deltaX == 0.0f) {
                counter++;
            }
            
        }

        if (adjustedZ <= entities[entityIndex].coordinates.z) {
            
            zBoundaryHalf = (2.0f * dimensionZ) - 1.0f;
            distanceZ = (entities[entityIndex].coordinates.z - adjustedZ) + zBoundaryHalf;
            
            if (deltaZ < 0.0f) {
                counter++;
            }
            
             if (deltaZ == 0.0f) {
                counter++;
            }   
            
        } else {

            zBoundaryHalf = (2.0f * dimensionZ) - 1.0f;
            distanceZ = (adjustedZ -  entities[entityIndex].coordinates.z) + zBoundaryHalf; 

            if (deltaZ > 0.0f) {
                counter++;
            }
            
            if (deltaZ == 0.0f) {
                counter++;
            }            
        
        }
 
        if (counter != 2) {
            
            if ((distanceX <= (2.0f * xBoundaryHalf)) && (distanceZ <= (2.0f * zBoundaryHalf))) {
              result = 3; 
            }
        
        }
        
    }

    return result;
      
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", attemptEntityMovement);

// unused or inline
u16 attemptEntityMovement(u16 index) {

    Vec3f projectedPosition;

    u16 collisionFlags = checkTerrainMovementCollision(&entities[index], entities[index].movementVector.x, entities[index].movementVector.z, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex));

    if (collisionFlags) {

        projectedPosition = getMovementVectorFromDirection(entities[index].speed, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex), 0.0f);

        collisionFlags = checkTerrainMovementCollision(&entities[index], projectedPosition.x, projectedPosition.z, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex));
        
        if (!collisionFlags) {
            entities[index].movementVector.x = projectedPosition.x;
            entities[index].movementVector.z = projectedPosition.z;
        }
        
    }

    return collisionFlags;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", doEntityPathfinding);

void doEntityPathfinding(u16 index) {
    
    Vec3f projectedPosition;
    u8 direction;

    u16 collisionFlags = checkTerrainMovementCollision(&entities[index], entities[index].movementVector.x, entities[index].movementVector.z, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex));

    if ((collisionFlags & TERRAIN_COLLISION_FRONT_MASK) != TERRAIN_COLLISION_FRONT_MASK) {

        if (collisionFlags & TERRAIN_COLLISION_LEFT_MASK) {            
            
            // try right turn
            direction = (convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex) + 1) % 8;
    
            projectedPosition = getMovementVectorFromDirection(entities[index].speed, direction, 0.0f);
    
            if (checkTerrainMovementCollision(&entities[index], projectedPosition.x, projectedPosition.z, direction)) {
                entities[index].movementVector.x = 0.0f;
                entities[index].movementVector.z = 0.0f; 
            } else {
                entities[index].movementVector.x = projectedPosition.x;
                entities[index].movementVector.z = projectedPosition.z;
            }
            
        }
        
        if (collisionFlags & TERRAIN_COLLISION_RIGHT_MASK) {

            // try left turn
            direction = (convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex) + 7) % 8;

            projectedPosition = getMovementVectorFromDirection(entities[index].speed, direction, 0.0f);

            if (checkTerrainMovementCollision(&entities[index], projectedPosition.x, projectedPosition.z, direction)) {
                entities[index].movementVector.x = 0.0f;
                entities[index].movementVector.z = 0.0f; 
            } else {
                entities[index].movementVector.x = projectedPosition.x;
                entities[index].movementVector.z = projectedPosition.z;
            }
       
        }
        
    } else {
    
        projectedPosition = getMovementVectorFromDirection(entities[index].speed, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex), 0.0f);

        if (checkTerrainMovementCollision(&entities[index], projectedPosition.x, projectedPosition.z, convertScreenDirectionToWorldDirection(entities[index].direction, gMainMapIndex)) & 0xFFFF) {
            entities[index].movementVector.x = 0.0f;
            entities[index].movementVector.z = 0.0f;
        } else {
            entities[index].movementVector.x = projectedPosition.x;
            entities[index].movementVector.z = projectedPosition.z;
        }

    }
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", updateEntityPhysics);

void updateEntityPhysics(u16 index) {

    Vec3f appliedMovement;
    Vec3f rotatedPosition;
    Vec3f rotation;
    
    f32 shadowHeight;
    
    f32 viewPositionX;
    f32 viewPositionZ;

    u16 collisionCheck;

    appliedMovement.x = 0.0f;
    appliedMovement.y = 0.0f;
    appliedMovement.z = 0.0f;

    entities[index].flags &= ~ENTITY_TOUCHING_GROUND;

    if (entities[index].flags & ENTITY_TRACKING_ACTIVE) {

        if (!(mapControllers[gMainMapIndex].flags & (MAP_CONTROLLER_ROTATING_COUNTERCLOCKWISE | MAP_CONTROLLER_ROTATING_CLOCKWISE))) {

            if (entities[index].trackingMode == TRACKING_MODE_MATCH_DIRECTION || entities[index].trackingMode == TRACKING_MODE_ROTATE_OFFSET) {
                
                rotation.x = 0.0f;
                rotation.y = getSpriteYValueFromDirection((entities[entities[index].targetEntityIndex].direction + mapControllers[gMainMapIndex].rotation) % 8);
                rotation.z = 0.0f;
                
            } else {

                rotation.x = 0.0f;
                rotation.y = getSpriteYValueFromDirection((mapControllers[gMainMapIndex].rotation + entities[index].trackingMode) % 8);
                rotation.z = 0.0f;

            }

            rotateVector3D(entities[index].attachmentOffset, &rotatedPosition, rotation);

            entities[index].viewSpacePosition.x = entities[entities[index].targetEntityIndex].viewSpacePosition.x + rotatedPosition.x;
            entities[index].viewSpacePosition.y = entities[entities[index].targetEntityIndex].viewSpacePosition.y + rotatedPosition.y;
            entities[index].viewSpacePosition.z = entities[entities[index].targetEntityIndex].viewSpacePosition.z + rotatedPosition.z;

            entities[index].coordinates.x = entities[entities[index].targetEntityIndex].coordinates.x + rotatedPosition.x;
            entities[index].coordinates.y = entities[entities[index].targetEntityIndex].coordinates.y + rotatedPosition.y;
            entities[index].coordinates.z = entities[entities[index].targetEntityIndex].coordinates.z + rotatedPosition.z;

        }
        
        shadowHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, entities[index].coordinates.x, entities[index].coordinates.z);
        shadowHeight -= mapControllers[gMainMapIndex].viewPosition.y;
                
    } else {

        if (!(entities[index].flags & ENTITY_MOVEMENT_DISABLED)) {

            if ((entities[index].movementVector.x != 0.0f) || (entities[index].movementVector.y != 0.0f) || (entities[index].movementVector.z != 0.0f)) {
                doEntityPathfinding(index);
            }
        
        }

        if (entities[index].flags & ENTITY_SINGLE_COLLISION_CHECK) {
            collisionCheck = checkEntityToEntityCollision(index, entities[index].movementVector.x, entities[index].movementVector.z, 0, 1);        
        } else {
            collisionCheck = checkEntityToEntityCollision(index, entities[index].movementVector.x, entities[index].movementVector.z, 0, MAX_ENTITIES);
        }

        if (entities[index].flags & ENTITY_NON_COLLIDABLE) {
            collisionCheck = 0;
        }

        if (!collisionCheck) {

            appliedMovement.x = entities[index].movementVector.x;
            appliedMovement.y = entities[index].movementVector.y;
            appliedMovement.z = entities[index].movementVector.z;
            
        }  else {
            
            appliedMovement.x = 0.0f;
            appliedMovement.y = 0.0f;
            appliedMovement.z = 0.0f;
            
        }

        entities[index].coordinates.x += appliedMovement.x;
        entities[index].coordinates.z += appliedMovement.z;

        if (entities[index].flags & ENTITY_CAMERA_TRACKING) {

            viewPositionX = entities[index].coordinates.x;
            viewPositionZ = entities[index].coordinates.z;

            if (!(entities[index].flags & ENTITY_Y_MOVEMENT)) {
                
                entities[index].coordinates.y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, entities[index].coordinates.x, entities[index].coordinates.z);
                shadowHeight = entities[index].coordinates.y - mapControllers[gMainMapIndex].viewPosition.y;
                    
            } else {

                entities[index].coordinates.y += appliedMovement.y;
                viewPositionZ += appliedMovement.y;
                
                shadowHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, entities[index].coordinates.x, entities[index].coordinates.z) - entities[index].coordinates.y;
                
            }

            setMapControllerViewPosition(gMainMapIndex, viewPositionX, entities[index].coordinates.y, viewPositionZ);

            entities[index].viewSpacePosition.x = entities[index].coordinates.x - viewPositionX;
            entities[index].viewSpacePosition.y = 0;
            entities[index].viewSpacePosition.z = entities[index].coordinates.z - viewPositionZ;
            
        } else {

            if (!(entities[index].flags & ENTITY_Y_MOVEMENT)) {
                
                entities[index].coordinates.y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, entities[index].coordinates.x, entities[index].coordinates.z);
                shadowHeight = entities[index].coordinates.y - mapControllers[gMainMapIndex].viewPosition.y;
                
            } else {
                
                entities[index].coordinates.y += appliedMovement.y;
                
                shadowHeight = getTerrainHeightAtPosition(MAIN_MAP_INDEX, entities[index].coordinates.x, entities[index].coordinates.z);

                if (entities[index].coordinates.y <= shadowHeight) {
                    entities[index].flags |= ENTITY_TOUCHING_GROUND;
                }

                shadowHeight -= mapControllers[gMainMapIndex].viewPosition.y;
                
            }

            entities[index].viewSpacePosition.x = entities[index].coordinates.x - mapControllers[gMainMapIndex].viewPosition.x;
            entities[index].viewSpacePosition.y = entities[index].coordinates.y - mapControllers[gMainMapIndex].viewPosition.y;
            entities[index].viewSpacePosition.z = entities[index].coordinates.z - mapControllers[gMainMapIndex].viewPosition.z;
            
        }
            
    }

    setSpriteViewSpacePosition(entities[index].globalSpriteIndex, entities[index].viewSpacePosition.x, entities[index].viewSpacePosition.y + entities[index].yOffset, entities[index].viewSpacePosition.z);

    if (entityAssetDescriptors[entities[index].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
        setSpriteViewSpacePosition(entities[index].shadowSpriteIndex, entities[index].viewSpacePosition.x, shadowHeight, entities[index].viewSpacePosition.z);
    }
    
    entities[index].movementVector.x = 0.0f;
    entities[index].movementVector.y = 0.0f;
    entities[index].movementVector.z = 0.0f;
    
}

//INCLUDE_ASM("asm/nonmatchings/system/entity", updateEntities);

void updateEntities(void) {

    Vec3f tileCoordinates;
    
    u16 i = 0;
    
    u8 directionalOffset;
    u16 animationMetadataIndex;
    u16 animationType;
    u16 flipHorizontal;

    while (i < MAX_ENTITIES) {

        if ((entities[i].flags & ENTITY_ACTIVE) && (entities[i].flags & ENTITY_IS_CURRENTLY_ANIMATED)) {
            
            entities[i].unk_66 = 0;

            if (!(entities[i].flags & ENTITY_PAUSED) || (entities[i].flags & ENTITY_TRACKING_ACTIVE)) {
                
                updateEntityPhysics(i);

                 if (entities[i].flags & ENTITY_TRACKING_ACTIVE) {
                    if (entities[i].trackingMode == TRACKING_MODE_MATCH_DIRECTION) {
                        entities[i].direction = entities[entities[i].targetEntityIndex].direction;
                    }
                }
                
            }

            if (entities[i].flags & ENTITY_ANIMATION_TRACKS_DIRECTION) {
                directionalOffset = entities[i].direction;
            } else {
                directionalOffset = 0;
            }

            animationMetadataIndex = getEntityAnimationOffset(i, entities[i].animationIndices.animationIndex + directionalOffset);
            animationType = getEntityAnimationType(i, entities[i].animationIndices.animationIndex + directionalOffset);
            flipHorizontal = getEntityAnimationHorizontalFlip(i, entities[i].animationIndices.animationIndex + directionalOffset);

            tileCoordinates = getTileCoordinates(&mainMap[MAIN_MAP_INDEX], 
                entities[i].coordinates.x + mainMap[MAIN_MAP_INDEX].mapGrid.tileSizeX / 2,
                entities[i].coordinates.z + mainMap[MAIN_MAP_INDEX].mapGrid.tileSizeZ / 2);
            
            if (mainMap[MAIN_MAP_INDEX].visibilityGrid[(u8)tileCoordinates.z][(u8)tileCoordinates.x] || entities[i].flags & ENTITY_CAMERA_TRACKING) {

                if ((directionalOffset + entities[i].animationIndices.animationIndex) != entities[i].animationIndices.nextAnimationIndex) {
                    
                    resetAnimationState(entities[i].globalSpriteIndex);

                    switch (animationType) {

                        case ANIM_TYPE_ONE_SHOT:
                            startSpriteAnimation(entities[i].globalSpriteIndex, animationMetadataIndex, SPRITE_ANIMATION_MODE_ONCE);
                            break;

                        case ANIM_TYPE_LOOP: 
                            startSpriteAnimation(entities[i].globalSpriteIndex, animationMetadataIndex, SPRITE_ANIMATION_MODE_LOOP);
                            break;
                        
                        case ANIM_TYPE_DESTROY_ON_END:
                            startSpriteAnimation(entities[i].globalSpriteIndex, animationMetadataIndex, SPRITE_ANIMATION_MODE_DESTROY_ON_END);
                            break;

                        default:
                            break;
                        
                    }

                    if (entities[i].flags & ENTITY_PALETTE_SET) {
                        setSpritePaletteIndex(entities[i].globalSpriteIndex, entities[i].paletteIndex);
                    }

                    if (flipHorizontal) {
                        setSpriteFlip(entities[i].globalSpriteIndex, TRUE, FALSE);
                    } else {
                        setSpriteFlip(entities[i].globalSpriteIndex, FALSE, FALSE);
                    }
                    
                    entities[i].animationIndices.nextAnimationIndex = entities[i].animationIndices.animationIndex + directionalOffset;
                          
                }

                if (entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {

                    if (globalSprites[entities[i].shadowSpriteIndex].viewSpacePosition.y <= entities[i].viewSpacePosition.y) {

                        startSpriteAnimation(entities[i].shadowSpriteIndex, 
                             shadowSpriteDescriptors[entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex].animationIndex,
                             shadowSpriteDescriptors[entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex].frameIndex);
                                             
                    } else {
                        resetAnimationState(entities[i].shadowSpriteIndex);
                    }
                    
                } else {
                    resetAnimationState(entities[i].shadowSpriteIndex);
                }

                if ((animationType == ANIM_TYPE_DESTROY_ON_END) && checkSpriteAnimationCycleEnded(entities[i].globalSpriteIndex)) {
                    deactivateEntity(i);                   
                }
                
            } else {

                entities[i].animationIndices.nextAnimationIndex = 0xFFFF;
                resetAnimationState(entities[i].globalSpriteIndex);

                if (entityAssetDescriptors[entities[i].entityAssetIndex].shadowSpriteIndex != NO_SHADOW_SPRITE) {
                    resetAnimationState(entities[i].shadowSpriteIndex);
                }
                    
            }
             
        }

        i++;
        
    } 
    
}
