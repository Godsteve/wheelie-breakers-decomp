/* lib/libs/middleware_particle_bpc_emitter.c  0x801C2760-0x801C2844. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801C2760 size 0x18 likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop

/* 801C2778 size 0xCC likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop
