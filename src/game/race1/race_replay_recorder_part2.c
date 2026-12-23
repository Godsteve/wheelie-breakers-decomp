/* game/race1/race_replay_recorder_part2.c  0x8006CB20-0x8006CC08. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Random_Get(void);
void Random_Seed(u32 arg0);
s32 ReplayRecorder_Advance(ReplayRecorder *self);
s32 ReplayRecorder_GetInput(ReplayRecorder *self, s32 arg1);
s32 ReplayRecorder_IsAtEnd(ReplayRecorder *self);
void ReplayRecorder_MarkEnd(ReplayRecorder *self);
void ReplayRecorder_NewSeed(s32 *arg0);
void ReplayRecorder_RecordInput(ReplayRecorder *self, s32 padNo, InputRecord *input);
void ReplayRecorder_Reset(ReplayRecorder *self);

/* 8006CB20 size 0x30 tested: stores a new random seed | live: restart: seed 7380F554 to 15665490; off: seed stays 15665490; on: 6BB458D4 */
void ReplayRecorder_NewSeed(s32 *arg0) {
    *arg0 = Random_Get();
}

/* 8006CB50 size 0x10 tested: frame 0, sets the random seed again | live: restart, off: frame counter runs on (1434, 1441, 1487); on: starts at 0 */
void ReplayRecorder_Reset(ReplayRecorder *self) {
    self->frame = 0;
    Random_Seed(self->randomSeed);
}

/* 8006CB60 size 0x34 tested: next frame, stops at 0x8C9F | live: off: the replay stands still */
s32 ReplayRecorder_Advance(ReplayRecorder *self) {
    s32 temp_r5;
    s32 var_r6;

    var_r6 = 1;
    temp_r5 = self->frame + 1;
    self->frame = temp_r5;
    if (temp_r5 >= 0x8CA0) {
        var_r6 = 0;
        self->frame = 0x8C9F;
    }
    return var_r6;
}

/* 8006CB94 size 0x1C tested: address of the record of a pad in this frame | live: called by the pad reader only in a replay and drives the bikes */
s32 ReplayRecorder_GetInput(ReplayRecorder *self, s32 arg1) {
    return (s32) &self->records[arg1][self->frame];
}

/* 8006CBB0 size 0x30 likely: writes the 4 byte record | live: ran only where expected */
/* Stores the input of one pad for the current frame. */
void ReplayRecorder_RecordInput(ReplayRecorder *self, s32 padNo, InputRecord *input) {
    InputRecord *record = &self->records[padNo][self->frame];

    record->steer = input->steer;
    record->unk1[0] = input->unk1[0];
    record->buttons = input->buttons;
}

/* 8006CBE0 size 0xC likely: stores the current frame as end | live: ran only where expected */
void ReplayRecorder_MarkEnd(ReplayRecorder *self) {
    self->endFrame = self->frame;
}

/* 8006CBEC size 0x1C tested: end <= frame | live: written endFrame ends and restarts the replay at that frame */
/* Returns 1 when the replay has reached its last frame. */
s32 ReplayRecorder_IsAtEnd(ReplayRecorder *self) {
    return self->frame >= self->endFrame;
}
