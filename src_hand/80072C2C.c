extern const char sSaveDataFileName[];
extern const char sBannerFileName[];
s32 NANDCreateAsync(const char *path, u8 perm, u8 attr, void (*callback)(s32, void *), void *block);
s32 NANDWriteAsync(void *fileInfo, void *data, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeOpenAsync(const char *path, void *fileInfo, u8 access, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDSafeCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeCancel(void *fileInfo);
void SaveDataManager_NandCallback(s32 result, void *block);

/*
 * writes a new save file, then the banner: 3 save file created, 0 opened, 1 written, 4 closed,
 * 6 banner created, 7 opened, 8 written, 9 closed. Result -6 is NAND_RESULT_EXISTS.
 */
void SaveDataManager_UpdateCreate(SaveDataManager *self) {
    s32 error;

    switch (self->step) {
    case 3:
        if (self->storageResult == 0 || self->storageResult == -6) {
            self->storageResult = 1;
            error = NANDSimpleSafeOpenAsync(sSaveDataFileName, self->fileInfo, 2, self->copyBuffer, self->copyBufferSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 0;
            } else {
                self->job = 8;
                self->status = 7;
                self->nandError = self->storageResult;
            }
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 7;
            self->nandError = self->storageResult;
        }
        break;
    case 0:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            error = NANDWriteAsync(self->fileInfo, self->data, self->dataSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 1;
            } else {
                self->job = 8;
                self->status = 3;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            NANDSimpleSafeCancel(self->fileInfo);
            self->job = 8;
            self->status = 3;
            self->nandError = self->storageResult;
        }
        break;
    case 1:
        if (self->storageResult == self->dataSize) {
            self->storageResult = 1;
            error = NANDSafeCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 4;
            } else {
                self->job = 8;
                self->status = 5;
                self->nandError = error;
            }
        } else if (self->storageResult != 1) {
            self->job = 8;
            self->status = 5;
            self->nandError = self->storageResult;
        }
        break;
    case 4:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            error = NANDCreateAsync(sBannerFileName, 0x35, 0, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 6;
            } else {
                self->job = 8;
                self->status = 6;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            NANDSimpleSafeCancel(self->fileInfo);
            self->job = 8;
            self->status = 6;
            self->nandError = self->storageResult;
        }
        break;
    case 6:
        if (self->storageResult == 0 || self->storageResult == -6) {
            self->storageResult = 1;
            error = NANDSimpleSafeOpenAsync(sBannerFileName, self->fileInfo, 2, self->copyBuffer, self->copyBufferSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 7;
            } else {
                self->job = 8;
                self->status = 7;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 7;
            self->nandError = self->storageResult;
        }
        break;
    case 7:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            error = NANDWriteAsync(self->fileInfo, self->banner, self->bannerSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 8;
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
    case 8:
        if (self->storageResult == self->bannerSize) {
            self->storageResult = 1;
            error = NANDSafeCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 9;
            } else {
                self->job = 8;
                self->status = 5;
                self->nandError = error;
            }
        } else if (self->storageResult != 1) {
            self->job = 8;
            self->status = 5;
            self->nandError = self->storageResult;
        }
        break;
    case 9:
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
