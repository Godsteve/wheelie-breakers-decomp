/* lib/libs/nw4r_ut_ut_textwriterbase_part2.c  0x802198B8-0x80219D64. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 802198B8 size 0x2A4 likely: returns right minus left of the string rect */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"

using namespace nw4r::ut;
typedef TextWriterBase<char> TextWriter;

static inline void CalcStringRect(const TextWriter *self, Rect *rect, const char *str, int length) {
    TextWriter clone(*self);         /* the measuring moves the cursor of its writer */
    clone.CalcStringRectImpl(rect, str, length);
}

/* Returns the width of a text without drawing it. length is the number of characters. */
extern "C" f32 nw4r_ut_TextWriterBase_CalcStringWidth(const TextWriter *self, const char *str, int length) {
    Rect rect;
    CalcStringRect(self, &rect, str, length);
    return rect.GetWidth();
}

#pragma cplusplus reset
#pragma pop

/* 80219B5C size 0x208 likely: object order, TagProcessor and CharWriter calls */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"

using namespace nw4r::ut;
typedef TextWriterBase<char> TextWriter;

extern "C" {
f32 nw4r_ut_TextWriterBase_PrintImpl(TextWriter *self, const char *str, int length, int unused);
}

/* Draws a text at the cursor and moves the cursor to its end. Returns the width of the text. */
extern "C" f32 nw4r_ut_TextWriterBase_Print(TextWriter *self, const char *str, int length) {
    TextWriter clone(*self);         /* printing changes the line position and the alignment */
    f32 width = nw4r_ut_TextWriterBase_PrintImpl(&clone, str, length, 0);

    self->SetCursor(clone.GetCursorX(), clone.GetCursorY());
    return width;
}

#pragma cplusplus reset
#pragma pop
