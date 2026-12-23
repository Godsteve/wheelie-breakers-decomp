/* lib/libs/sound_sdy_main.c  0x801E4830-0x801E4850. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void Sdy_SetupDefaultConfig(void *arg0);

/* 801E4830 size 0x20 guess: sdy driver main thread, call structure */
void Sdy_SetupDefaultConfig(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
}
