/* lib/libs/middleware_particle_bpc_loader__801BB0D4.c: Bpc_LoadGroupBody. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BB0D4 size 0x5B4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

#define BPC_READ_NEGATED(out, in)                   \
    {                                               \
        f32 raw = -*(f32 *) &(in);                  \
        u32 word = Bpc_SwapSigned(*(s32 *) &raw);   \
                                                    \
        (out) = *(f32 *) &word;                     \
    }

s32 BpcNode_InitDefault(BpcNodeDef *self);
u32 *Bpc_LoadCurve(BpcTrackDef *def, BpcNodeDef *node, BpcLoadState *state, u32 *data);
u32 *Bpc_LoadVec3Curve(BpcTrackDef *def, s32 kind, u32 *data);
u32 *Bpc_LoadVec3KeyCurveByType(BpcTrackDef *def, s32 kind, u32 *data);

/* kind: BPC_KIND_POSITION or BPC_KIND_ROTATION, which have other axes in the file */
enum { BPC_KIND_POSITION, BPC_KIND_ROTATION };

typedef struct BphResource {
    /* 0x0000 */ u8 unk0[0x8208];
    /* 0x8208 */ s32 rootCurveFormat;
} BphResource;

static inline u32 *Bpc_LoadVec3ConstValue(BpcTrackDef *def, s32 kind, u32 *data) {
    def->type = BPC_TRACK_CONST;
    switch (kind) {
    case BPC_KIND_POSITION:
        BPC_READ_NEGATED(def->value.x, data[0])
        BPC_READ_F32(def->value.y, data[1])
        BPC_READ_F32(def->value.z, data[2])
        BPC_READ_F32(def->value.w, data[3])
        break;
    case BPC_KIND_ROTATION:
        BPC_READ_F32(def->value.x, data[0])
        BPC_READ_NEGATED(def->value.y, data[1])
        BPC_READ_NEGATED(def->value.z, data[2])
        BPC_READ_F32(def->value.w, data[3])
        break;
    }
    return SKIP(data, 0x10);
}

static inline u32 *Bpc_LoadVec3Const(BpcTrackDef *def, s32 kind, u32 *data) {
    data = Bpc_LoadVec3ConstValue(def, kind, data);
    switch (kind) {
    case BPC_KIND_POSITION:
        def->valueRange.x = Bpc_ReadF32(-*(f32 *) &data[0]);
        def->valueRange.y = Bpc_ReadF32(*(f32 *) &data[1]);
        def->valueRange.z = Bpc_ReadF32(*(f32 *) &data[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &data[3]);
        break;
    case BPC_KIND_ROTATION:
        def->valueRange.x = Bpc_ReadF32(*(f32 *) &data[0]);
        def->valueRange.y = Bpc_ReadF32(-*(f32 *) &data[1]);
        def->valueRange.z = Bpc_ReadF32(-*(f32 *) &data[2]);
        def->valueRange.w = Bpc_ReadF32(*(f32 *) &data[3]);
        break;
    }
    return SKIP(data, 0x10);
}

static inline u32 *Bpc_LoadVec3(BpcTrackDef *def, s32 kind, u32 *data) {
    s32 type = Bpc_ReadS32(data);

    data = SKIP(data, 4);
    switch (type) {
    case 1:
        return Bpc_LoadVec3Curve(def, kind, data);
    case 2:
        return Bpc_LoadVec3Const(def, kind, data);
    case 9:
        return Bpc_LoadVec3KeyCurveByType(def, kind, data);
    default:
        return NULL;
    }
}

/* Reads the common part of a group: gravity, position, rotation and scale. Older file versions have no gravity.
 * Returns the position behind the data, or NULL when something fails. */
u32 *Bpc_LoadGroupBody(BpcNodeDef *def, BpcLoadState *state, BphResource *resource, u32 *data) {
    data = SKIP(data, 4);
    if (!BpcNode_InitDefault(def)) {
        return NULL;
    }
    /* version 5 added gravity; it is stored as a downward value */
    if (state->version >= 5) {
        def->gravity.y = -Bpc_ReadF32(*(f32 *) &data[0]);
        if (def->gravity.y) {
            def->flags |= BPC_DEF_GRAVITY;
        }
        data = SKIP(data, 4);
    }
    data = SKIP(data, 4);
    /* format 1 uses the general reader, the other formats change signs for the handedness */
    if (resource->rootCurveFormat == 1) {
        data = Bpc_LoadCurve(&def->position, def, state, data);
        if (data == NULL) {
            return data;
        }
        data = SKIP(data, 4);
        data = Bpc_LoadCurve(&def->rotation, def, state, data);
        if (data == NULL) {
            return data;
        }
    } else {
        data = Bpc_LoadVec3(&def->position, BPC_KIND_POSITION, data);
        data = SKIP(data, 4);
        data = Bpc_LoadVec3(&def->rotation, BPC_KIND_ROTATION, data);
        if (data == NULL) {
            return data;
        }
    }
    data = SKIP(data, 4);
    /* the scale needs no change of signs */
    return Bpc_LoadCurve(&def->scale, def, state, data);
}
