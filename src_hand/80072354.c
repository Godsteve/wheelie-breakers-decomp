s32 NANDOpenAsync(const char *path, void *fileInfo, u8 access, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);

/* Starts writing SaveData.dat. The file is opened here; SaveDataManager_UpdateSave does the rest. */
void SaveDataManager_StartSave(SaveDataManager *self, void *data, s32 size) {
    s32 error;

    self->data = data;
    /* File sizes are rounded up to a multiple of 32 bytes. */
    self->dataSize = (size + 0x1F) & ~0x1F;
    /* 1 = waiting. The callback puts the real result here. */
    self->storageResult = 1;
    self->selfForCallback = self;
    /* Access mode 2 = write. */
    error = NANDOpenAsync("SaveData.dat", self->fileInfo, 2, SaveDataManager_NandCallback, &self->selfForCallback);
    self->step = 0;
    if (error != 0) {
        /* Could not be started: job 8 = stopped by an error. */
        self->status = 3;
        self->nandError = error;
        self->job = 8;
    } else {
        self->job = 1;
        self->status = 1;
    }
    self->retried = 0;
}
