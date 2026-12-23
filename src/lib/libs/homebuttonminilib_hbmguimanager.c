/* lib/libs/homebuttonminilib_hbmguimanager.c  0x801C4450-0x801C4488. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u8 isTriggerTarger__Q310homebutton3gui9ComponentFv(void *arg0);
void onTrig__Q310homebutton3gui9ComponentFUlR3Vec(void *arg0, s32 arg1, void *arg2);

/* 801C4450 size 0x8 exact match: reads +0x24 */
u8 isTriggerTarger__Q310homebutton3gui9ComponentFv(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x24);
}

/* 801C4458 size 0x30 exact match: position in the library object order, behaviour and call structure */
void onTrig__Q310homebutton3gui9ComponentFUlR3Vec(void *arg0, s32 arg1, void *arg2) {
    if (arg1 & M2C_FIELD(arg0, s32 *, 0x1C)) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(arg0, s8 *, 0x18) = 1;
    }
}
