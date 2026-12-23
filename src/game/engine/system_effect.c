/* game/engine/system_effect.c  0x80023740-0x800238CC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void BpcEffect_Delete(void *instance);
void Effect_SetPos(Effect *self, Vec3f value);
void Effect_SetRot(Effect *self, Vec3f value);
void Effect_SetScale(Effect *self, Vec3f scale);
Effect *Effect_ctor(Effect *self, void *instance, void *textures, s32 textureCount);
Effect *Effect_dtor(Effect *self, s16 inCharge);
void Mtx34_ctor(Mtx34f *self);
void Mtx34_dtor(Mtx34f *self, s32 inCharge);
void __dl__FPv(void *p);

/* 80023740 size 0xBC proven: creates an instance through EffectManager_CreateEffect */
/* Constructor of an effect. It starts at the origin with scale 1 and no rotation, and uses pos, scale and rot,
 * not a matrix. */
Effect *Effect_ctor(Effect *self, void *instance, void *textures, s32 textureCount) {
    Vec3f pos; Vec3f scale; Vec3f rot;

    Mtx34_ctor(&self->mtx);
    self->instance = instance;
    self->textures = textures;
    self->textureCount = textureCount;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    self->flags = 0;
    return self;
}

/* 800237FC size 0x64 proven: releases the instance */
/* Destructor of an effect: deletes the instance in the effect library, and the object too when inCharge is
 * above 0. */
Effect *Effect_dtor(Effect *self, s16 inCharge) {
    if (self != NULL) {
        BpcEffect_Delete(self->instance);
        Mtx34_dtor(&self->mtx, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 80023860 size 0x28 proven: vector at 10 */
/* Sets the position of the effect. Clearing flag 1 makes it use pos, rot and scale instead of the matrix. */
void Effect_SetPos(Effect *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->pos.x = x;
    self->pos.y = y;
    self->pos.z = z;
    self->flags &= ~1;
}

/* 80023888 size 0x1C proven: vector at 1C */
/* Sets the scale of the effect. */
void Effect_SetScale(Effect *self, Vec3f scale) {
    f32 z, y, x;

    x = scale.x;
    y = scale.y;
    z = scale.z;

    self->scale.x = x;
    self->scale.y = y;
    self->scale.z = z;
}

/* 800238A4 size 0x28 proven: vector at 28 */
/* Sets the rotation of the effect. Clearing flag 1 makes it use pos, rot and scale instead of the matrix. */
void Effect_SetRot(Effect *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->rot.x = x;
    self->rot.y = y;
    self->rot.z = z;
    self->flags &= ~1;
}
