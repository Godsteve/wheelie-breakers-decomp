/* lib/libs/middleware_particle_bpc_loader__801BB688.c: Bpc_LoadRootCurveAlt. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BB688 size 0x530 likely: used when ctx+0x8208 == 1 */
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

/* Reads a track without random ranges and without any change of signs. The first word is the kind: 1 movement,
 * 2 constant, 5 nothing to read. Returns the position behind the data, or NULL for an unknown kind. */
u32 *Bpc_LoadRootCurveAlt(BpcTrackDef *def, u32 *data) {
    s32 type = Bpc_ReadS32(data);

    data = SKIP(data, 4);
    switch (type) {
    case 1:
        /* movement: start value, speed, acceleration and jerk */
        BpcTrackDef_Init(def, BPC_TRACK_MOTION);
        def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
        def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
        def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
        def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
        def->velocity.x = Bpc_ReadF32(*(f32 *) &data[4]);
        def->velocity.y = Bpc_ReadF32(*(f32 *) &data[5]);
        def->velocity.z = Bpc_ReadF32(*(f32 *) &data[6]);
        def->velocity.w = Bpc_ReadF32(*(f32 *) &data[7]);
        def->u.motion.acceleration.x = Bpc_ReadF32(*(f32 *) &data[8]);
        def->u.motion.acceleration.y = Bpc_ReadF32(*(f32 *) &data[9]);
        def->u.motion.acceleration.z = Bpc_ReadF32(*(f32 *) &data[10]);
        def->u.motion.acceleration.w = Bpc_ReadF32(*(f32 *) &data[11]);
        def->u.motion.jerk.x = Bpc_ReadF32(*(f32 *) &data[12]);
        def->u.motion.jerk.y = Bpc_ReadF32(*(f32 *) &data[13]);
        def->u.motion.jerk.z = Bpc_ReadF32(*(f32 *) &data[14]);
        def->u.motion.jerk.w = Bpc_ReadF32(*(f32 *) &data[15]);
        /* no random parts */
        BPC_VEC4_SET(def->valueRange, 0.0f, 0.0f, 0.0f, 1.0f);
        BPC_VEC4_SET(def->velocityRange, 0.0f, 0.0f, 0.0f, 1.0f);
        BPC_VEC4_SET(def->u.motion.accelerationRange, 0.0f, 0.0f, 0.0f, 1.0f);
        return SKIP(data, 0x40);
    case 2:
        /* constant: one vector */
        def->type = BPC_TRACK_CONST;
        def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
        def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
        def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
        def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
        BPC_VEC4_SET(def->valueRange, 0.0f, 0.0f, 0.0f, 1.0f);
        return SKIP(data, 0x10);
    case 5:
        return data;
    default:
        return NULL;
    }
}
