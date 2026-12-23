s32 NANDClose(void *fileInfo);
s32 NANDCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDWriteAsync(void *fileInfo, void *data, u32 size, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);
void SaveDataManager_StartSave(SaveDataManager *self, void *data, s32 size);

/* One frame of the save job: wait for the open, write the data, close the file. storageResult is filled in by
 * the callback; 1 means still waiting. */
void SaveDataManager_UpdateSave(SaveDataManager *self) {
    switch (self->step) {
    /* Step 0: file open? Then write the data. */
    case 0:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            if (NANDWriteAsync(self->fileInfo, self->data, self->dataSize, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 1;
            } else {
                self->job = 8;
                self->status = 3;
                self->nandError = self->storageResult;
            }
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 3;
            self->nandError = self->storageResult;
        }
        break;
    /* Step 1: the result of a write is the number of bytes written. */
    case 1:
        if (self->storageResult == self->dataSize) {
            self->storageResult = 1;
            if (NANDCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 4;
            } else {
                NANDClose(self->fileInfo);
                self->job = 8;
                self->status = 5;
                self->nandError = self->storageResult;
            }
        /* Writing failed. */
        } else if (self->storageResult != 1) {
            NANDClose(self->fileInfo);
            /* Start the whole save again. For error -15 this happens only once; -5 is retried every time. */
            if (self->storageResult == -5 || (self->storageResult == -15 && !self->retried)) {
                SaveDataManager_StartSave(self, self->data, self->dataSize);
                self->retried = 1;
            } else {
                self->job = 8;
                self->status = 5;
                self->nandError = self->storageResult;
            }
        }
        break;
    /* Step 4: file closed. Job 7 and status 2 = done. */
    case 4:
        if (self->storageResult == 0) {
            self->job = 7;
            self->status = 2;
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 6;
            self->nandError = self->storageResult;
        }
        break;
    }
}
