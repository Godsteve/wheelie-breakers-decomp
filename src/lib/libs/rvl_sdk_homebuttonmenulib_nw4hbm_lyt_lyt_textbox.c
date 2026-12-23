/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox.c  0x801D7544-0x801D754C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801D7544 size 0x8 likely: position in the library object order, behaviour and call structure */
#pragma cplusplus on
struct Color8 {
    u8 r, g, b, a;
    Color8(const Color8 &other);
};
struct TextBox;
extern "C" Color8 nw4hbm_lyt_TextBox_GetTextColor(const TextBox *self, u32 type);

/* corners 0 and 1 are the top, 2 and 3 the bottom */
extern "C" Color8 nw4hbm_lyt_TextBox_GetVtxColor(const TextBox *self, u32 corner) {
    return nw4hbm_lyt_TextBox_GetTextColor(self, corner / 2);
}
