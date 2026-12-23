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
