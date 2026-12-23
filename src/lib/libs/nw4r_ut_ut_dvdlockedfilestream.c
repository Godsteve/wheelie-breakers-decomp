/* lib/libs/nw4r_ut_ut_dvdlockedfilestream.c  0x80217480-0x8021748C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __sinit_ut_DvdLockedFileStream_cpp(void);
extern M2C_UNK *lbl_803B2908;
extern M2C_UNK nw4r_ut_DvdFileStream_typeInfo;

/* 80217480 size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
void __sinit_ut_DvdLockedFileStream_cpp(void) {
    lbl_803B2908 = &nw4r_ut_DvdFileStream_typeInfo;
}
