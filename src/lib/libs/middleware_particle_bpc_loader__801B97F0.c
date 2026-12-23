/* lib/libs/middleware_particle_bpc_loader__801B97F0.c: Bpc_LoadMotionCurve. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B97F0 size 0x760 likely: position in the library object order, behaviour and call structure */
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

/* kind: BPC_KIND_POSITION or BPC_KIND_ROTATION, which have other axes in the file */
enum { BPC_KIND_POSITION, BPC_KIND_ROTATION };

/* Reads a track that moves by itself: start value, speed, acceleration and change of the acceleration (jerk). x
 * is negated for positions, y and z for rotations, to change the handedness. Returns the position behind the
 * 0x40 bytes. */
u32 *Bpc_LoadMotionCurve(BpcTrackDef *def, s32 kind, u32 *data) {
    BpcTrackDef_Init(def, BPC_TRACK_MOTION);
    switch (kind) {
    /* position: x changes its sign */
    case BPC_KIND_POSITION:
        def->value.x = Bpc_ReadF32(-*(f32 *) &data[0]);
        def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
        def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
        def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
        def->velocity.x = Bpc_ReadF32(-*(f32 *) &data[4]);
        def->velocity.y = Bpc_ReadF32(*(f32 *) &data[5]);
        def->velocity.z = Bpc_ReadF32(*(f32 *) &data[6]);
        def->velocity.w = Bpc_ReadF32(*(f32 *) &data[7]);
        def->u.motion.acceleration.x = Bpc_ReadF32(-*(f32 *) &data[8]);
        def->u.motion.acceleration.y = Bpc_ReadF32(*(f32 *) &data[9]);
        def->u.motion.acceleration.z = Bpc_ReadF32(*(f32 *) &data[10]);
        def->u.motion.acceleration.w = Bpc_ReadF32(*(f32 *) &data[11]);
        def->u.motion.jerk.x = Bpc_ReadF32(-*(f32 *) &data[12]);
        def->u.motion.jerk.y = Bpc_ReadF32(*(f32 *) &data[13]);
        def->u.motion.jerk.z = Bpc_ReadF32(*(f32 *) &data[14]);
        def->u.motion.jerk.w = Bpc_ReadF32(*(f32 *) &data[15]);
        break;
    /* rotation: y and z change their signs */
    case BPC_KIND_ROTATION:
        def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
        def->value.y = Bpc_ReadF32(-*(f32 *) &data[1]);
        def->value.z = Bpc_ReadF32(-*(f32 *) &data[2]);
        def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
        def->velocity.x = Bpc_ReadF32(*(f32 *) &data[4]);
        def->velocity.y = Bpc_ReadF32(-*(f32 *) &data[5]);
        def->velocity.z = Bpc_ReadF32(-*(f32 *) &data[6]);
        def->velocity.w = Bpc_ReadF32(*(f32 *) &data[7]);
        def->u.motion.acceleration.x = Bpc_ReadF32(*(f32 *) &data[8]);
        def->u.motion.acceleration.y = Bpc_ReadF32(-*(f32 *) &data[9]);
        def->u.motion.acceleration.z = Bpc_ReadF32(-*(f32 *) &data[10]);
        def->u.motion.acceleration.w = Bpc_ReadF32(*(f32 *) &data[11]);
        def->u.motion.jerk.x = Bpc_ReadF32(*(f32 *) &data[12]);
        def->u.motion.jerk.y = Bpc_ReadF32(-*(f32 *) &data[13]);
        def->u.motion.jerk.z = Bpc_ReadF32(-*(f32 *) &data[14]);
        def->u.motion.jerk.w = Bpc_ReadF32(*(f32 *) &data[15]);
        break;
    }
    return SKIP(data, 0x40);
}
