/* lib/libs/middleware_particle_bpc_loader__801B9F50.c: Bpc_LoadVec3Curve. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B9F50 size 0x5B0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

u32 *Bpc_LoadMotionCurve(BpcTrackDef *def, s32 kind, u32 *data);

/* kind: BPC_KIND_POSITION or BPC_KIND_ROTATION, which have other axes in the file */
enum { BPC_KIND_POSITION, BPC_KIND_ROTATION };

/* a motion curve, then its random ranges */
u32 *Bpc_LoadVec3Curve(BpcTrackDef *def, s32 kind, u32 *data) {
    u32 *range;

    data = Bpc_LoadMotionCurve(def, kind, data);
    range = data;
    switch (kind) {
    case BPC_KIND_POSITION:
        def->valueRange.x = Bpc_ReadF32(-*(f32 *) &data[0]);
        def->valueRange.y = Bpc_ReadF32(*(f32 *) &data[1]);
        def->valueRange.z = Bpc_ReadF32(*(f32 *) &data[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &data[3]);
        def->velocityRange.x = Bpc_ReadF32(-*(f32 *) &data[4]);
        def->velocityRange.y = Bpc_ReadF32(*(f32 *) &data[5]);
        def->velocityRange.z = Bpc_ReadF32(*(f32 *) &data[6]);
        def->velocityRange.w = Bpc_ReadF32(*(f32 *) &data[7]);
        range = SKIP(data, 0x20);
        def->u.motion.accelerationRange.x = Bpc_ReadF32(-*(f32 *) &data[8]);
        def->u.motion.accelerationRange.y = Bpc_ReadF32(*(f32 *) &data[9]);
        def->u.motion.accelerationRange.z = Bpc_ReadF32(*(f32 *) &range[2]);
        def->u.motion.accelerationRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        break;
    case BPC_KIND_ROTATION:
        def->valueRange.x = Bpc_ReadF32(*(f32 *) &data[0]);
        def->valueRange.y = Bpc_ReadF32(-*(f32 *) &data[1]);
        def->valueRange.z = Bpc_ReadF32(-*(f32 *) &data[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &data[3]);
        def->velocityRange.x = Bpc_ReadF32(*(f32 *) &data[4]);
        def->velocityRange.y = Bpc_ReadF32(-*(f32 *) &data[5]);
        def->velocityRange.z = Bpc_ReadF32(-*(f32 *) &data[6]);
        def->velocityRange.w = Bpc_ReadF32(*(f32 *) &data[7]);
        range = SKIP(data, 0x20);
        def->u.motion.accelerationRange.x = Bpc_ReadF32(*(f32 *) &data[8]);
        def->u.motion.accelerationRange.y = Bpc_ReadF32(-*(f32 *) &data[9]);
        def->u.motion.accelerationRange.z = Bpc_ReadF32(-*(f32 *) &range[2]);
        def->u.motion.accelerationRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        break;
    }
    return SKIP(range, 0x10);
}
