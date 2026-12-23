/* lib/libs/middleware_particle_bpc_loader__801BA7C4.c: Bpc_LoadCurve. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BA7C4 size 0x910 likely: switch on curve type */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

static inline s32 BpcTrackDef_Init(BpcTrackDef *self, s32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    *(u32 *) self->unk8 = 0;
    return 1;
}

u32 *Bpc_LoadKeys(BpcTrackDef *uv, BpcNodeDef *node, BpcLoadState *state, u32 *data);
u32 *Bpc_LoadPatternCurves(BpcTrackDef *first, BpcNodeDef *node, BpcLoadState *state, u32 *data);
u32 *Bpc_LoadScalarRandomKeyCurve(BpcTrackDef *def, u32 *data);

#define BPC_PATTERN_KEY_MAX 64

static inline u32 *Bpc_LoadMotion(BpcTrackDef *def, u32 *data) {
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
    BPC_READ_F32(def->valueRange.x, data[16])
    BPC_READ_F32(def->valueRange.y, data[17])
    BPC_READ_F32(def->valueRange.z, data[18])
    BPC_READ_F32(def->valueRange.w, data[19])
    BPC_READ_F32(def->velocityRange.x, data[20])
    BPC_READ_F32(def->velocityRange.y, data[21])
    BPC_READ_F32(def->velocityRange.z, data[22])
    BPC_READ_F32(def->velocityRange.w, data[23])
    BPC_READ_F32(def->u.motion.accelerationRange.x, data[24])
    BPC_READ_F32(def->u.motion.accelerationRange.y, data[25])
    BPC_READ_F32(def->u.motion.accelerationRange.z, data[26])
    BPC_READ_F32(def->u.motion.accelerationRange.w, data[27])
    return SKIP(data, 0x70);
}

static inline u32 *Bpc_LoadConst(BpcTrackDef *def, u32 *data) {
    def->type = BPC_TRACK_CONST;
    def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
    def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
    def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
    def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
    BPC_READ_F32(def->valueRange.x, data[4])
    BPC_READ_F32(def->valueRange.y, data[5])
    BPC_READ_F32(def->valueRange.z, data[6])
    BPC_READ_F32(def->valueRange.w, data[7])
    return SKIP(data, 0x20);
}

/* one more level than the motion curve; the stack layout needs it */
static inline u32 *Bpc_LoadConstCurve(BpcTrackDef *def, u32 *data) {
    return Bpc_LoadConst(def, data);
}

/* this kind of texture animation is skipped */
static inline u32 *Bpc_SkipKeys(BpcTrackDef *uv, u32 *data) {
    BpcTrackDef *corner[2] = {NULL, NULL};
    s32 count = Bpc_ReadS32(&data[1]);

    data = SKIP(data, 0x2C);
    if (count >= BPC_PATTERN_KEY_MAX) {
        return NULL;
    }
    return data;
}

/* reads one animated value with its random ranges; the texture coordinates are two values */
u32 *Bpc_LoadCurve(BpcTrackDef *def, BpcNodeDef *node, BpcLoadState *state, u32 *data) {
    s32 type = Bpc_ReadS32(data);

    data = SKIP(data, 4);
    switch (type) {
    case 0:
        data = NULL;
        break;
    case 1:
        data = Bpc_LoadMotion(def, data);
        break;
    case 2:
        data = Bpc_LoadConstCurve(def, data);
        break;
    case 3:
        data = Bpc_LoadKeys(def, node, state, data);
        break;
    case 4:
        data = Bpc_SkipKeys(def, data);
        break;
    case 5:
        data = NULL;
        break;
    case 6:
        data = Bpc_LoadPatternCurves(def, node, state, data);
        break;
    case 7:
        data = NULL;
        break;
    case 8:
        def->type = BPC_TRACK_CONST;
        BPC_VEC4_SET(def->value, 0.0f, 0.0f, 0.0f, 1.0f);
        BPC_VEC4_SET(def->valueRange, 0.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 9:
        data = Bpc_LoadScalarRandomKeyCurve(def, data);
        break;
    default:
        data = NULL;
        break;
    }
    return data;
}
