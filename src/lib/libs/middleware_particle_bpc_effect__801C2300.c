/* lib/libs/middleware_particle_bpc_effect__801C2300.c: BpcEffect_Update. Belongs to lib/libs/middleware_particle_bpc_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 801C2300 size 0xB8 likely: restarts when flag 0x10000 set */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void BpcGroup_Update(BpcNode *effect, BpcNode *self, s32 ticks);
void BpcGroup_FreeEmitters(BpcNode *self);
void BpcGroup_DestroyChildren(BpcNode *self);
s32 BpcGroup_Init(BpcNode *self, BpcNode *parent, const BpcNodeDef *def);

/* Advances a whole effect by the given ticks and collects the particles to draw. When a looping effect has
 * finished and was not told to stop, it starts again. */
void BpcEffect_Update(BpcNode *self, s32 ticks) {
    u32 loop;

    /* the drawing list is filled again in each update */
    self->u.group.drawCount = 0;
    if (self->flags & BPC_FINISHED || ticks == 0) {
        return;
    }
    BpcGroup_Update(self, self, ticks);
    /* the effect has just ended: clean up */
    if (self->flags & BPC_FINISHED) {
        BpcGroup_FreeEmitters(self);
        BpcGroup_DestroyChildren(self);
        loop = self->flags & BPC_LOOP;
        /* start again from the definition and keep the loop flag */
        if (loop && !(self->flags & BPC_STOP_EMISSION)) {
            BpcGroup_FreeEmitters(self);
            BpcGroup_DestroyChildren(self);
            BpcGroup_Init(self, NULL, self->def);
            self->flags |= loop;
        }
    }
}
