/* lib/libs/nw4r_snd_snd_envgenerator_part2.c  0x801FE830-0x801FE848. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void SetHold__Q44nw4r3snd6detail12EnvGeneratorFi(void *arg0, s32 arg1);

/* 801FE830 size 0x18 likely: ADSR status machine, object order */
void SetHold__Q44nw4r3snd6detail12EnvGeneratorFi(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = arg1 + 1;
    M2C_FIELD(arg0, s16 *, 0x16) = (s16) ((s32) (temp_r0 * temp_r0) / 4);
}
