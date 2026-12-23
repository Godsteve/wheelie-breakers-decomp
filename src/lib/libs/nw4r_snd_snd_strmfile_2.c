/* lib/libs/nw4r_snd_snd_strmfile_2.c  0x8020D100-0x8020D1C0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u8 GetChannelCount__Q44nw4r3snd6detail14StrmFileLoaderCFv(void *arg0);
u8 *GetDataRefAddressImpl__Q44nw4r3snd6detail4UtilFQ54nw4r3snd6detail4Util7RefTypeUlPCv(u8, s32, void *);
s32 ReadStrmInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo(void *arg0);
M2C_UNK ReadStrmInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo(void *);
s32 ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi(void *arg0);
M2C_UNK ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi(void *);

/* 8020D100 size 0x48 guess: RSTM file parsing */
u8 GetChannelCount__Q44nw4r3snd6detail14StrmFileLoaderCFv(void *arg0) {
    void *temp_r4;

    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        return 0U;
    }
    temp_r4 = M2C_FIELD(arg0, void **, 8);
    return *GetDataRefAddressImpl__Q44nw4r3snd6detail4UtilFQ54nw4r3snd6detail4Util7RefTypeUlPCv(M2C_FIELD(temp_r4, u8 *, 0x18), M2C_FIELD(temp_r4, s32 *, 0x1C), temp_r4 + 8);
}

/* 8020D148 size 0x3C likely: RSTM file parsing */
s32 ReadStrmInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        return 0;
    }
    ReadStrmInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader8StrmInfo(arg0 + 4);
    return 1;
}

/* 8020D184 size 0x3C guess: RSTM file parsing */
s32 ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileLoaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        return 0;
    }
    ReadStrmTrackInfo__Q44nw4r3snd6detail14StrmFileReaderCFPQ54nw4r3snd6detail14StrmFileReader13StrmTrackInfoi(arg0 + 4);
    return 1;
}
