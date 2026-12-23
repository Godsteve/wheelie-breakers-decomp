/* lib/libs/middleware_particle_bpc_loader__801B93F0.c: Bpc_LoadVec3KeyCurveByType. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B93F0 size 0x400 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

u32 *Bpc_LoadVec3KeyCurve(BpcTrackDef *def, s32 kind, u32 *data);

/* kind: BPC_KIND_POSITION or BPC_KIND_ROTATION, which have other axes in the file */
enum { BPC_KIND_POSITION, BPC_KIND_ROTATION };

/* Reads a key-frame track and the random ranges that follow it. As in Bpc_LoadVec3KeyCurve some signs are
 * changed: x for positions, y and z for rotations. A constant track has no use for the ranges, so they are
 * skipped. Returns the position behind the data. */
u32 *Bpc_LoadVec3KeyCurveByType(BpcTrackDef *def, s32 kind, u32 *data) {
    u32 *range;

    data = Bpc_LoadVec3KeyCurve(def, kind, data);
    /* constant: step over the two ranges */
    if ((u32) def->u.keyed.count < 2) {
        return SKIP(data, 0x20);
    }
    /* range of the start value, then range of the direction */
    range = data;
    switch (kind) {
    case BPC_KIND_POSITION:
        def->valueRange.x = Bpc_ReadF32(-*(f32 *) &range[0]);
        def->valueRange.y = Bpc_ReadF32(*(f32 *) &range[1]);
        def->valueRange.z = Bpc_ReadF32(*(f32 *) &range[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        range = SKIP(range, 0x10);
        def->velocityRange.x = Bpc_ReadF32(-*(f32 *) &data[4]);
        def->velocityRange.y = Bpc_ReadF32(*(f32 *) &range[1]);
        def->velocityRange.z = Bpc_ReadF32(*(f32 *) &range[2]);
        def->velocityRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        break;
    case BPC_KIND_ROTATION:
        def->valueRange.x = Bpc_ReadF32(*(f32 *) &range[0]);
        def->valueRange.y = Bpc_ReadF32(-*(f32 *) &range[1]);
        def->valueRange.z = Bpc_ReadF32(-*(f32 *) &range[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        range = SKIP(range, 0x10);
        def->velocityRange.x = Bpc_ReadF32(*(f32 *) &data[4]);
        def->velocityRange.y = Bpc_ReadF32(-*(f32 *) &range[1]);
        def->velocityRange.z = Bpc_ReadF32(-*(f32 *) &range[2]);
        def->velocityRange.w = Bpc_ReadF32(*(f32 *) &range[3]);
        break;
    }
    return SKIP(range, 0x10);
}
