/* lib/libs/sound_sdy_effect_3_part2.c  0x801E73D0-0x801E73EC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern f32 Sdy_AuxLevels[3];
void Sdy_InitAuxLevels(void);

/* 801E73D0 size 0x1C likely: inits 803404F8 */
/* Sets the send levels of the three effect channels to 0. */
void Sdy_InitAuxLevels(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Sdy_AuxLevels[i] = 0.0f;
    }
}
