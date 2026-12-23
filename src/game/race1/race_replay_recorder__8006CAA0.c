/* game/race1/race_replay_recorder__8006CAA0.c: ReplayRecorder_Init. Belongs to game/race1/race_replay_recorder.c, kept apart because its declarations differ from its neighbours'. */
/* 8006CAA0 size 0x80 likely: four buffers of 0x23280 bytes = 36000 records, random seed | live: ran only where expected */
#include "wb/race1.h"

s32 Random_Get(void);
s32 operator_new_array(s32 arg0, s32 arg1);
/* Makes empty input records for 4 pads, 36000 frames each (10 minutes at 60 frames per second), and stores a
 * random seed so a replay can repeat the race. */
void ReplayRecorder_Init(ReplayRecorder *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->records[i] = operator_new_array(36000 * sizeof(InputRecord), 1);
        memset(self->records[i], 0, 36000 * sizeof(InputRecord));
    }
    self->randomSeed = Random_Get();
}
