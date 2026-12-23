s32 NANDClose(void *fileInfo);
s32 NANDCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDReadAsync(void *fileInfo, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);

/* reads the save file: 0 opened, 2 read, 4 closed, 13 closed after a read of the wrong size */
void SaveDataManager_UpdateLoad(SaveDataManager *self) {
    s32 error;

    switch (self->step) {
    case 0:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            error = NANDReadAsync(self->fileInfo, self->data, self->dataSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 2;
            } else {
                self->job = 8;
                self->status = 3;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 3;
            self->nandError = self->storageResult;
        }
        break;
    case 2:
        if (self->storageResult == 1) {
            break;
        }
        if (self->storageResult != self->dataSize) {
            self->storageResult = 1;
            error = NANDCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 13;
                self->statusAfterClose = 4;
                self->nandError = -15;
            } else {
                NANDClose(self->fileInfo);
                self->job = 8;
                self->status = 4;
                self->nandError = error;
            }
        } else {
            self->storageResult = 1;
            error = NANDCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 4;
            } else {
                self->job = 8;
                self->status = 4;
                self->nandError = error;
            }
        }
        break;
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
    case 13:
        if (self->storageResult == 0) {
            self->job = 7;
            self->status = self->statusAfterClose;
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 6;
            self->nandError = self->storageResult;
        }
        break;
    }
}
