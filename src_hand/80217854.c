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
