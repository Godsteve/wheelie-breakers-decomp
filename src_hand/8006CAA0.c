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
