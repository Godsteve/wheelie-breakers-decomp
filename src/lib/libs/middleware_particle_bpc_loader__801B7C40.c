/* lib/libs/middleware_particle_bpc_loader__801B7C40.c: Bpc_LoadScalarKeyCurve. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B7C40 size 0x550 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

s32 BpcCurve_AllocKeys(BpcTrackDef *def, u32 count);

static inline s32 BpcTrackDef_Init(BpcTrackDef *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    *(u32 *) self->unk8 = 0;
    return 1;
}

/* keys are values with a time in percent of the life time; fewer than two keys make a constant */
u32 *Bpc_LoadScalarKeyCurve(BpcTrackDef *def, u32 *data) {
    s32 count;
    u32 *keys;
    s32 i;

    if (Bpc_ReadS32(&data[10]) < 2) {
        def->type = BPC_TRACK_CONST;
        def->value.x = Bpc_ReadF32(*(f32 *) &data[13]);
        def->value.y = Bpc_ReadF32(*(f32 *) &data[14]);
        def->value.z = Bpc_ReadF32(*(f32 *) &data[15]);
        def->value.w = Bpc_ReadF32(*(f32 *) &data[16]);
        return SKIP(data, 0x44);
    }
    BpcTrackDef_Init(def, BPC_TRACK_KEYS);
    def->value.x = Bpc_ReadF32(*(f32 *) &data[0]);
    def->value.y = Bpc_ReadF32(*(f32 *) &data[1]);
    def->value.z = Bpc_ReadF32(*(f32 *) &data[2]);
    def->value.w = Bpc_ReadF32(*(f32 *) &data[3]);
    def->velocity.x = Bpc_ReadF32(*(f32 *) &data[4]);
    def->velocity.y = Bpc_ReadF32(*(f32 *) &data[5]);
    def->velocity.z = Bpc_ReadF32(*(f32 *) &data[6]);
    def->velocity.w = Bpc_ReadF32(*(f32 *) &data[7]);
    switch (Bpc_ReadS32(&data[8])) {
    case 0:
    case 1:
        def->u.keyed.mode = (def->u.keyed.mode & ~BPC_MODE_INTERPOLATION) | 0x10000;
        break;
    default:
        return NULL;
    }
    count = Bpc_ReadS32(&data[10]);
    if (BpcCurve_AllocKeys(def, count) != BPC_OK) {
        return NULL;
    }
    if (Bpc_ReadS32(&data[11]) == 0) {
        def->u.keyed.absolute = 0;
    } else {
        def->u.keyed.absolute = 0xFF;
    }
    def->u.keyed.mode = (def->u.keyed.mode & ~BPC_MODE_RATIO) | 1;
    keys = SKIP(data, 0x34);
    for (i = 0; i < count; i++) {
        BpcVec4 *value;

        def->u.keyed.keys[i].time.ratio = 0.01f * Bpc_ReadF32(*(f32 *) &keys[3]);
        value = &def->u.keyed.keys[i].value.vec;
        value->x = Bpc_ReadF32(*(f32 *) &keys[0]);
        value->y = Bpc_ReadF32(*(f32 *) &keys[1]);
        value->z = Bpc_ReadF32(*(f32 *) &keys[2]);
        value->w = Bpc_ReadF32(*(f32 *) &keys[3]);
        keys = SKIP(keys, 0x10);
    }
    return keys;
}
