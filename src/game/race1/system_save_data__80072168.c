/* game/race1/system_save_data__80072168.c: SaveDataManager_Update. Belongs to game/race1/system_save_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80072168 size 0x134 proven: switch over job +0xD0; creates SaveData.dat after the banner load */
#include "wb/race1.h"

extern const char sSaveDataFileName[];
s32 File_GetStatus(void *file);
s32 NANDCreateAsync(const char *path, u8 perm, u8 attr, void (*callback)(s32, void *), void *block);
void SaveDataManager_NandCallback(s32 result, void *block);
void SaveDataManager_BuildBanner(SaveDataManager *self);
void SaveDataManager_UpdateSave(SaveDataManager *self);
void SaveDataManager_UpdateLoad(SaveDataManager *self);
void SaveDataManager_UpdateCreate(SaveDataManager *self);
void SaveDataManager_UpdateDelete(SaveDataManager *self);
void SaveDataManager_UpdateBannerCheck(SaveDataManager *self);
void SaveDataManager_UpdateBannerWrite(SaveDataManager *self);

#pragma dont_inline off
#pragma inline_depth(8)
/* starts creating the save file */
static inline void SaveDataManager_StartCreate(SaveDataManager *self) {
    s32 error;

    self->selfForCallback = self;
    self->storageResult = 1;
    error = NANDCreateAsync(sSaveDataFileName, 0x35, 0, SaveDataManager_NandCallback, &self->selfForCallback);
    self->step = 3;
    if (error != 0) {
        self->status = 3;
        self->nandError = error;
        self->job = 8;
    } else {
        self->job = 3;
        self->status = 1;
    }
    self->retried = 0;
}

static inline s32 SaveDataManager_IsBannerLoading(SaveDataManager *self) {
    s32 loading = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (File_GetStatus(self->bannerFile[i]) != 0) {
            loading = 1;
        }
    }
    return loading;
}

/* Runs the current save job for one frame. The work is asynchronous, so this has to be called every frame until
 * the job is done. */
void SaveDataManager_Update(SaveDataManager *self) {
    switch (self->job) {
    /* Job 9 = wait for the two banner pictures, then create the save data. */
    case 9:
        if (!SaveDataManager_IsBannerLoading(self)) {
            SaveDataManager_BuildBanner(self);
            SaveDataManager_StartCreate(self);
        }
        break;
    case 1:
        SaveDataManager_UpdateSave(self);
        break;
    case 2:
        SaveDataManager_UpdateLoad(self);
        break;
    case 3:
        SaveDataManager_UpdateCreate(self);
        break;
    case 4:
        SaveDataManager_UpdateDelete(self);
        break;
    case 5:
        SaveDataManager_UpdateBannerCheck(self);
        break;
    case 6:
        SaveDataManager_UpdateBannerWrite(self);
        break;
    /* No job, done, or stopped by an error: nothing to do. */
    case 0:
    case 7:
    case 8:
        break;
    }
}
