/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_resfontbase.c  0x801DD478-0x801DD484. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801DD478 size 0xC likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop
