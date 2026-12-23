/* game/race1/system_save_data_part2.c  0x8007229C-0x80073148. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *File_ctor(void *self, const char *path, s8 async);
s32 NANDCheck(u32 blocks, u32 files, u32 *answer);
s32 NANDClose(void *fileInfo);
s32 NANDCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDCreateAsync(const char *path, u8 perm, u8 attr, void (*callback)(s32, void *), void *block);
s32 NANDDeleteAsync(const char *path, void (*callback)(s32, void *), void *block);
s32 NANDGetType(M2C_UNK *, M2C_UNK *);
s32 NANDOpenAsync(const char *path, void *fileInfo, u8 access, void (*callback)(s32, void *), void *block);
s32 NANDReadAsync(void *fileInfo, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDSafeCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeCancel(void *fileInfo);
s32 NANDSimpleSafeOpenAsync(const char *path, void *fileInfo, u8 access, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDWriteAsync(void *fileInfo, void *data, u32 size, void (*callback)(s32, void *), void *block);
s32 SaveDataManager_CalcBlocks(SaveDataManager *self, s32 dataSize);
s32 SaveDataManager_CheckFreeSpace(SaveDataManager *self, s32 dataSize);
s32 SaveDataManager_Exists(void);
s32 SaveDataManager_GetErrorKind(SaveDataManager *self);
s32 SaveDataManager_GetStatus(SaveDataManager *self);
void SaveDataManager_NandCallback(s32 result, void *block);
void SaveDataManager_StartBannerCheck(SaveDataManager *self);
void SaveDataManager_StartCreate(SaveDataManager *self, void *data, s32 size);
void SaveDataManager_StartDelete(SaveDataManager *self);
void SaveDataManager_StartLoad(SaveDataManager *self, void *data, s32 size);
void SaveDataManager_StartSave(SaveDataManager *self, void *data, s32 size);
void SaveDataManager_UpdateCreate(SaveDataManager *self);
void SaveDataManager_UpdateDelete(SaveDataManager *self);
void SaveDataManager_UpdateLoad(SaveDataManager *self);
void SaveDataManager_UpdateSave(SaveDataManager *self);
f64 ceil(f64 x);
void *operator_new(s32 size, s32 heap);
extern const char sBannerFileName[];
extern const char sBannerTexturePaths[][21];
extern const char sSaveDataFileName[];

/* 8007229C size 0xB8 proven: loads the banner textures, job 9 */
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

/* 80072354 size 0xA4 proven: opens SaveData.dat with access 2 (write), job 1 */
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

/* 800723F8 size 0xA8 proven: opens SaveData.dat with access 1 (read), job 2 */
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

/* 800724A0 size 0x90 proven: deletes banner.bin, then SaveData.dat, job 4 */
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

/* 80072530 size 0x8 proven: returns +0x228 */
s32 SaveDataManager_GetStatus(SaveDataManager *self) {
    return self->status;
}

/* 80072538 size 0xB0 proven: maps NAND error codes to 1..8 */
/* Returns which kind of error stopped the save job (0 = no error), so that the right message can be shown.
 * Unknown NAND error codes give 6. */
s32 SaveDataManager_GetErrorKind(SaveDataManager *self) {
    s32 kind;

    /* Job 8 = stopped by an error. */
    if (self->job != 8) {
        return 0;
    }
    kind = 6;
    switch (self->nandError) {
    case -4:
        kind = 4;
        break;
    case -15:
    case -5:
        kind = 1;
        break;
    case -9:
        kind = 2;
        break;
    case -11:
        kind = 3;
        break;
    case -18:
        kind = 7;
        break;
    case -19:
        kind = 8;
        break;
    case -64:
        kind = 5;
        break;
    }
    return kind;
}

/* 800725E8 size 0x34 likely: returns 1 when SaveData.dat is found | live: ran only where expected */
s32 SaveDataManager_Exists(void) {
    M2C_UNK sp8;

    return NANDGetType("SaveData.dat", &sp8) == 0;
}

/* 8007261C size 0x134 proven: file and banner size in 16 KB blocks, two inodes */
/* asks whether a save file of dataSize bytes and the banner fit on the console */
s32 SaveDataManager_CheckFreeSpace(SaveDataManager *self, s32 dataSize) {
    u32 answer;
    u32 blocks;
    s32 retry;
    f32 blockSize = 16384.0f;

    blocks = (u32) (f32) ceil(dataSize / blockSize);

    blocks += (u32) (f32) ceil(61600.0f / blockSize);
    for (retry = 0; retry < 3; retry++) {
        if (NANDCheck(blocks, 2, &answer) == 0) {
            if (answer == 0) {
                return 1;
            }
            if ((answer & 1) || (answer & 4)) {
                self->nandError = -18;
                self->job = 8;
            } else if ((answer & 2) || (answer & 8)) {
                self->nandError = -19;
                self->job = 8;
            } else {
                self->nandError = -18;
                self->job = 8;
            }
            return 0;
        }
    }
    return 1;
}

/* 80072750 size 0x5C proven: (size + 0xF0A0) / 128 KB, rounded up */
/* Returns how many blocks of the Wii memory the save needs for dataSize bytes plus the banner, rounded up. */
s32 SaveDataManager_CalcBlocks(SaveDataManager *self, s32 dataSize) {
    /* One block is 128 KB. */
    f32 blockSize = 131072.0f;
    /* Size of banner.bin (0xF0A0 bytes). */
    f32 bannerSize = 61600.0f;

    return (f32)ceil((dataSize + bannerSize) / blockSize);
}

/* 800727AC size 0xA8 proven: loads banner textures, job 5 */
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

/* 80072854 size 0x204 proven: read and close */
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

/* 80072A58 size 0x1D4 proven: write and close */
/* One frame of the save job: wait for the open, write the data, close the file. storageResult is filled in by
 * the callback; 1 means still waiting. */
void SaveDataManager_UpdateSave(SaveDataManager *self) {
    switch (self->step) {
    /* Step 0: file open? Then write the data. */
    case 0:
        if (self->storageResult == 0) {
            self->storageResult = 1;
            if (NANDWriteAsync(self->fileInfo, self->data, self->dataSize, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 1;
            } else {
                self->job = 8;
                self->status = 3;
                self->nandError = self->storageResult;
            }
        } else if (self->storageResult < 0) {
            self->job = 8;
            self->status = 3;
            self->nandError = self->storageResult;
        }
        break;
    /* Step 1: the result of a write is the number of bytes written. */
    case 1:
        if (self->storageResult == self->dataSize) {
            self->storageResult = 1;
            if (NANDCloseAsync(self->fileInfo, SaveDataManager_NandCallback, &self->selfForCallback) == 0) {
                self->step = 4;
            } else {
                NANDClose(self->fileInfo);
                self->job = 8;
                self->status = 5;
                self->nandError = self->storageResult;
            }
        /* Writing failed. */
        } else if (self->storageResult != 1) {
            NANDClose(self->fileInfo);
            /* Start the whole save again. For error -15 this happens only once; -5 is retried every time. */
            if (self->storageResult == -5 || (self->storageResult == -15 && !self->retried)) {
                SaveDataManager_StartSave(self, self->data, self->dataSize);
                self->retried = 1;
            } else {
                self->job = 8;
                self->status = 5;
                self->nandError = self->storageResult;
            }
        }
        break;
    /* Step 4: file closed. Job 7 and status 2 = done. */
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
    }
}

/* 80072C2C size 0x418 proven: safe open, write, close for save file and banner */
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

/* 80073044 size 0x104 proven: second delete step */
/* One frame of the delete job. When banner.bin is gone, SaveData.dat is deleted. Error -12 (file does not
 * exist) counts as success. */
void SaveDataManager_UpdateDelete(SaveDataManager *self) {
    s32 error;

    switch (self->step) {
    /* Step 10: wait for banner.bin, then delete SaveData.dat. */
    case 10:
        if (self->storageResult == 0 || self->storageResult == -12) {
            self->storageResult = 1;
            self->selfForCallback = self;
            error = NANDDeleteAsync("SaveData.dat", SaveDataManager_NandCallback, &self->selfForCallback);
            if (error == 0) {
                self->step = 12;
            } else {
                self->nandError = error;
                self->job = 8;
                self->status = 8;
            }
        } else if (self->storageResult < 0) {
            self->nandError = self->storageResult;
            self->job = 8;
            self->status = 8;
        }
        break;
    case 11:
        break;
    /* Step 12: wait for SaveData.dat. */
    case 12:
        if (self->storageResult == 0 || self->storageResult == -12) {
            self->job = 7;
            self->status = 2;
        } else if (self->storageResult < 0) {
            self->nandError = self->storageResult;
            self->job = 8;
            self->status = 8;
        }
        break;
    }
}
