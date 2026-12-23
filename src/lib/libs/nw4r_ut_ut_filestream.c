/* lib/libs/nw4r_ut_ut_filestream.c  0x802169F0-0x80216A0C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __sinit_ut_FileStream_cpp(void);
s32 nw4r_ut_FileStream_Write(void);
s32 nw4r_ut_FileStream_WriteAsync(void);
extern s32 typeInfo__Q34nw4r2ut10FileStream;

/* 802169F0 size 0x8 likely: default virtuals and file position helper */
s32 nw4r_ut_FileStream_Write(void) {
    return 0;
}

/* 802169F8 size 0x8 likely: default virtuals and file position helper */
s32 nw4r_ut_FileStream_WriteAsync(void) {
    return 0;
}

/* 80216A00 size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
void __sinit_ut_FileStream_cpp(void) {
    typeInfo__Q34nw4r2ut10FileStream = 0;
}
