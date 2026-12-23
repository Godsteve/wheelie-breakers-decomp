/* lib/libs/nw4r_ut_ut_resfontbase_2_part2.c  0x80217954-0x80217960. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80217954 size 0xC likely: vtable 802A370C, same slot order as the nw4hbm copy */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Sets the distance between two lines of text. */
extern "C" void nw4r_ut_ResFontBase_SetLineFeed(ResFontBase *self, int linefeed) {
    self->info->linefeed = (s8)linefeed;
}

#pragma cplusplus reset
#pragma pop
