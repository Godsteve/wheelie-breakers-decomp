#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 rand(void);

/* the part of BpcEmission from 0x10 on, as an emission in cycles uses it */
typedef struct BpcCycleEmission {
    /* 0x00 */ s32 mode; /* 0 no pause between the cycles, 1 pause of delay + delayRange */
    /* 0x04 */ s32 hasDelay;
    /* 0x08 */ s32 delay;
    /* 0x0C */ s32 delayRange;
} BpcCycleEmission;

static inline const BpcCycleEmission *BpcEmission_GetCycle(const BpcEmission *emission) {
    return (const BpcCycleEmission *) &emission->mode;
}

/* returns how many children to create in this step */
s32 BpcEmitter_CountCycle(BpcGenerator *self, s32 ticks) {
    const BpcEmission *emission = &self->def->emission;
    s32 cycles = emission->cycles;
    s32 count = emission->count;
    s32 period = emission->period;
    s32 mode = BpcEmission_GetCycle(emission)->mode;
    s32 delay = BpcEmission_GetCycle(emission)->delay;
    s32 delayRange = BpcEmission_GetCycle(emission)->delayRange;
    s32 elapsed;
    s32 done;
    s32 total;
    s32 created;
    s32 finished;
    s32 last;

    if (self->cyclesLeft == 0 || count == 0 || period == 0) {
        self->flags |= BPC_FINISHED;
        return 0;
    }
    if (self->delay >= 0) {
        self->delay -= ticks;
        if (self->delay < 0) {
            self->delay = -1;
        } else {
            return 0;
        }
    }
    elapsed = self->timer + ticks;
    if (mode == 0 || (mode == 1 && 0.0f == (f32) delay && 0.0f == (f32) delayRange)) {
        /* one step can be longer than a cycle */
        done = elapsed / period;
        if (cycles != -1) {
            total = (period + elapsed * count - BPC_FRAME) / period;
            created = total - self->emitted;
            last = self->cyclesLeft - 1;
            finished = done > last ? last : done;
            self->cyclesLeft -= done;
            self->emitted = total - count * finished;
            self->timer = elapsed - period * done;
            if (self->cyclesLeft < 0) {
                self->cyclesLeft = 0;
            }
        } else {
            total = (period + elapsed * count - BPC_FRAME) / period;
            created = total - self->emitted;
            self->emitted = total - count * done;
            self->timer = elapsed - period * done;
        }
        return created;
    }
    if (elapsed >= period) {
        if (BpcEmission_GetCycle(emission)->delayRange != 0) {
            self->delay = BPC_RANDOM_TICKS(BpcEmission_GetCycle(emission)->delay,
                                           BpcEmission_GetCycle(emission)->delayRange);
        }
        self->timer = 0;
        elapsed = period;
        if (cycles != -1) {
            self->cyclesLeft--;
            if (self->cyclesLeft < 0) {
                self->cyclesLeft = 0;
            }
        }
    } else {
        self->timer = elapsed;
    }
    total = (period + elapsed * count - BPC_FRAME) / period;
    created = total - self->emitted;
    self->emitted = self->timer == 0 ? 0 : total;
    return created;
}
