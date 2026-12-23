#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

struct FontTextureGlyphSheet { /* the first fields of a glyph sheet description */
    /* 0x0 */ u8 cellWidth;
    /* 0x1 */ u8 cellHeight;
    /* 0x2 */ s8 baselinePos;
    /* 0x3 */ u8 maxCharWidth;
    /* 0x4 */ u32 sheetSize;
    /* 0x8 */ u16 sheetNum;
    /* 0xA */ u16 sheetFormat;
};

/* Returns the texture format of the font images. */
extern "C" int nw4r_ut_ResFontBase_GetTextureFormat(const ResFontBase *self) {
    return ((const FontTextureGlyphSheet *)self->info->glyph)->sheetFormat;
}

#pragma cplusplus reset
