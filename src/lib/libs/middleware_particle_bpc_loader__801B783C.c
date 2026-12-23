/* lib/libs/middleware_particle_bpc_loader__801B783C.c: BpcRootGroup_InitDefault. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B783C size 0xE4 likely: position in the library object order, behaviour and call structure */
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

s32 BpcNode_InitDefault(BpcNodeDef *self);
s32 BpcCurve_InitByType(BpcTrackDef *self, u32 type);

/* Fills the definition of the outermost group with defaults: node defaults, emission without delay, and
 * constant position, rotation and scale. Returns 1 for success, 0 when a step fails. */
s32 BpcRootGroup_InitDefault(BpcNodeDef *self) {
    BpcEmission *emission;

    if (self == NULL) {
        return 0;
    }
    if (!BpcNode_InitDefault(self)) {
        return 0;
    }
    /* emission type 0 (cycles), without a delay */
    emission = &self->emission;
    if (!BpcHeader_Init((BpcHeader *) emission, 0)) {
        return 0;
    }
    emission->mode = 0;
    emission->hasDelay = 0;
    emission->delay = 0;
    emission->delayRange = 0;
    /* the three transform values do not change */
    if (!BpcCurve_InitByType(&self->position, BPC_TRACK_CONST)) {
        return 0;
    }
    if (!BpcCurve_InitByType(&self->rotation, BPC_TRACK_CONST)) {
        return 0;
    }
    if (!BpcCurve_InitByType(&self->scale, BPC_TRACK_CONST)) {
        return 0;
    }
    return 1;
}
