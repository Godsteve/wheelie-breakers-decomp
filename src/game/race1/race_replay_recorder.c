/* game/race1/race_replay_recorder.c  0x8006CA10-0x8006CAA0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

ReplayRecorder *ReplayRecorder_ctor(ReplayRecorder *self);
void *ReplayRecorder_dtor(ReplayRecorder *self, s32 freeMemory);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);

/* 8006CA10 size 0x18 likely: clears the four buffer pointers | live: ran only where expected */
ReplayRecorder *ReplayRecorder_ctor(ReplayRecorder *self) {
    self->records[0] = NULL;
    self->records[1] = NULL;
    self->records[2] = NULL;
    self->records[3] = NULL;
    return self;
}

/* 8006CA28 size 0x78 likely: deletes the buffers | live: ran only where expected */
/* Destructor of the replay recorder. Frees the input records of the 4 pads, and the object itself when
 * freeMemory is above 0. */
void *ReplayRecorder_dtor(ReplayRecorder *self, s32 freeMemory) {
    InputRecord *record;
    ReplayRecorder *padSlot;
    s32 padNo;

    if (self != NULL) {
        padSlot = self;
        padNo = 0;
        do {
            record = padSlot->records[0];
            if (record != NULL) {
                operator_delete_array((s32) record);
                padSlot->records[0] = NULL;
            }
            padNo += 1;
            padSlot = (ReplayRecorder *)((s8 *)padSlot + 4);
        } while (padNo < 4);
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
