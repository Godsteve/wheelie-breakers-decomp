f64 ceil(f64 x);
s32 NANDCheck(u32 blocks, u32 files, u32 *answer);

/* asks whether a save file of dataSize bytes and the banner fit on the console */
s32 SaveDataManager_CheckFreeSpace(SaveDataManager *self, s32 dataSize) {
    u32 answer;
    u32 blocks;
    s32 retry;
    f32 blockSize = 16384.0f;

    blocks = (u32) (f32) ceil(dataSize / blockSize);

    blocks += (u32) (f32) ceil(61600.0f / blockSize);
    for (retry = 0; retry < 3; retry++) {
        if (NANDCheck(blocks, 2, &answer) == 0) {
            if (answer == 0) {
                return 1;
            }
            if ((answer & 1) || (answer & 4)) {
                self->nandError = -18;
                self->job = 8;
            } else if ((answer & 2) || (answer & 8)) {
                self->nandError = -19;
                self->job = 8;
            } else {
                self->nandError = -18;
                self->job = 8;
            }
            return 0;
        }
    }
    return 1;
}
