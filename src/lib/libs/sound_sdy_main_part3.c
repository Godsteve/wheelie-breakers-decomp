/* lib/libs/sound_sdy_main_part3.c  0x801E4B6C-0x801E4B74. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 *Sdy_GetResetFlag(void);
extern s32 lbl_803B2814;

/* 801E4B6C size 0x8 guess: returns 803B2814 */
s32 *Sdy_GetResetFlag(void) {
    return &lbl_803B2814;
}
