/* lib/libs/nw4r_ut_ut_dvdfilestream.c  0x802170C0-0x802170E0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4r_ut_DvdFileStream_CanAsync(void);
s32 *nw4r_ut_DvdFileStream_GetRuntimeTypeInfo(void);
s32 nw4r_ut_DvdFileStream_GetSize(void *arg0);
s32 nw4r_ut_DvdFileStream_Tell(void *arg0);
extern s32 nw4r_ut_DvdFileStream_typeInfo;

/* 802170C0 size 0x8 likely: vtable 802A35A0 slot order, DVD calls */
s32 nw4r_ut_DvdFileStream_CanAsync(void) {
    return 1;
}

/* 802170C8 size 0x8 likely: vtable 802A35A0 slot order, DVD calls */
s32 nw4r_ut_DvdFileStream_GetSize(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

/* 802170D0 size 0x8 likely: vtable 802A35A0 slot order, DVD calls */
s32 nw4r_ut_DvdFileStream_Tell(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x18);
}

/* 802170D8 size 0x8 likely: vtable 802A35A0 slot order, DVD calls */
s32 *nw4r_ut_DvdFileStream_GetRuntimeTypeInfo(void) {
    return &nw4r_ut_DvdFileStream_typeInfo;
}
