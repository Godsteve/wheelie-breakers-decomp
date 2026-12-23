/* game/race1/system_save_data__80073148.c: SaveDataManager_UpdateBannerCheck. Belongs to game/race1/system_save_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80073148 size 0x2C4 proven: reads banner.bin and compares it with a new one */
#include "wb/race1.h"

#define BANNER_SIZE 0xF0A0
extern const char sBannerFileName[];
extern const char sBannerTexturePaths[][21];
s32 NANDClose(void *fileInfo);
s32 NANDCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDOpenAsync(const char *path, void *fileInfo, u8 access, void (*callback)(s32, void *), void *block);
s32 NANDReadAsync(void *fileInfo, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);
void SaveDataManager_BuildBanner(SaveDataManager *self);
s32 File_GetStatus(void *file);
void *File_ctor(void *self, const char *path, s8 priority);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void __dl__FPv(void *p);
s32 memcmp(const void *a, const void *b, u32 size);

#pragma dont_inline off
#pragma inline_depth(8)
static inline void SaveDataManager_FreeData(SaveDataManager *self) {
    if (self->data != NULL) {
        __dl__FPv(self->data);
    }
    self->data = NULL;
    self->dataSize = 0;
}
static inline void *new_File(const char *path) {
    void *file = operator_new(0x10C, 0);

    if (file != NULL) {
        file = File_ctor(file, path, 1);
    }
    return file;
}

/* compares the banner on the console with the one of the game; on any difference or error it is written anew */
void SaveDataManager_UpdateBannerCheck(SaveDataManager *self) {
    s32 rewrite = 0;
    s32 loading;
    s32 i;

    switch (self->step) {
    case 11:
        loading = 0;
        for (i = 0; i < 2; i++) {
            if (File_GetStatus(self->bannerFile[i]) != 0) {
                loading = 1;
            }
        }
        if (!loading) {
            SaveDataManager_BuildBanner(self);
            self->dataSize = BANNER_SIZE;
            self->data = operator_new_array(self->dataSize, 0);
            self->storageResult = 1;
            self->selfForCallback = self;
            if (NANDOpenAsync(sBannerFileName, self->fileInfo, 1, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 7;
            } else {
                rewrite = 1;
            }
        }
        break;
    case 7:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            self->selfForCallback = self;
            if (NANDReadAsync(self->fileInfo, self->data, self->dataSize, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 8;
            } else {
                rewrite = 1;
            }
        } else if (self->storageResult < 0) {
            rewrite = 1;
        }
        break;
    case 8:
        if (self->storageResult == self->bannerSize) {
            self->storageResult = 1;
            if (NANDCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 9;
            } else {
                NANDClose(self->fileInfo);
                rewrite = 1;
            }
        } else if (self->storageResult != 1) {
            NANDClose(self->fileInfo);
            rewrite = 1;
        }
        break;
    case 9:
        if (self->storageResult == 0) {
            if (memcmp(self->banner, self->data, self->dataSize) != 0) {
                rewrite = 1;
            } else {
                self->job = 7;
                self->status = 2;
                SaveDataManager_FreeData(self);
            }
        } else if (self->storageResult < 0) {
            rewrite = 1;
        }
        break;
    }
    if (rewrite) {
        SaveDataManager_FreeData(self);
        self->banner = operator_new(BANNER_SIZE, 0);
        self->bannerFile[0] = new_File(sBannerTexturePaths[0]);
        self->bannerFile[1] = new_File(sBannerTexturePaths[1]);
        self->status = 1;
        self->job = 6;
        self->step = 11;
    }
}
