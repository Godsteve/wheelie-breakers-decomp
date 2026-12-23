/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox__801D754C.c: nw4hbm_lyt_TextBox_GetTextColor. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox.c, kept apart because its declarations differ from its neighbours'. */
/* 801D754C size 0x2C likely: split from 801D7544; exact as its own function */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
struct Color8 {
    u8 r, g, b, a;
    inline Color8(const Color8 &other) : r(other.r), g(other.g), b(other.b), a(other.a) {}
};
struct TextBox {
    u8 unk0[0xD8];
    Color8 textColors[2]; /* 0xD8: top and bottom */
};

/* Returns one of the text colours of a text box. type chooses the colour. */
extern "C" Color8 nw4hbm_lyt_TextBox_GetTextColor(const TextBox *self, u32 type) {
    return self->textColors[type];
}
