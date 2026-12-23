s32 NANDDeleteAsync(const char *path, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);

/* One frame of the delete job. When banner.bin is gone, SaveData.dat is deleted. Error -12 (file does not
 * exist) counts as success. */
void SaveDataManager_UpdateDelete(SaveDataManager *self) {
    s32 error;

    switch (self->step) {
    /* Step 10: wait for banner.bin, then delete SaveData.dat. */
    case 10:
        if (self->storageResult == 0 || self->storageResult == -12) {
            self->storageResult = 1;
            self->selfForCallback = self;
            error = NANDDeleteAsync("SaveData.dat", SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 12;
            } else {
                self->nandError = error;
                self->job = 8;
                self->status = 8;
            }
        } else if (self->storageResult < 0) {
            self->nandError = self->storageResult;
            self->job = 8;
            self->status = 8;
        }
        break;
    case 11:
        break;
    /* Step 12: wait for SaveData.dat. */
    case 12:
        if (self->storageResult == 0 || self->storageResult == -12) {
            self->job = 7;
            self->status = 2;
        } else if (self->storageResult < 0) {
            self->nandError = self->storageResult;
            self->job = 8;
            self->status = 8;
        }
        break;
    }
}
