/* game/engine/system_effect__8002398C.c: Effect_Update. Belongs to game/engine/system_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 8002398C size 0x1FC proven: advances the instance by the tick step */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct EffectVec4 {
    f32 x, y, z, w;
};
struct BpcEffect {
    u8 unk0[0x60];
    f32 mtx[4][4]; /* 0x60 */
    u8 unkA0[0x180];
    EffectVec4 scale; /* 0x220 */
};
struct EffectView {
    BpcEffect *instance; /* 0x00 */
    void *textures; /* 0x04 */
    s32 textureCount; /* 0x08 */
    u32 flags; /* 0x0C, bit 0: use mtx instead of pos, scale and rot */
    VEC3 pos; /* 0x10 */
    VEC3 scale; /* 0x1C */
    VEC3 rot; /* 0x28 */
    MTX34 mtx; /* 0x34 */
};
extern void *g_effectManager;
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void Mtx34_SetTrans(MTX34 *self, const VEC3 *pos);
void Mtx34_SetRotXYZRad(MTX34 *self, f32 x, f32 y, f32 z);
MTX34 *Mtx34_MultAssign(MTX34 *self, const MTX34 *other);
void *memcpy(void *dest, const void *src, u32 size);
s32 EffectManager_GetTickStep(void *self);
void BpcEffect_Update(BpcEffect *self, s32 ticks);

/* passes scale and matrix to the effect library and advances the effect by one frame */
void Effect_Update(EffectView *self) {
    f32 mtx[4][4];
    EffectVec4 scale;
    s32 step;
    s32 i;

    scale.x = self->scale.x;
    scale.y = self->scale.y;
    scale.z = self->scale.z;
    scale.w = 0.0f;
    self->instance->scale.x = scale.x;
    self->instance->scale.y = scale.y;
    self->instance->scale.z = scale.z;
    self->instance->scale.w = scale.w;
    if (self->flags & 1) {
        for (i = 0; i < 3; i++) {
            mtx[i][0] = self->mtx.m[i][0];
            mtx[i][1] = self->mtx.m[i][1];
            mtx[i][2] = self->mtx.m[i][2];
            mtx[i][3] = self->mtx.m[i][3];
        }
    } else {
        MTX34 world;
        MTX34 rotation;

        Mtx34_ctor(&world);
        Mtx34_ctor(&rotation);
        Mtx34_SetTrans(&world, &self->pos);
        Mtx34_SetRotXYZRad(&rotation, self->rot.x, self->rot.y, self->rot.z);
        Mtx34_MultAssign(&world, &rotation);
        for (i = 0; i < 3; i++) {
            f32 w, z, y, x;

            x = world.m[i][0];
            y = world.m[i][1];
            z = world.m[i][2];
            w = world.m[i][3];
            mtx[i][0] = x;
            mtx[i][1] = y;
            mtx[i][2] = z;
            mtx[i][3] = w;
        }
        Mtx34_dtor(&rotation, -1);
        Mtx34_dtor(&world, -1);
    }
    mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    mtx[3][3] = 1.0f;
    memcpy(self->instance->mtx, mtx, sizeof(mtx));
    step = EffectManager_GetTickStep(g_effectManager);
    if (step == 300) {
        for (i = 0; i < 3; i++) {
            BpcEffect_Update(self->instance, 100);
        }
    } else {
        BpcEffect_Update(self->instance, step);
    }
}
}
#pragma cplusplus reset
