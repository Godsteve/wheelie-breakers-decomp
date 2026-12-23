/* lib/libs/middleware_particle_bpc_loader__801B76E8.c: BpcCurve_InitByType. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B76E8 size 0xB0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* start of every definition block */
typedef struct BpcHeader {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 unk8;
} BpcHeader;

static inline s32 BpcHeader_Init(BpcHeader *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    self->unk8 = 0;
    return 1;
}

/* Sets an animated value to its defaults. Only the constant type is supported here: value (0, 0, 0, 1) and no
 * random range. Returns 1 for success, 0 for no pointer or another type. */
s32 BpcCurve_InitByType(BpcTrackDef *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    switch (type) {
    case BPC_TRACK_CONST:
        self->value.x = 0.0f;
        self->value.y = 0.0f;
        self->value.z = 0.0f;
        self->value.w = 1.0f;
        self->valueRange.x = 0.0f;
        self->valueRange.y = 0.0f;
        self->valueRange.z = 0.0f;
        self->valueRange.w = 0.0f;
        break;
    case BPC_TRACK_MOTION:
        return 0;
    case BPC_TRACK_KEYS:
        return 0;
    default:
        return 0;
    }
    /* the header (type and flags) is set last */
    if (!BpcHeader_Init((BpcHeader *) self, type)) {
        return 0;
    }
    return 1;
}
