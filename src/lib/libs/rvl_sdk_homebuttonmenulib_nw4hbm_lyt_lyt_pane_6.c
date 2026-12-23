/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_6.c  0x801D6AA4-0x801D6AAC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4hbm_lyt_Pane_GetMaterial(void *arg0);

/* 801D6AA4 size 0x8 likely: position in the library object order, behaviour and call structure */
s32 nw4hbm_lyt_Pane_GetMaterial(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x28);
}
