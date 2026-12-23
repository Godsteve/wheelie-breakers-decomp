#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 rand(void);

/* Prepares an emitter that creates in even cycles: nothing created yet, the number of cycles, and a start delay
 * with a random part if the definition has one. Always returns BPC_OK. */
s32 BpcEmitter_InitCycle(BpcGenerator *self, const BpcEmission *emission) {
    s32 cycles = emission->cycles;

    self->emitted = 0;
    self->cyclesLeft = cycles;
    self->delay = emission->hasDelay ? BPC_RANDOM_TICKS(emission->delay, emission->delayRange) : 0;
    return BPC_OK;
}
