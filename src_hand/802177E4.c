#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the height of the part below the base line. */
extern "C" int nw4r_ut_ResFontBase_GetDescent(const ResFontBase *self) {
    return self->info->height - self->info->ascent;
}

#pragma cplusplus reset
