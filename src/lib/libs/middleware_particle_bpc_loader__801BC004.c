/* lib/libs/middleware_particle_bpc_loader__801BC004.c: Bpc_LoadParticle. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BC004 size 0xA80 likely: position in the library object order, behaviour and call structure */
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

static inline u32 *Bpc_LoadGravity(BpcNodeDef *def, BpcLoadState *state, u32 *data) {
    if (state->version >= 5) {
        def->gravity.y = -Bpc_ReadF32(*(f32 *) &data[0]);
        if (def->gravity.y) {
            def->flags |= BPC_DEF_GRAVITY;
        }
        data = SKIP(data, 4);
    }
    return data;
}

extern const u32 lbl_803B1D88[1][2]; /* flag in the file, flag of the definition */
extern const s32 lbl_8029DB50[8][2]; /* blend factor in the file, factor of the definition */
extern const s32 lbl_8029DB90[8][2];

/* Reads the body of a particle definition: gravity, flags, blending, transform, transparency, the four corners,
 * the four corner colours and the texture coordinates. Parts that were added in later file versions are read
 * only when the version is high enough. Returns 1 for success, 0 for an error. */
s32 Bpc_LoadParticle(BpcNodeDef **out, BpcLoadState *state, BphResource *resource, u32 *data) {
    BpcNodeDef *def = *out;
    s32 blendSource;
    s32 blendDest;
    s32 i;
    BpcTrackDef *track;

    data = Bpc_LoadGravity(def, state, SKIP(data, 4));
    /* version 4 added a second word of flags; only bit 0x10 (use the roll of the parent) is known */
    if (state->version >= 4) {
        u32 fileFlags = Bpc_ReadS32(data);
        u32 flags = 0;

        data = SKIP(data, 4);
        for (i = 0; i < 1; i++) {
            if (fileFlags & lbl_803B1D88[i][0]) {
                flags |= lbl_803B1D88[i][1];
            }
        }
        def->flags |= flags;
    }
    /* version 3 added a word that is not used */
    if (state->version >= 3) {
        data = SKIP(data, 4);
    }
    /* translate the blend factors of the file to those of the graphics chip */
    blendSource = Bpc_ReadS32(&data[0]);
    blendDest = Bpc_ReadS32(&data[1]);
    for (i = 0; i < 8; i++) {
        if (blendSource == lbl_8029DB50[i][0]) {
            def->blendSource = lbl_8029DB50[i][1];
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (blendDest == lbl_8029DB90[i][0]) {
            def->blendDest = lbl_8029DB90[i][1];
            break;
        }
    }
    /* position; format 1 uses the general reader, the others change signs for the handedness */
    data = SKIP(data, 0xC);
    if (resource->rootCurveFormat == 1) {
        data = Bpc_LoadCurve(&def->position, def, state, data);
        if (data == NULL) {
            return 0;
        }
    } else {
        data = Bpc_LoadVec3(&def->position, BPC_KIND_POSITION, data);
        if (data == NULL) {
            return 0;
        }
    }
    data = SKIP(data, 4);
    if (resource->rootCurveFormat == 1) {
        data = Bpc_LoadCurve(&def->rotation, def, state, data);
        if (data == NULL) {
            return 0;
        }
    } else {
        data = Bpc_LoadVec3(&def->rotation, BPC_KIND_ROTATION, data);
        if (data == NULL) {
            return 0;
        }
    }
    data = SKIP(data, 4);
    /* scale and transparency are the same in both formats */
    data = Bpc_LoadCurve(&def->scale, def, state, data);
    if (data == NULL) {
        return 0;
    }
    data = SKIP(data, 4);
    data = Bpc_LoadCurve(&def->alpha, def, state, data);
    if (data == NULL) {
        return 0;
    }
    /* the four corners; signs stay as they are for a picture that always faces the camera */
    if (resource->rootCurveFormat == 1 || (def->flags & BPC_DEF_BILLBOARD)) {
        for (i = 0; i < 4; i++) {
            data = SKIP(data, 4);
            data = Bpc_LoadCurve(&def->corners[i], def, state, data);
            if (data == NULL) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            BpcTrackDef *item = &def->corners[i];

            data = SKIP(data, 4);
            data = Bpc_LoadVec3(item, BPC_KIND_POSITION, data);
        }
    }
    for (i = 0; i < 4; i++) {
        /* the four corner colours */
        BpcTrackDef *item = &def->colours[i];

        data = SKIP(data, 4);
        data = Bpc_LoadCurve(item, def, state, data);
        if (data == NULL) {
            return 0;
        }
        switch (item->type) {
        case BPC_TRACK_CONST:
            /* a constant alpha is changed from 0..1 to 0..255 */
            item->value.w *= 255.0f;
            item->valueRange.w *= 255.0f;
            break;
        }
    }
    data = SKIP(data, 4);
    /* at last the texture coordinates */
    return Bpc_LoadCurve(def->uv, def, state, data) != NULL;
}
