/* lib/libs/sound_sdy_effect_3_part3.c  0x801E740C-0x801E7420. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern f32 Sdy_AuxLevels[3];
f32 Sdy_GetAuxLevel(s32 bus);

/* 801E740C size 0x14 likely: reads 803404F8 */
/* Returns the stored send level of one effect channel (0 to 2). */
f32 Sdy_GetAuxLevel(s32 bus) {
    return Sdy_AuxLevels[bus];
}
