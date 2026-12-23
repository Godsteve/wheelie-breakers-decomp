/* lib/libs/nw4r_snd_snd_envgenerator.c  0x801FE678-0x801FE6BC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

f32 GetValue__Q44nw4r3snd6detail12EnvGeneratorCFv(void *arg0);
void Reset__Q44nw4r3snd6detail12EnvGeneratorFf(void *arg0, f32 farg0);

/* 801FE678 size 0x18 exact match: ADSR status machine, object order */
void Reset__Q44nw4r3snd6detail12EnvGeneratorFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (10.0f * farg0);
}

/* 801FE690 size 0x2C exact match: ADSR status machine, object order */
f32 GetValue__Q44nw4r3snd6detail12EnvGeneratorCFv(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) != 0) || (M2C_FIELD(arg0, f32 *, 0x10) != 0.0f)) {
        return M2C_FIELD(arg0, f32 *, 4) / 10.0f;
    }
    return 0.0f;
}
