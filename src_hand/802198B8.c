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
