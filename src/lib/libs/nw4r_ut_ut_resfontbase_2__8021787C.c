/* lib/libs/nw4r_ut_ut_resfontbase_2__8021787C.c: nw4r_ut_ResFontBase_SetDefaultCharWidths. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021787C size 0x20 likely: vtable 802A370C, same slot order as the nw4hbm copy */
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

/* Sets the widths used for characters that have no entry of their own. */
extern "C" void nw4r_ut_ResFontBase_SetDefaultCharWidths(ResFontBase *self, const CharWidths &widths) {
    *(CharWidths *)&self->info->defaultLeft = widths;
}

#pragma cplusplus reset
