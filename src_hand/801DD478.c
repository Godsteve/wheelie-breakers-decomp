#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

/* Returns the text encoding of the font, as stored in its information block. */
extern "C" int nw4hbm_ut_detail_ResFontBase_GetEncoding(const ResFontBase *self) {
    return self->info->encoding;
}

#pragma cplusplus reset
