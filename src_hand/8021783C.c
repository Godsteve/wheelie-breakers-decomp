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
