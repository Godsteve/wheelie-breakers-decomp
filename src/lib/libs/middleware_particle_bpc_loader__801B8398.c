/* lib/libs/middleware_particle_bpc_loader__801B8398.c: Bpc_LoadPatternCurves. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B8398 size 0x36C likely: fills two curves 0x80 apart */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

static inline s32 BpcTrackDef_Init(BpcTrackDef *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    *(u32 *) self->unk8 = 0;
    return 1;
}

#define BPC_TEXTURE_MAX 32

/* texture coordinates of one part of a texture, which may scroll: position, size, speed, texture */
u32 *Bpc_LoadPatternCurves(BpcTrackDef *first, BpcNodeDef *node, BpcLoadState *state, u32 *data) {
    BpcTrackDef *second = first + 1;
    s32 texture;

    BpcTrackDef_Init(first, BPC_TRACK_MOTION);
    BpcTrackDef_Init(second, BPC_TRACK_MOTION);
    BPC_VEC4_SET(first->valueRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(second->valueRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(first->velocityRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(second->velocityRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(first->u.motion.acceleration, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(second->u.motion.acceleration, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(first->u.motion.accelerationRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(second->u.motion.accelerationRange, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(first->u.motion.jerk, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(second->u.motion.jerk, 0.0f, 0.0f, 0.0f, 0.0f);
    BPC_VEC4_SET(first->value, Bpc_ReadF32(*(f32 *) &data[0]), Bpc_ReadF32(*(f32 *) &data[1]), 0.0f, 0.0f);
    BPC_VEC4_SET(second->value, Bpc_ReadF32(*(f32 *) &data[0]) + Bpc_ReadF32(*(f32 *) &data[2]), Bpc_ReadF32(*(f32 *) &data[1]) + Bpc_ReadF32(*(f32 *) &data[3]), 0.0f, 0.0f);
    BPC_VEC4_SET(first->velocity, Bpc_ReadF32(*(f32 *) &data[4]), Bpc_ReadF32(*(f32 *) &data[5]), 0.0f, 0.0f);
    BPC_VEC4_SET(second->velocity, Bpc_ReadF32(*(f32 *) &data[4]), Bpc_ReadF32(*(f32 *) &data[5]), 0.0f, 0.0f);
    texture = Bpc_ReadS32(&data[8]);
    if (texture >= BPC_TEXTURE_MAX) {
        return NULL;
    }
    state->textures[0] = texture;
    return SKIP(data, 0x24);
}
