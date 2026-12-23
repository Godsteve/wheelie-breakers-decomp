#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern s32 (*const sBpcEmitterCountTable[2])(BpcGenerator *self, s32 ticks);

/* Returns how many nodes the emitter has to create in this step. The function is chosen by the kind of
 * emission. */
s32 BpcEmitter_Count(BpcGenerator *self, s32 ticks) {
    return sBpcEmitterCountTable[self->type](self, ticks);
}
