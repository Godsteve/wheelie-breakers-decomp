/* lib/libs/middleware_particle_bpc_def__801C1DF8.c: BpcDef_DestroyGroup. Belongs to lib/libs/middleware_particle_bpc_def.c, kept apart because its declarations differ from its neighbours'. */
/* 801C1DF8 size 0xAC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern void (*const sBpcDefDestroyTable[2])(BpcNodeDef *def);
void BpcCurve_FreeKeys(BpcTrackDef *track);
void BpcDef_Free(BpcNodeDef *self);

/* Frees the definition of a group: all children, the keys of its transform tracks and then itself. */
void BpcDef_DestroyGroup(BpcNodeDef *self) {
    BpcNodeDef *child = self->child;
    BpcNodeDef *def;
    u32 type;

    /* each type of child has its own destroy function */
    while (child != NULL) {
        type = child->type;
        def = child;
        child = child->next;
        sBpcDefDestroyTable[type](def);
    }
    /* only tracks with key frames own memory */
    if (self->position.type == BPC_TRACK_KEYS) {
        BpcCurve_FreeKeys(&self->position);
    }
    if (self->rotation.type == BPC_TRACK_KEYS) {
        BpcCurve_FreeKeys(&self->rotation);
    }
    if (self->scale.type == BPC_TRACK_KEYS) {
        BpcCurve_FreeKeys(&self->scale);
    }
    BpcDef_Free(self);
}
