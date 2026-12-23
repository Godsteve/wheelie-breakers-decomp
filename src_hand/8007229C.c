extern const char sBannerTexturePaths[][21];
void *operator_new(s32 size, s32 heap);
void *File_ctor(void *self, const char *path, s8 async);

/* Starts creating new save data. First the two banner pictures are loaded; the files themselves are made when
 * they are there (job 9). */
void SaveDataManager_StartCreate(SaveDataManager *self, void *data, s32 size) {
    void *file;

    self->data = data;
    /* File sizes are rounded up to a multiple of 32 bytes. */
    self->dataSize = (size + 0x1F) & ~0x1F;
    /* Memory for the whole banner file. */
    self->banner = operator_new(0xF0A0, 0);
    file = operator_new(0x10C, 0);
    if (file != NULL) {
        file = File_ctor(file, sBannerTexturePaths[0], 1);
    }
    self->bannerFile[0] = file;
    file = operator_new(0x10C, 0);
    if (file != NULL) {
        file = File_ctor(file, sBannerTexturePaths[1], 1);
    }
    self->bannerFile[1] = file;
    /* Status 1 = busy. */
    self->status = 1;
    self->job = 9;
    self->retried = 0;
}
