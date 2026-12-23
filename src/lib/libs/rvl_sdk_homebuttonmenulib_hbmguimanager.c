/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager.c  0x801C3F6C-0x801C3F84. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern struct HBMComponent;
void homebutton_gui_Component_onPoint(struct HBMComponent *self);
u8 isPointed__Q310homebutton3gui9ComponentFi(s32 arg0, s32 arg1);
s32 isVisible__Q310homebutton3gui9ComponentFv(void);

/* 801C3F6C size 0x8 likely: base version returns 1 */
s32 isVisible__Q310homebutton3gui9ComponentFv(void) {
    return 1;
}

/* 801C3F74 size 0xC likely: byte at 4+chan */
u8 isPointed__Q310homebutton3gui9ComponentFi(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + arg1), u8 *, 4);
}

/* 801C3F80 size 0x4 guess: empty */
/* empty in the base class */
void homebutton_gui_Component_onPoint(struct HBMComponent *self) {
}
