/* lib/libs/middleware_particle_bpc_loader__801BA500.c: Bpc_LoadRootCurve. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BA500 size 0x2C4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

u32 *Bpc_LoadMotionCurve(BpcTrackDef *def, s32 kind, u32 *data);

/* kind: BPC_KIND_POSITION or BPC_KIND_ROTATION, which have other axes in the file */
enum { BPC_KIND_POSITION, BPC_KIND_ROTATION };

/* Reads a position or rotation track without random ranges. The first word is the kind: 1 movement, 2 constant,
 * 5 nothing to read. The ranges that a kind uses are set to 0 (w to 1). Returns the position behind the data, or
 * NULL for an unknown kind. */
u32 *Bpc_LoadRootCurve(BpcTrackDef *def, s32 kind, u32 *data) {
    s32 type = Bpc_ReadS32(data);

    data = SKIP(data, 4);
    switch (type) {
    case 1:
        /* movement: start value, speed, acceleration and jerk */
        data = Bpc_LoadMotionCurve(def, kind, data);
        BPC_VEC4_SET(def->valueRange, 0.0f, 0.0f, 0.0f, 1.0f);
        BPC_VEC4_SET(def->velocityRange, 0.0f, 0.0f, 0.0f, 1.0f);
        BPC_VEC4_SET(def->u.motion.accelerationRange, 0.0f, 0.0f, 0.0f, 1.0f);
        return data;
    case 2:
        /* constant: one vector, with the signs changed for the other handedness */
        def->type = BPC_TRACK_CONST;
        switch (kind) {
        case BPC_KIND_POSITION:
            def->value.x = Bpc_ReadF32(-*(f32 *) &data[0]);
            def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
            def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
            def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
            break;
        case BPC_KIND_ROTATION:
            def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
            def->value.y = Bpc_ReadF32(-*(f32 *) &data[1]);
            def->value.z = Bpc_ReadF32(-*(f32 *) &data[2]);
            def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
            break;
        }
        BPC_VEC4_SET(def->valueRange, 0.0f, 0.0f, 0.0f, 1.0f);
        return SKIP(data, 0x10);
    case 5:
        return data;
    default:
        return NULL;
    }
}
