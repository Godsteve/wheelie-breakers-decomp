/* lib/libs/nw4r_ut_ut_resfontbase_2.c  0x80217720-0x8021787C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80217720 size 0x54 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

namespace nw4r {
namespace ut {

class CharStrmReader {
public:
    u16 ReadNextCharUTF8();
    u16 ReadNextCharUTF16();
    u16 ReadNextCharSJIS();
    u16 ReadNextCharCP1252();
};

}
}
typedef u16 (CharStrmReader::*ReaderFunc)();

struct Font {
    /* 0x0 */ const void *const *vtable;
    /* 0x4 */ ReaderFunc readerFunc;
};
struct FontResource : public Font { /* nw4r::ut::detail::ResFontBase */
    /* 0x10 */ void *resource;
    /* 0x14 */ FontInformation *info;
    /* 0x18 */ u16 lastCharCode;
    /* 0x1A */ u16 lastGlyphIndex;
};
enum { GLYPH_INDEX_NOT_FOUND = 0xFFFF };

extern "C" {
extern const void *const lbl_802A36A0[];        /* vtable of Font */
extern const void *const nw4r_ut_ResFontBase_vtable[];
extern const ReaderFunc lbl_802A3700;          /* &CharStrmReader::ReadNextCharCP1252 */

static inline void Font_ctor(Font *self) {
    self->vtable = lbl_802A36A0;
    self->readerFunc = lbl_802A3700;
}

/* Constructor of the base class for fonts from a file. No file is set yet and no character was looked up. */
FontResource *nw4r_ut_ResFontBase_ctor(FontResource *self) {
    Font_ctor(self);
    self->vtable = nw4r_ut_ResFontBase_vtable;
    self->resource = NULL;
    self->info = NULL;
    self->lastCharCode = 0;
    self->lastGlyphIndex = GLYPH_INDEX_NOT_FOUND;
    return self;
}
}

#pragma cplusplus reset
#pragma pop

/* 80217774 size 0x40 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

extern "C" {
void __dl__FPv(void *memory);

/* flag > 0: the object was allocated and its memory is given back */
ResFontBase *nw4r_ut_ResFontBase_dtor(ResFontBase *self, s16 flag) {
    if (self != NULL && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}
}

#pragma cplusplus reset
#pragma pop

/* 802177B4 size 0xC likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Stores the font file and the font information inside it. */
extern "C" void nw4r_ut_ResFontBase_SetResourceBuffer(ResFontBase *self, void *buffer, FontInformation *info) {
    self->resource = buffer;
    self->info = info;
}

#pragma cplusplus reset
#pragma pop

/* 802177C0 size 0xC likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the width of the font. */
extern "C" int nw4r_ut_ResFontBase_GetWidth(const ResFontBase *self) {
    return self->info->width;
}

#pragma cplusplus reset
#pragma pop

/* 802177CC size 0xC likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the height of the font. */
extern "C" int nw4r_ut_ResFontBase_GetHeight(const ResFontBase *self) {
    return self->info->height;
}

#pragma cplusplus reset
#pragma pop

/* 802177D8 size 0xC likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the height of the letters above the base line. */
extern "C" int nw4r_ut_ResFontBase_GetAscent(const ResFontBase *self) {
    return self->info->ascent;
}

#pragma cplusplus reset
#pragma pop

/* 802177E4 size 0x14 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the height of the part below the base line. */
extern "C" int nw4r_ut_ResFontBase_GetDescent(const ResFontBase *self) {
    return self->info->height - self->info->ascent;
}

#pragma cplusplus reset
#pragma pop

/* 802177F8 size 0x14 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the position of the base line inside a cell of the font image. */
extern "C" int nw4r_ut_ResFontBase_GetBaselinePos(const ResFontBase *self) {
    return self->info->glyph->baselinePos;
}

#pragma cplusplus reset
#pragma pop

/* 8021780C size 0x10 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the height of a cell in the font image. */
extern "C" int nw4r_ut_ResFontBase_GetCellHeight(const ResFontBase *self) {
    return self->info->glyph->cellHeight;
}

#pragma cplusplus reset
#pragma pop

/* 8021781C size 0x10 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the width of a cell in the font image. */
extern "C" int nw4r_ut_ResFontBase_GetCellWidth(const ResFontBase *self) {
    return self->info->glyph->cellWidth;
}

#pragma cplusplus reset
#pragma pop

/* 8021782C size 0x10 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the width of the widest character. */
extern "C" int nw4r_ut_ResFontBase_GetMaxCharWidth(const ResFontBase *self) {
    return self->info->glyph->maxCharWidth;
}

#pragma cplusplus reset
#pragma pop

/* 8021783C size 0x8 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

enum KindOfFont { FONT_TYPE_NULL, FONT_TYPE_ROM, FONT_TYPE_RESOURCE };

/* Tells that this font comes from a file. */
extern "C" KindOfFont nw4r_ut_ResFontBase_GetType(const ResFontBase *self) {
    return FONT_TYPE_RESOURCE;
}

#pragma cplusplus reset
#pragma pop

/* 80217844 size 0x10 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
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
#pragma pop

/* 80217854 size 0x10 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the distance between two lines of text. */
extern "C" int nw4r_ut_ResFontBase_GetLineFeed(const ResFontBase *self) {
    return self->info->linefeed;
}

#pragma cplusplus reset
#pragma pop

/* 80217864 size 0x18 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

struct CharWidths { /* size 3 */
    /* 0x0 */ s8 left;
    /* 0x1 */ u8 glyphWidth;
    /* 0x2 */ s8 charWidth;
};

/* Returns the widths used for characters that have no entry of their own. */
extern "C" const CharWidths nw4r_ut_ResFontBase_GetDefaultCharWidths(const ResFontBase *self) {
    return *(const CharWidths *)&self->info->defaultLeft;
}

#pragma cplusplus reset
#pragma pop
