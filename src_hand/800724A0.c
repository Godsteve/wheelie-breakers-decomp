s32 NANDDeleteAsync(const char *path, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);

/* Starts deleting the save data. banner.bin goes first; SaveDataManager_UpdateDelete then deletes SaveData.dat. */
void SaveDataManager_StartDelete(SaveDataManager *self) {
    s32 error;

    self->storageResult = 1;
    self->selfForCallback = self;
    error = NANDDeleteAsync("banner.bin", SaveDataManager_NandCallback, &self->selfForCallback);
    self->job = 4;
    /* -12 = the file does not exist, which is fine here. */
    if (error == 0 || error == -12) {
        self->step = 10;
        self->status = 1;
    } else {
        self->nandError = error;
        self->status = 8;
        self->job = 8;
    }
    self->retried = 0;
}
