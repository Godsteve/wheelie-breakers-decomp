#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Stores the font file and the font information inside it. */
extern "C" void nw4r_ut_ResFontBase_SetResourceBuffer(ResFontBase *self, void *buffer, FontInformation *info) {
    self->resource = buffer;
    self->info = info;
}

#pragma cplusplus reset
