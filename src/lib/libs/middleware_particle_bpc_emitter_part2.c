/* lib/libs/middleware_particle_bpc_emitter_part2.c  0x801C28C4-0x801C2CEC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void BpcEmitter_Free(BpcEmitter *self);
extern BpcEmitter *sBpcEmitterFreeList;

/* 801C28C4 size 0x10 likely: position in the library object order, behaviour and call structure */
void BpcEmitter_Free(BpcEmitter *self) {
    self->next = sBpcEmitterFreeList;
    sBpcEmitterFreeList = self;
}

/* 801C28D4 size 0x120 likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop

/* 801C29F4 size 0x284 likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop

/* 801C2C78 size 0x18 likely: dispatch on type */
#pragma push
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
#pragma pop

/* 801C2C90 size 0x5C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* returns the new start of the list */
BpcGenerator *BpcEmitter_Unlink(BpcGenerator *list, BpcGenerator *self) {
    BpcGenerator *previous = list;
    BpcGenerator *generator;

    if (list != self) {
        generator = list->next;
        while (generator != NULL) {
            if (generator == self) {
                previous->next = generator->next;
                self->next = NULL;
                return list;
            }
            previous = generator;
            generator = generator->next;
        }
    } else {
        list = self->next;
        self->next = NULL;
        return list;
    }
    return NULL;
}
#pragma pop
