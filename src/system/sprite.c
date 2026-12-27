#include "common.h"

#include "system/sprite.h"

#include "system/graphic.h"
#include "system/spriteDMAManager.h"
#include "system/sceneGraph.h"

#include "mainproc.h"

// bss
u16 bitmapCounter;

BitmapObject bitmaps[MAX_BITMAPS];
Gfx spriteDisplayList[2][2176] __attribute__((aligned(16)));
Vtx bitmapVertices[2][128][4];

//INCLUDE_ASM("asm/nonmatchings/system/sprite", initializeBitmaps);

void initializeBitmaps(void) {

    u16 i, j, k;

    for (i = 0; i < MAX_BITMAPS; i++) {
        bitmaps[i].flags = 0;
        bitmaps[i].renderingFlags = 0;
        bitmaps[i].spriteNumber = 0;
        bitmaps[i].vtxIndex = 0;
        bitmaps[i].viewSpacePosition.x = 0;
        bitmaps[i].viewSpacePosition.y = 0;
        bitmaps[i].viewSpacePosition.z = 0;
        bitmaps[i].scaling.x = 1.0f;
        bitmaps[i].scaling.y = 1.0f;
        bitmaps[i].scaling.z = 1.0f;
        bitmaps[i].rotation.x = 0;
        bitmaps[i].rotation.y = 0;
        bitmaps[i].rotation.z = 0;
        bitmaps[i].rgba.r = 255.0f;
        bitmaps[i].rgba.g = 255.0f;
        bitmaps[i].rgba.b = 255.0f;
        bitmaps[i].rgba.a = 255.0f;
    }

    for (j = 0; j < 2; j++) {
        for (k = 0; k < 128; k++) {
            bitmapVertices[j][k][0].v.flag = 0;
            bitmapVertices[j][k][1].v.flag = 0;
            bitmapVertices[j][k][2].v.flag = 0;
            bitmapVertices[j][k][3].v.flag = 0;
        }
    }

    bitmapCounter = 0;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", resetBitmaps);

void resetBitmaps(void) {

    int i = 0;

    bitmapCounter = 0;

    while (i < MAX_BITMAPS) {
        bitmaps[i].flags = 0;
        i++;
    }

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapWithSize);

// unused
u16 setBitmapWithSize(u8 *timg, u8 *pal, s32 width, s32 height, s32 fmt, s32 size, u32 arg6, u32 arg7, u16 flags) {

    u16 result;

    result = bitmapCounter;

    if (bitmapCounter < MAX_BITMAPS) {
        bitmaps[bitmapCounter].timg = timg;
        bitmaps[bitmapCounter].pal = pal;
        bitmaps[bitmapCounter].width = width;
        bitmaps[bitmapCounter].height = height;
        bitmaps[bitmapCounter].fmt = fmt;
        bitmaps[bitmapCounter].pixelSize = size;
        bitmaps[bitmapCounter].flags = flags | BITMAP_ACTIVE;
        bitmaps[bitmapCounter].renderingFlags = 0;
        bitmapCounter++;
    } else {
        result = 0xFFFF;
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmap);

u16 setBitmap(u8 *timg, u16 *pal, u16 flags) {

    u16 bitmapIndex = bitmapCounter;

    if (bitmapCounter < MAX_BITMAPS) {
        bitmaps[bitmapCounter].flags = flags | BITMAP_ACTIVE;
        bitmaps[bitmapCounter].renderingFlags = 0;
        bitmaps[bitmapCounter].timg = timg;
        bitmaps[bitmapCounter].pal = pal;
        bitmapCounter++;
    } else {
        bitmapIndex = 0xFFFF;
    }

    return bitmapIndex;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapAnchorAlignment);

bool setBitmapAnchorAlignment(u16 index, u16 horizontalAlignment, u16 verticalAlignment) {

    bool result = FALSE;

    u32 horizontalFlags;
    u32 verticalFlags;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].renderingFlags &= ~BITMAP_ANCHOR_MASK;

            horizontalFlags = BITMAP_ANCHOR_H(horizontalAlignment);
            bitmaps[index].renderingFlags |= horizontalFlags;

            verticalFlags = BITMAP_ANCHOR_V(verticalAlignment);
            bitmaps[index].renderingFlags |= verticalFlags;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapAxisMapping);

bool setBitmapAxisMapping(u16 index, u16 mode) {

    bool result = FALSE;
    int temp;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].renderingFlags &= ~BITMAP_AXIS_MAPPING_MASK;
            temp = BITMAP_AXIS(mode);
            bitmaps[index].renderingFlags |= temp;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapTriangleWinding);

bool setBitmapTriangleWinding(u16 index, u16 reverseWinding) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            if (reverseWinding) {
                bitmaps[index].renderingFlags |= SPRITE_RENDERING_REVERSE_WINDING;
            } else {
                bitmaps[index].renderingFlags &= ~SPRITE_RENDERING_REVERSE_WINDING;
            }

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapFlip);

bool setBitmapFlip(u16 index, bool flipHorizontal, bool flipVertical) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            if (flipHorizontal) {
                bitmaps[index].renderingFlags |= BITMAP_RENDERING_FLIP_HORIZONTAL;
            }

            if (flipVertical) {
               bitmaps[index].renderingFlags |= BITMAP_RENDERING_FLIP_VERTICAL;
            }

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapBlendMode);

bool setBitmapBlendMode(u16 index, u16 blendMode) {

    bool result = FALSE;
    int temp;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].renderingFlags &= ~BITMAP_BLEND_MODE_MASK;
            temp = BITMAP_BLEND(blendMode);
            bitmaps[index].renderingFlags |= temp;

            result = TRUE;

        }

    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapViewSpacePosition);

bool setBitmapViewSpacePosition(u16 index, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].viewSpacePosition.x = x;
            bitmaps[index].viewSpacePosition.y = y;
            bitmaps[index].viewSpacePosition.z = z;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapScale);

bool setBitmapScale(u16 index, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].scaling.x = x;
            bitmaps[index].scaling.y = y;
            bitmaps[index].scaling.z = z;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapRotation);

bool setBitmapRotation(u16 index, f32 x, f32 y, f32 z) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].rotation.x = x;
            bitmaps[index].rotation.y = y;
            bitmaps[index].rotation.z = z;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapRGBA);

bool setBitmapRGBA(u16 index, u8 r, u8 g, u8 b, u8 a) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].rgba.r = r;
            bitmaps[index].rgba.g = g;
            bitmaps[index].rgba.b = b;
            bitmaps[index].rgba.a = a;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapAnchor);

bool setBitmapAnchor(u16 index, s16 anchorX, s16 anchorY) {

    bool result = FALSE;

    if (index < MAX_BITMAPS) {

        if (bitmaps[index].flags & BITMAP_ACTIVE) {

            bitmaps[index].anchorX = anchorX;
            bitmaps[index].anchorY = anchorY;

            result = TRUE;

        }
    }

    return result;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", setSpriteDMAInfo);

u8* setSpriteDMAInfo(u16 index, u32 *spritesheetIndex, u8 *timg, u8 *romAddr) {

    u32 offset = spritesheetIndex[index];

    setSpriteAssetDescriptors(romAddr + offset, timg, getTextureLength(index, spritesheetIndex));

    return timg;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", getTextureLength);

u32 getTextureLength(u16 spriteIndex, u32 spritesheetIndex[]) {

    u16 counter = spriteIndex + 1;

    // check if next sprite has same address (some sprites are reused with different palettes)
    if (spritesheetIndex[counter] == spritesheetIndex[spriteIndex]) {

        while (spritesheetIndex[counter] == spritesheetIndex[spriteIndex]) {
            counter++;
        }

    }

    return spritesheetIndex[counter] - spritesheetIndex[spriteIndex];

}


//INCLUDE_ASM("asm/nonmatchings/system/sprite", setBitmapBlendModeDisplayList);

inline Gfx* setBitmapBlendModeDisplayList(Gfx* dl, u16 blendMode) {

    switch (blendMode) {
        case SPRITE_BLEND_DEFAULT:
            break;
        case SPRITE_BLEND_OPAQUE:
            gDPSetCombineMode(dl++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            gDPSetRenderMode(dl++, G_RM_AA_ZB_OPA_SURF, G_RM_NOOP2);
            break;
        //  Alpha-modulated blending (for fading/transparency control)
        case SPRITE_BLEND_ALPHA_MODULATED:
            *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIA, G_CC_MODULATEIA);
            *dl++ = (Gfx)gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            break;
        // Alpha-decal with Z-buffer (for sprites with baked alpha)
        case SPRITE_BLEND_ALPHA_DECAL:
            *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            *dl++ = (Gfx)gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            break;
        // Alpha-decal without Z-buffer
        case SPRITE_BLEND_ALPHA_DECAL_NO_Z:
            *dl++ = (Gfx)gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            *dl++ = (Gfx)gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
            break;
    }

    return dl++;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", calculateSceneNodePosition);

inline void calculateSceneNodePosition(Vec3f* calculatedPosition, BitmapObject* sprite) {

    s32 width;
    s32 height;
    f32 scaleX;
    f32 scaleY;
    s32 scaledWidth;
    s32 scaledHeight;

    width = sprite->width;
    scaleX = sprite->scaling.x;
    height = sprite->height;
    scaleY = sprite->scaling.y;

    calculatedPosition->x = sprite->viewSpacePosition.x;
    calculatedPosition->y = sprite->viewSpacePosition.y;
    calculatedPosition->z = sprite->viewSpacePosition.z;

    scaledWidth = (width / 2) * scaleX;
    scaledHeight  = (height / 2) * scaleY;

    if (((sprite->renderingFlags >> BITMAP_ANCHOR_H_SHIFT) & 3) == SPRITE_ANCHOR_POSITIVE) {
        calculatedPosition->x = sprite->viewSpacePosition.x + scaledWidth;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_H_SHIFT) & 3) == SPRITE_ANCHOR_NEGATIVE) {
        calculatedPosition->x = sprite->viewSpacePosition.x - scaledWidth;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_V_SHIFT) & 3) == SPRITE_ANCHOR_POSITIVE) {
        calculatedPosition->y = sprite->viewSpacePosition.y + scaledHeight;
    }
    if (((sprite->renderingFlags >> BITMAP_ANCHOR_V_SHIFT) & 3) == SPRITE_ANCHOR_NEGATIVE) {
        calculatedPosition->y = sprite->viewSpacePosition.y - scaledHeight;
    }

}


//INCLUDE_ASM("asm/nonmatchings/system/sprite", generateBitmapDisplayList);

Gfx* generateBitmapDisplayList(Gfx* dl, BitmapObject* bitmap, u16 spriteNumber) {

    u16 vtxIndex;

    u32 textureDimensions;
    u16 textureOffset;
    u16 textureHeight;
    u16 textureWidth;
    u16 textureSize;

    u16 remainingSize;


    bitmap->spriteNumber = spriteNumber;

    dl = setBitmapBlendModeDisplayList(dl, (bitmap->renderingFlags >> BITMAP_BLEND_SHIFT) & 7);

    *dl++ = (Gfx)gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);

    if (bitmap->flags & BITMAP_USE_BILINEAR_FILTERING) {
        *dl++ = (Gfx)gsDPSetTextureFilter(G_TF_BILERP);
    } else {
        *dl++ = (Gfx)gsDPSetTextureFilter(G_TF_POINT);
    }

    switch (bitmap->pixelSize) {

        case G_IM_SIZ_4b:
            textureHeight = 4096 / bitmap->width;
            textureWidth = bitmap->width / 2;
            break;

        case G_IM_SIZ_8b:
            textureHeight = 2048 / bitmap->width;
            textureWidth = bitmap->width;
            break;

        case G_IM_SIZ_16b:
            textureHeight = 2048 / bitmap->width;
            textureWidth = bitmap->width * 2;
            break;

        case G_IM_SIZ_32b:
            textureHeight = 2048 / bitmap->width;
            textureWidth = bitmap->width * 4;
            break;

    }

    remainingSize = bitmap->height;

    textureOffset = 0;
    textureDimensions = 0;
    vtxIndex = 0;

    do {

        textureSize = remainingSize;

        if (textureSize > textureHeight) {
          textureSize = textureHeight;
        }

        setupBitmapVertices((&bitmapVertices[gGraphicsBufferIndex][bitmap->spriteNumber + vtxIndex]),
            bitmap->width,
            bitmap->height,
            textureSize,
            textureOffset,
            bitmap->renderingFlags & BITMAP_RENDERING_FLIP_HORIZONTAL,
            bitmap->renderingFlags & BITMAP_RENDERING_FLIP_VERTICAL,
            bitmap->anchorX,
            bitmap->anchorY,
            bitmap->renderingFlags,
            bitmap->rgba.r,
            bitmap->rgba.g,
            bitmap->rgba.b,
            bitmap->rgba.a
        );

        dl = loadBitmapTexture(dl, bitmap, textureDimensions, textureSize);

        *dl++ = (Gfx)gsSPVertex(&bitmapVertices[gGraphicsBufferIndex][bitmap->spriteNumber + vtxIndex][0], 4, 0);

        // append triangle commands
        if (bitmap->renderingFlags & SPRITE_RENDERING_REVERSE_WINDING) {
          *(dl++) = (Gfx)gsSP2Triangles(0, 2, 1, 0, 0, 3, 2, 0);
        }
        else {
          *(dl++) = (Gfx)gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0);
        }

        remainingSize -= textureSize;
        textureOffset += textureSize;
        vtxIndex++;

        textureDimensions += textureSize * textureWidth;
        *(dl++) = (Gfx)gsDPPipeSync();

    } while (remainingSize);

    *(dl++) = (Gfx)gsSPEndDisplayList();
    bitmap->vtxIndex = vtxIndex;

    return dl;

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", processBitmapSceneNode);

static void processBitmapSceneNode(BitmapObject* sprite, Gfx *dl) {

    Vec3f vec;

    u16 spriteIndex;

    // adjust scaling if needed
    calculateSceneNodePosition(&vec, sprite);

    spriteIndex = addSceneNode(dl, (sprite->flags & (0x8 | SCENE_NODE_UPDATE_SCALE | SCENE_NODE_UPDATE_ROTATION | SCENE_NODE_TRANSFORM_EXEMPT)) | SCENE_NODE_Z_OFFSET);

    addSceneNodePosition(spriteIndex, vec.x, vec.y, vec.z);
    addSceneNodeScaling(spriteIndex, sprite->scaling.x, sprite->scaling.y, sprite->scaling.z);
    addSceneNodeRotation(spriteIndex, sprite->rotation.x, sprite->rotation.y, sprite->rotation.z);

}

//INCLUDE_ASM("asm/nonmatchings/system/sprite", updateBitmaps);

void updateBitmaps(void) {

    u16 i;

    Gfx *dlStartPosition;
    Gfx *dl = spriteDisplayList[gGraphicsBufferIndex];

    u16 spriteNumber = 0;

    for (i = 0; i < MAX_BITMAPS; i++) {

        if (bitmaps[i].flags & BITMAP_ACTIVE) {

            setBitmapFormat(&bitmaps[i], bitmaps[i].timg, bitmaps[i].pal);

            dlStartPosition = dl;
            dl = generateBitmapDisplayList(dl, &bitmaps[i], spriteNumber);

            processBitmapSceneNode(&bitmaps[i], dlStartPosition);

            spriteNumber += bitmaps[i].vtxIndex;
            bitmaps[i].flags &= ~BITMAP_ACTIVE;

       }
   }

    if (dl - spriteDisplayList[gGraphicsBufferIndex] >= 2176) {
        __assert("EX", "s:/system/sprite.c", 820);
    }

}
