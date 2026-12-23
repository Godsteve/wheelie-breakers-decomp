/* game/engine/system_effect_part4.c  0x80023F48-0x800246C0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void BpcDevice_SetMatrix(void *renderer, s32 kind, f32 mtx[4][4]);
s32 BpcEffect_Start(s32 arg0, void **arg1);
void EffectManager_AddDraw(EffectManager *self, Effect *effect);
void EffectManager_AddDraw2D(EffectManager *self, Effect *effect);
void EffectManager_ClearDraw(EffectManager *self);
s32 EffectManager_CreateEffect(EffectManager *self, s32 arg1);
void EffectManager_Draw(EffectManager *self, f32 projMtx[4][4], Mtx34f *mtx);
void EffectManager_Draw2D(EffectManager *self, f32 projMtx[4][4], Mtx34f *mtx);
s32 EffectManager_GetTickStep(EffectManager *self);
void Effect_Draw(Effect *effect, void *renderer);
Effect *Effect_ctor(Effect *self, s32 arg1, s32 arg2, s32 arg3);
void GXGetCullMode(s32 *mode);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetAlphaUpdate(u8 enable);
void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetCullMode(s32 mode);
void GXSetNumTexGens(u8 count);
void GXSetProjection(f32 mtx[4][4], s32 type);
void GXSetTexCoordGen2(s32 coord, s32 func, s32 source, u32 mtx, u8 normalize, u32 postMtx);
void GXSetVtxAttrFmt(s32 format, s32 attr, s32 count, s32 type, u8 frac);
void GXSetZCompLoc(u8 beforeTex);
void GXSetZMode(u8 compare, s32 func, u8 update);
extern CLwGraphics *g_graphics;
s32 operator_new(s32 arg0, s32 arg1);

/* 80023F48 size 0xD4 proven: removes an effect file */
typedef struct EffectFile { void *defs; void **textures; s32 textureCount; } EffectFile;
typedef struct Effects { void *workBuffer; void *device; void *renderer; EffectFile *files[100]; } Effects;
void BpcTexture_Release(void *renderer, void *texture);
void operator_delete_array(void *memory);
void BpcDef_DestroyGroup(void *defs);
void __dl__FPv(void *memory);

/* Frees a loaded effect file with its textures and definitions. index is its place in the list of 100; an empty
 * place is ignored. */
void EffectManager_UnloadFile(Effects *self, s32 index) {
    s32 i;

    if (index < 0 || index >= 100) {
        return;
    }
    if (self->files[index] == NULL) {
        return;
    }
    for (i = 0; i < self->files[index]->textureCount; i++) {
        /* Give back the textures first, then the list of them and the definitions. */
        BpcTexture_Release(self->renderer, self->files[index]->textures[i]);
    }
    if (self->files[index]->textures != NULL) {
        operator_delete_array(self->files[index]->textures);
        self->files[index]->textures = NULL;
    }
    self->files[index]->textureCount = 0;
    BpcDef_DestroyGroup(self->files[index]->defs);
    if (self->files[index] != NULL) {
        __dl__FPv(self->files[index]);
        self->files[index] = NULL;
    }
}

/* 8002401C size 0x84 proven: finds the effect in the files */
s32 EffectManager_CreateEffect(EffectManager *self, s32 arg1) {
    void *sp8;
    s32 var_r3;
    void *temp_r3;
    void *temp_r6;

    temp_r3 = self->files[arg1];
    if (temp_r3 == NULL) {
        return 0;
    }
    if (BpcEffect_Start(M2C_FIELD(temp_r3, s32 *, 0), &sp8) != 0) {
        return 0;
    }
    var_r3 = operator_new(0x64, 1);
    if (var_r3 != 0) {
        temp_r6 = self->files[arg1];
        var_r3 = Effect_ctor((Effect *) var_r3, (s32) sp8, M2C_FIELD(temp_r6, s32 *, 4), M2C_FIELD(temp_r6, s32 *, 8));
    }
    return var_r3;
}

/* 800240A0 size 0x24 proven: list of 512 */
/* Puts an effect into the list of 3D effects to draw this frame. When 512 are waiting, it is ignored. */
void EffectManager_AddDraw(EffectManager *self, Effect *effect) {
    if ((u32)self->drawCount < 512) {
        self->drawList[self->drawCount++] = effect;
    }
}

/* 800240C4 size 0x2CC proven: sorted draw with view matrix */
/* Draws all 3D effects collected for this frame. projMtx is the projection and mtx the camera matrix. */
void EffectManager_Draw(EffectManager *self, f32 projMtx[4][4], Mtx34f *mtx) {
    f32 viewMtx[4][4];
    s32 cullMode;
    u32 i;
    s32 row;
    s32 column;

    /* Nothing to draw, so leave the graphics state alone. */
    if (self->drawCount == 0) {
        return;
    }
    /* The effect library wants a 4 x 4 matrix, so add the last row 0 0 0 1. */
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 4; column++) {
            viewMtx[row][column] = mtx->m[row][column];
        }
    }
    viewMtx[3][0] = viewMtx[3][1] = viewMtx[3][2] = 0.0f;
    viewMtx[3][3] = 1.0f;
    BpcDevice_SetMatrix(self->renderer, 1, viewMtx);
    /* 0 = perspective. */
    GXSetProjection(projMtx, 0);
    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    /* Test the depth but do not write it, because effects are see-through. */
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(4, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(5, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(6, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(7, 1, 4, 0x3C, 0, 0x7D);
    GXSetAlphaUpdate(0);
    /* Vertex format 6 is the one used by the effects. */
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 10, 1, 4, 0);
    GXSetVtxAttrFmt(6, 11, 1, 5, 0);
    GXSetVtxAttrFmt(6, 13, 1, 4, 0);
    for (i = 0; i < self->drawCount; i++) {
        Effect_Draw(self->drawList[i], self->renderer);
    }
    /* Put the drawing state back. */
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(cullMode);
}

/* 80024390 size 0x24 tested: list of 16 | live: off (each alone): the sparkle at the deck counter after RacerDuel_ReturnMonsterToDeck is missing, with them it shows */
/* Puts an effect into the list of 2D effects to draw this frame. When 16 are waiting, it is ignored. */
void EffectManager_AddDraw2D(EffectManager *self, Effect *effect) {
    if ((u32)self->drawCount2D < 16) {
        self->drawList2D[self->drawCount2D++] = effect;
    }
}

/* 800243B4 size 0x2CC tested: drawn after the 3D layers with layer 18 matrices | live: off (each alone): the sparkle at the deck counter after RacerDuel_ReturnMonsterToDeck is missing, with them it shows */
/* Draws all 2D effects collected for this frame. The same as EffectManager_Draw, but with an orthographic
 * projection. */
void EffectManager_Draw2D(EffectManager *self, f32 projMtx[4][4], Mtx34f *mtx) {
    f32 viewMtx[4][4];
    s32 cullMode;
    u32 i;
    s32 row;
    s32 column;

    /* Nothing to draw, so leave the graphics state alone. */
    if (self->drawCount2D == 0) {
        return;
    }
    /* The effect library wants a 4 x 4 matrix, so add the last row 0 0 0 1. */
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 4; column++) {
            viewMtx[row][column] = mtx->m[row][column];
        }
    }
    viewMtx[3][0] = viewMtx[3][1] = viewMtx[3][2] = 0.0f;
    viewMtx[3][3] = 1.0f;
    BpcDevice_SetMatrix(self->renderer, 1, viewMtx);
    /* 1 = orthographic. */
    GXSetProjection(projMtx, 1);
    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    /* Test the depth but do not write it, because effects are see-through. */
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(4, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(5, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(6, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(7, 1, 4, 0x3C, 0, 0x7D);
    GXSetAlphaUpdate(0);
    /* Vertex format 6 is the one used by the effects. */
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 10, 1, 4, 0);
    GXSetVtxAttrFmt(6, 11, 1, 5, 0);
    GXSetVtxAttrFmt(6, 13, 1, 4, 0);
    for (i = 0; i < self->drawCount2D; i++) {
        Effect_Draw(self->drawList2D[i], self->renderer);
    }
    /* Put the drawing state back. */
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(cullMode);
}

/* 80024680 size 0x30 proven: 100, 200 or 300 by frame rate flags */
/* Returns how far effects move on per frame: 100 at 60 frames per second, 200 at 30 and 300 at 20. This keeps
 * their speed the same. */
s32 EffectManager_GetTickStep(EffectManager *self) {
    s32 step = 100;

    if (g_graphics->halfRate) {
        step = 200;
    } else if (g_graphics->thirdRate) {
        step = 300;
    }
    return step;
}

/* 800246B0 size 0x10 proven: clears both counts at the end of the frame */
void EffectManager_ClearDraw(EffectManager *self) {
    self->drawCount = 0;
    self->drawCount2D = 0;
}
