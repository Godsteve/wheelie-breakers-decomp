/* lib/libs/nw4r_snd_snd_dvdsoundarchive_4.c  0x801FE564-0x801FE5F4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r2ut19DvdLockedFileStreamFv(s32 arg0, s32 arg1);
extern s32 lbl_803B2908;
s32 *nw4r_snd_DvdSoundArchive_DvdFileStream_GetRuntimeTypeInfo(void);
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_GetSize(void *arg0);
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_ReadAsync(void);
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_Tell(void *arg0);
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_dtor(s32 arg0, s32 arg1);
s32 nw4r_snd_DvdSoundArchive_detail_GetFileAddress(void);
s32 nw4r_snd_DvdSoundArchive_detail_GetWaveDataFileAddress(void);

/* 801FE564 size 0x8 likely: vtable 802A2E98 slot order (ut FileStream) */
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_ReadAsync(void) {
    return 0;
}

/* 801FE56C size 0x8 likely: vtable 802A2E98 slot order (ut FileStream) */
s32 *nw4r_snd_DvdSoundArchive_DvdFileStream_GetRuntimeTypeInfo(void) {
    return &lbl_803B2908;
}

/* 801FE574 size 0x8 likely: vtable 802A2E98 slot order (ut FileStream) */
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_GetSize(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x74);
}

/* 801FE57C size 0x10 likely: vtable 802A2E98 slot order (ut FileStream) */
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_Tell(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x18) - M2C_FIELD(arg0, s32 *, 0x70);
}

/* 801FE58C size 0x8 likely: vtable 802A2F00 slot order */
s32 nw4r_snd_DvdSoundArchive_detail_GetWaveDataFileAddress(void) {
    return 0;
}

/* 801FE594 size 0x8 likely: vtable 802A2F00 slot order */
s32 nw4r_snd_DvdSoundArchive_detail_GetFileAddress(void) {
    return 0;
}

/* 801FE59C size 0x58 likely: vtable 802A2E98 slot order (ut FileStream) */
s32 nw4r_snd_DvdSoundArchive_DvdFileStream_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q34nw4r2ut19DvdLockedFileStreamFv(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
