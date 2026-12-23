/* lib/libs/sound_sdy_part2.c  0x801E31B4-0x801E31B8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK Sdy_CheckGroupLoading();
void Sdy_IsGroupLoading(void);

/* 801E31B4 size 0x4 guess: tail call 801E870C */
void Sdy_IsGroupLoading(void) {
    Sdy_CheckGroupLoading();
}
