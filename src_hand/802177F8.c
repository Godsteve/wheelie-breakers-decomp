#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the position of the base line inside a cell of the font image. */
extern "C" int nw4r_ut_ResFontBase_GetBaselinePos(const ResFontBase *self) {
    return self->info->glyph->baselinePos;
}

#pragma cplusplus reset
