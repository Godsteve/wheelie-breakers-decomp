/* lib/libs/middleware_particle_bpc_loader__801B7798.c: BpcNode_InitDefault. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B7798 size 0xA4 likely: position in the library object order, behaviour and call structure */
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

/* Fills a node definition with defaults: no links to other nodes, no emission, no gravity and no random part of
 * the life time. Returns 1 for success, 0 for no pointer or a failed header. */
s32 BpcNode_InitDefault(BpcNodeDef *self) {
    BpcVec3 gravity;

    if (self == NULL) {
        return 0;
    }
    if (!BpcHeader_Init((BpcHeader *) self, self->type)) {
        return 0;
    }
    /* not linked to any other node */
    self->parent = NULL;
    self->next = NULL;
    self->child = NULL;
    self->emission.cycles = 0;
    self->emission.count = 0;
    self->emission.period = 0;
    /* gravity is off; it is written through a temporary vector */
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = 0.0f;
    self->gravity.x = gravity.x;
    self->gravity.y = gravity.y;
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = 0.0f;
    self->gravity.z = gravity.z;
    self->gravity.w = 1.0f;
    self->lifeRange = 0;
    return 1;
}
