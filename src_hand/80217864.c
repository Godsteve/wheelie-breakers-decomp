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
