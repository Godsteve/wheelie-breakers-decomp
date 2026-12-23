/* the layout differs from nw4r::ut: the members start 4 bytes earlier */
typedef struct HBMTextWriterW {
    /* 0x00 */ u8 charWriter[0x48];
    /* 0x48 */ f32 widthLimit;
    /* 0x4C */ f32 charSpace;
    /* 0x50 */ f32 lineSpace;
    /* 0x54 */ s32 tabWidth;
} HBMTextWriterW;

/* Returns the width of a tab, in characters. */
s32 nw4hbm_ut_TextWriterBase_w_GetTabWidth(const HBMTextWriterW *self) {
    return self->tabWidth;
}
