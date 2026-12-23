/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3_part2.c  0x801CF398-0x801CF3B4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 getSelectBtnNum__Q210homebutton10HomeButtonFv(void *arg0);

/* 801CF398 size 0x1C likely: position in the library object order, behaviour and call structure */
s32 getSelectBtnNum__Q210homebutton10HomeButtonFv(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0x12) {
        return -1;
    }
    return M2C_FIELD(arg0, s32 *, 0xB8);
}
