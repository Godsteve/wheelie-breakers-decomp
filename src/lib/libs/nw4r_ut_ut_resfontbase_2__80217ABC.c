/* lib/libs/nw4r_ut_ut_resfontbase_2__80217ABC.c: nw4r_ut_ResFontBase_GetGlyph. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80217ABC size 0xC4 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#include "wb/libs.h"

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
struct FontWidth {
    /* 0x0 */ u16 indexBegin;
    /* 0x2 */ u16 indexEnd;
    /* 0x4 */ FontWidth *next;
    /* 0x8 */ CharWidths widthTable[1];
};
struct FontCodeMap {
    /* 0x0 */ u16 codeBegin;
    /* 0x2 */ u16 codeEnd;
    /* 0x4 */ u16 mappingMethod;
    /* 0x6 */ u16 reserved;
    /* 0x8 */ FontCodeMap *next;
    /* 0xC */ u16 mapInfo[1];
};
enum { GLYPH_INDEX_NOT_FOUND = 0xFFFF };

extern "C" {
u16 FindGlyphIndex__Q44nw4r2ut6detail11ResFontBaseCFPCQ34nw4r2ut11FontCodeMapUs_80217C44(const ResFontBase *self, const FontCodeMap *map, u16 c);
}

/* searches the code tables; the last result is kept */
static inline u16 FindGlyphIndex(ResFontBase *self, u16 c) {
    if (c == self->lastCharCode) {
        return self->lastGlyphIndex;
    }
    self->lastCharCode = c;
    for (const FontCodeMap *map = (const FontCodeMap *)self->info->codeMap; map != NULL; map = map->next) {
        if (map->codeBegin <= c && c <= map->codeEnd) {
            self->lastGlyphIndex = FindGlyphIndex__Q44nw4r2ut6detail11ResFontBaseCFPCQ34nw4r2ut11FontCodeMapUs_80217C44(self, map, c);
            return self->lastGlyphIndex;
        }
    }
    self->lastGlyphIndex = GLYPH_INDEX_NOT_FOUND;
    return self->lastGlyphIndex;
}
static inline u16 GetGlyphIndex(ResFontBase *self, u16 c) {
    u16 index = FindGlyphIndex(self, c);
    return index != GLYPH_INDEX_NOT_FOUND ? index : self->info->alterCharIndex;
}
static inline const CharWidths &GetCharWidthsFromIndex(const FontWidth *width, u16 index) {
    return width->widthTable[index - width->indexBegin];
}
static inline const CharWidths &GetCharWidthsFromIndex(const ResFontBase *self, u16 index) {
    for (const FontWidth *width = (const FontWidth *)self->info->widthMap; width != NULL; width = width->next) {
        if (width->indexBegin <= index && index <= width->indexEnd) {
            return GetCharWidthsFromIndex(width, index);
        }
    }
    return *(const CharWidths *)&self->info->defaultLeft;
}

struct Glyph;
extern "C" {
void GetGlyphFromIndex__Q44nw4r2ut6detail11ResFontBaseCFPQ34nw4r2ut5GlyphUs_80217D18(const ResFontBase *self, Glyph *glyph, u16 index);
}

extern "C" {
/* Finds the image of a character for drawing. A missing character gets the replacement character. */
void nw4r_ut_ResFontBase_GetGlyph(ResFontBase *self, Glyph *glyph, u16 c) {
    GetGlyphFromIndex__Q44nw4r2ut6detail11ResFontBaseCFPQ34nw4r2ut5GlyphUs_80217D18(self, glyph, GetGlyphIndex(self, c));
}
}

#pragma cplusplus reset
