/* lib/libs/nw4r_snd_snd_strmfile.c  0x8020CB54-0x8020CB64. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_StrmFileReader_ctor(void *arg0);

/* 8020CB54 size 0x10 likely: RSTM file parsing */
void nw4r_snd_StrmFileReader_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
