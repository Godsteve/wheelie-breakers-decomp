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
