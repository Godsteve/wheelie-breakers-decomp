s32 NANDOpenAsync(const char *path, void *fileInfo, u8 access, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);

/* Starts reading SaveData.dat. The file is opened here; SaveDataManager_UpdateLoad does the rest. */
void SaveDataManager_StartLoad(SaveDataManager *self, void *data, s32 size) {
    s32 error;

    self->data = data;
    /* File sizes are rounded up to a multiple of 32 bytes. */
    self->dataSize = (size + 0x1F) & ~0x1F;
    /* 1 = waiting. The callback puts the real result here. */
    self->storageResult = 1;
    self->selfForCallback = self;
    /* Access mode 1 = read. */
    error = NANDOpenAsync("SaveData.dat", self->fileInfo, 1, SaveDataManager_NandCallback, &self->selfForCallback);
    self->step = 0;
    self->job = 2;
    if (error != 0) {
        /* Could not be started: job 8 = stopped by an error. */
        self->status = 3;
        self->nandError = error;
        self->job = 8;
    } else {
        self->status = 1;
    }
    self->retried = 0;
}
