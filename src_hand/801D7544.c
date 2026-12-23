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
