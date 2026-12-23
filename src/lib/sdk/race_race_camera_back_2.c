/* lib/sdk/race_race_camera_back_2.c  0x80124C00-0x80124C20. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void fn_80124C00(void *arg0, s32 arg1);

/* 80124C00 size 0x20 none:  */
void fn_80124C00(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        M2C_FIELD(arg0, s32 *, 0xBC) = 1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
}
