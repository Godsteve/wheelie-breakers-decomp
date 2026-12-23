/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material_part2.c  0x801D44B0-0x801D44C4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetTexSRTAry__Q36nw4hbm3lyt8MaterialFv(void *arg0);

/* 801D44B0 size 0x14 likely: position in the library object order, behaviour and call structure */
s32 GetTexSRTAry__Q36nw4hbm3lyt8MaterialFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x58) + (((u32) M2C_FIELD(arg0, u32 *, 0x4C) >> 0x17U) & 0x1E0);
}
