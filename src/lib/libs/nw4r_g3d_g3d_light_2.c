/* lib/libs/nw4r_g3d_g3d_light_2.c  0x80241630-0x80241680. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetAmbLightObj__Q34nw4r3g3d8LightSetFv(void *arg0);

/* 80241630 size 0x50 likely: LightSetting / LightObj field access */
s32 GetAmbLightObj__Q34nw4r3g3d8LightSetFv(void *arg0) {
    s32 var_r4;
    u8 temp_r0;
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg0, void **, 0);
    var_r4 = 0;
    if ((temp_r5 != NULL) && ((void *) M2C_FIELD(arg0, void **, 4) != NULL)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 8);
        if ((s8) temp_r0 >= 0) {
            return M2C_FIELD(temp_r5, s32 *, 8) + ((s8) temp_r0 * 4);
        }
    }
    return 0;
}
