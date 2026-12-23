/* game/race1/system_save_data_part3.c  0x8007340C-0x80073814. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 File_GetStatus(void *file);
s32 NANDCreateAsync(const char *path, u8 permission, u8 attribute, void (*callback)(s32, void *), void *block);
s32 NANDDelete(const char *path);
s32 NANDSafeCloseAsync(void *fileInfo, void (*callback)(s32, void *), void *block);
s32 NANDSimpleSafeCancel(void *fileInfo);
s32 NANDSimpleSafeOpenAsync(const char *path, void *fileInfo, u8 access, void *buffer, u32 size, void (*callback)(s32, void *), void *block);
s32 NANDWriteAsync(void *fileInfo, void *data, u32 size, void (*callback)(s32, void *), void *block);
void SaveDataManager_BuildBanner(SaveDataManager *self);
void SaveDataManager_NandCallback(s32 result, void *block);
void SaveDataManager_UpdateBannerWrite(SaveDataManager *self);

/* 8007340C size 0x2D4 proven: deletes and writes banner.bin again */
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

/* 800736E0 size 0x134 proven: title text and textures into a 0xF0A0 byte banner */
typedef struct NANDBanner {
    /* 0x0000 */ u32 signature;
    /* 0x0004 */ u32 flag;
    /* 0x0008 */ u16 iconSpeed;
    /* 0x000A */ u8 unkA[0x96];
    /* 0x00A0 */ u8 bannerTexture[0x6000];
    /* 0x60A0 */ u8 iconTexture[8][0x1200];
} NANDBanner; /* size 0xF0A0 */
typedef struct TplImage { u8 unk0[8]; void *data; } TplImage;
typedef struct TplDescriptor { TplImage *image; void *clut; } TplDescriptor;
typedef struct SaveBannerText { char gameTitle[0x2E]; char subTitle[0x24]; char comment[1]; } SaveBannerText;
extern const u16 sSaveBannerText[];
void NANDInitBanner(NANDBanner *banner, u32 flag, const u16 *title, const u16 *comment);
void *File_GetData(void *file);
void *TPLGet(void *palette, u32 id);
void *File_dtor(void *self, s32 mode);

/* Builds the banner of the save in memory: title texts, one large picture and 8 icon pictures. The two picture
 * files are deleted afterwards. */
void SaveDataManager_BuildBanner(SaveDataManager *self) {
    NANDBanner *banner = self->banner;
    s32 i;
    s32 fileNo;

    /* Both texts are parts of one longer text block. */
    NANDInitBanner(banner, 0, &sSaveBannerText[0x17], &sSaveBannerText[0x29]);
    /* File 0 holds the large picture. */
    self->tplPalette = File_GetData(self->bannerFile[0]);
    TPLBind(self->tplPalette);
    self->tplDescriptor = TPLGet(self->tplPalette, 0);
    memcpy(banner->bannerTexture, ((TplDescriptor *)self->tplDescriptor)->image->data, sizeof(banner->bannerTexture));
    /* File 1 holds the 8 icon pictures. */
    self->tplPalette = File_GetData(self->bannerFile[1]);
    TPLBind(self->tplPalette);
    for (i = 0; i < 8; i++) {
        self->tplDescriptor = TPLGet(self->tplPalette, i);
        memcpy(banner->iconTexture[i], ((TplDescriptor *)self->tplDescriptor)->image->data, sizeof(banner->iconTexture[i]));
        /* 2 bits per icon: how long it is shown. 2 = middle speed. */
        banner->iconSpeed = (banner->iconSpeed & ~(3 << (i * 2))) | (2 << (i * 2));
    }
    self->bannerSize = sizeof(NANDBanner);
    /* The files are not needed any more. */
    for (fileNo = 0; fileNo < 2; fileNo++) {
        if (self->bannerFile[fileNo] != NULL) {
            File_dtor(self->bannerFile[fileNo], 1);
            self->bannerFile[fileNo] = NULL;
        }
    }
}
