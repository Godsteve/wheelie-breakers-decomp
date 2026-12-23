/* lib/libs/middleware_particle_bpc_device_part2.c  0x801C34A4-0x801C38EC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 BpcDevice_GetMatrix(s32 arg0, u32 arg1, s32 arg2);
s32 BpcDevice_SetMatrix(void *arg0, u32 arg1, s32 arg2);
void BpcDevice_SetNoTextureTev(s32 arg0, void *arg1);
void BpcDevice_SetNoTextureTev2(void);
void BpcMtx44_Identity(void *arg0);
void BpcTexture_Bind(s32 arg0, void *arg1);
f32 GXLoadPosMtxImm(s32 arg0, s32 arg1);
void GXLoadTexObj(s32 arg0, s32 arg1);
void GXSetChanCtrl(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void GXSetCurrentMtx(s32 arg0);
void GXSetNumChans(s32 arg0);
void GXSetNumIndStages(s32 arg0);
void GXSetNumTevStages(s32 arg0);
void GXSetNumTexGens(s32 arg0);
void GXSetTevOp(s32 arg0, s32 arg1);
void GXSetTevOrder(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
f32 PSMTXIdentity(void);
void TPLGetGXTexObjFromPalette(void *arg0, s32 arg1, u32 arg2);
void memcpy(u32 arg0, u32 arg1, s32 arg2);

/* 801C34A4 size 0x7C likely: position in the library object order, behaviour and call structure */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#include "wb/lib_r4f.h"

/* true if somebody else still uses the texture; takes one user away in that case */
#define DROP_REFERENCE(texture) ((texture)->references > 0 ? ((texture)->references--, 1) : 0)

/* Gives a texture back. As long as others share it only its counter goes down; the last user
   moves it from the list of used textures to the front of the free ones.
   Not finished: behind the test of the counter the original has a jump and a return that are never reached. */
void BpcTexture_Release(BpcViewSlot *view, BpcTexture *texture) {
    BpcTexture *previous;
    BpcTexture *current;

    if (DROP_REFERENCE(texture)) {
        return;
    }
    /* The texture is the first of the used ones. */
    previous = view->usedTextures;
    current = previous->next;
    if (previous == texture) {
        view->usedTextures = current;
        previous->next = view->freeTextures;
        view->freeTextures = previous;
        return;
    }
    /* Otherwise look for it, and remember the one before it to close the gap. */
    while (current != NULL) {
        if (current == texture) {
            previous->next = current->next;
            current->next = view->freeTextures;
            view->freeTextures = current;
            return;
        }
        previous = current;
        current = current->next;
    }
}
#endif

/* 801C3520 size 0xA4 likely: position in the library object order, behaviour and call structure */
void BpcTexture_Bind(s32 arg0, void *arg1) {
    GXSetNumTexGens(1);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevOp(M2C_FIELD(arg1, s32 *, 0x40), 0);
    GXSetTevOrder((u32) M2C_FIELD(arg1, s32 *, 0x40), M2C_FIELD(arg1, s32 *, 0x44), M2C_FIELD(arg1, s32 *, 0x3C), 4);
    TPLGetGXTexObjFromPalette(M2C_FIELD(arg1, void **, 0x30), M2C_FIELD(arg1, s32 *, 0x34), M2C_FIELD(arg1, u32 *, 0x38));
    GXLoadTexObj(M2C_FIELD(arg1, s32 *, 0x34), M2C_FIELD(arg1, s32 *, 0x3C));
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
}

/* 801C35C4 size 0x58 likely: position in the library object order, behaviour and call structure */
void BpcDevice_SetNoTextureTev(s32 arg0, void *arg1) {
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(M2C_FIELD(arg1, s32 *, 0x40), 4);
    GXSetTevOrder((u32) M2C_FIELD(arg1, s32 *, 0x40), 0xFF, 0xFF, 4);
}

/* 801C361C size 0x4C guess: second no-texture TEV setup */
void BpcDevice_SetNoTextureTev2(void) {
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0U, 0xFF, 0xFF, 4);
}

/* 801C3668 size 0x198 likely: 0x60 byte records */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into texture records and links them into the free list of the view. Returns
 * BPC_ERR_BUSY when the view has records already. */
s32 BpcTexture_InitPool(BpcViewSlot *view, BpcTexture *pool, u32 size) {
    u32 count = size / sizeof(BpcTexture);
    u32 i;

    if (view->freeTextures != NULL || view->usedTextures != NULL) {
        return BPC_ERR_BUSY;
    }
    /* can never be true, because count comes from size */
    if (size < count * sizeof(BpcTexture)) {
        return BPC_ERR_SMALL;
    }
    memset(pool, 0, size);
    view->freeTextures = pool;
    for (i = 1; i < count; i++) {
        view->freeTextures[i - 1].next = &view->freeTextures[i];
    }
    view->freeTextures[i - 1].next = NULL;
    return BPC_OK;
}
#pragma pop

/* 801C3800 size 0x64 likely: position in the library object order, behaviour and call structure */
s32 BpcDevice_SetMatrix(void *arg0, u32 arg1, s32 arg2) {
    if (arg1 == 1) {
        memcpy((u32) (arg0 + 0x10), (u32) arg2, 0x40);
    } else if (arg1 == 2) {
        GXLoadPosMtxImm(arg2, M2C_FIELD(arg0, s32 *, 0x58));
        GXSetCurrentMtx(M2C_FIELD(arg0, s32 *, 0x58));
    }
    return 0;
}

/* 801C3864 size 0x44 likely: position in the library object order, behaviour and call structure */
s32 BpcDevice_GetMatrix(s32 arg0, u32 arg1, s32 arg2) {
    if (arg1 != 1) {
        return 7;
    }
    memcpy((u32) arg2, arg0 + 0x10, 0x40);
    return 0;
}

/* 801C38A8 size 0x44 likely: position in the library object order, behaviour and call structure */
void BpcMtx44_Identity(void *arg0) {
    PSMTXIdentity();
    M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x38) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = 1.0f;
}
