extern const char sBannerTexturePaths[][21];
void *operator_new(s32 size, s32 heap);
void *File_ctor(void *self, const char *path, s8 async);

/* Starts the banner check (job 5). It loads the two banner pictures first, so the banner can be written again
 * if needed. */
void SaveDataManager_StartBannerCheck(SaveDataManager *self) {
    void *file;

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
    self->status = 1;
    self->job = 5;
    self->step = 11;
}
