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
