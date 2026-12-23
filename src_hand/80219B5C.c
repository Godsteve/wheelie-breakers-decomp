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
