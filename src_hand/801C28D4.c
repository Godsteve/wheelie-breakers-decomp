#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* the part of BpcEmission from 0x10 on, as a burst emission uses it */
typedef struct BpcBurstEmission {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s32 keyCount;
    /* 0x10 */ BpcKey *keys; /* when and how many */
} BpcBurstEmission;

static inline BpcBurstEmission *BpcEmission_GetBurst(BpcEmission *emission) {
    return (BpcBurstEmission *) &emission->mode;
}

/* returns how many children to create in this step */
s32 BpcEmitter_CountBurst(BpcGenerator *self, s32 ticks) {
    BpcEmission *emission = &self->def->emission;
    s32 cycles = emission->cycles;
    s32 created = 0;

    if (self->cyclesLeft == 0 || BpcEmission_GetBurst(emission)->keyCount == 0) {
        self->flags |= BPC_FINISHED;
        return 0;
    }
    if (self->emitted == -1) {
        self->timer = BpcEmission_GetBurst(emission)->keys[0].time.tick;
        self->emitted = 0;
    }
    self->timer -= ticks;
    while ((f32) self->timer <= 0.0f) {
        created += BpcEmission_GetBurst(emission)->keys[self->emitted].value.count;
        self->emitted++;
        if (self->emitted >= BpcEmission_GetBurst(emission)->keyCount) {
            self->emitted = 0;
            if (cycles != -1) {
                self->cyclesLeft--;
                if (self->cyclesLeft == 0) {
                    return created;
                }
            }
        }
        self->timer += BpcEmission_GetBurst(emission)->keys[self->emitted].time.tick;
    }
    return created;
}
