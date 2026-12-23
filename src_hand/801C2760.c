#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* Prepares an emitter that creates in bursts. emitted is the number of the next key; -1 means not started.
 * Always returns BPC_OK. */
s32 BpcEmitter_InitBurst(BpcGenerator *self, const BpcEmission *emission) {
    s32 cycles = emission->cycles;

    self->emitted = -1;
    self->cyclesLeft = cycles;
    return BPC_OK;
}
