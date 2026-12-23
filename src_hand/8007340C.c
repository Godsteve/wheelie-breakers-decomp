s32 NANDDelete(const char *path);
s32 NANDCreateAsync(const char *path, u8 permission, u8 attribute, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeOpenAsync(const char *path, void *fileInfo, u8 access, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDWriteAsync(void *fileInfo, void *data, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDSafeCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeCancel(void *fileInfo);
s32 File_GetStatus(void *file);
void SaveDataManager_BuildBanner(SaveDataManager *self);
void SaveDataManager_NandCallback(s32 result, void *block);

/* One frame of the job that writes banner.bin again. Every error also ends the job as "done" (job 7, status 2),
 * only the error number is kept, so a missing banner never stops the game. */
void SaveDataManager_UpdateBannerWrite(SaveDataManager *self) {
    s32 error;
    s32 loading;
    s32 i;

    switch (self->step) {
    /* Step 11: wait for the two pictures, build the banner and create the file anew. */
    case 11:
        loading = 0;
        for (i = 0; i < 2; i++) {
            if (File_GetStatus(self->bannerFile[i]) != 0) {
                loading = 1;
            }
        }
        if (!loading) {
            SaveDataManager_BuildBanner(self);
            NANDDelete("banner.bin");
            self->storageResult = 1;
            self->selfForCallback = self;
            error = NANDCreateAsync("banner.bin", 0x35, 0, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 6;
            } else {
                self->job = 7;
                self->status = 2;
                self->nandError = error;
            }
        }
        break;
    /* Step 6: file created. Open it in safe mode, which works on a copy. */
    case 6:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            self->selfForCallback = self;
            error = NANDSimpleSafeOpenAsync("banner.bin", self->fileInfo, 2, self->copyBuffer, self->copyBufferSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 7;
            } else {
                self->job = 7;
                self->status = 2;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            self->job = 7;
            self->status = 2;
            self->nandError = self->storageResult;
        }
        break;
    /* Step 7: file open. Write the banner. */
    case 7:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            self->selfForCallback = self;
            error = NANDWriteAsync(self->fileInfo, self->banner, self->bannerSize, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 8;
            } else {
                self->job = 7;
                self->status = 2;
                self->nandError = error;
            }
        } else if (self->storageResult < 0) {
            self->job = 7;
            self->status = 2;
            self->nandError = self->storageResult;
        }
        break;
    /* Step 8: all bytes written? Then close, which puts the copy in place. */
    case 8:
        if (self->storageResult == self->bannerSize) {
            self->storageResult = 1;
            error = NANDSafeCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 9;
            } else {
                self->job = 7;
                self->status = 2;
                self->nandError = error;
            }
        } else if (self->storageResult != 1) {
            NANDSimpleSafeCancel(self->fileInfo);
            self->job = 7;
            self->status = 2;
            self->nandError = self->storageResult;
        }
        break;
    /* Step 9: file closed. */
    case 9:
        if (self->storageResult == 0) {
            self->job = 7;
            self->status = 2;
        } else if (self->storageResult < 0) {
            self->job = 7;
            self->status = 2;
            self->nandError = self->storageResult;
        }
        break;
    }
}
