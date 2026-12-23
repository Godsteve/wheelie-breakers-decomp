/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_drawinfo__801D1680.c: __ct__Q36nw4hbm3lyt8DrawInfoFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_drawinfo.c, kept apart because its declarations differ from its neighbours'. */
/* 801D1680 size 0x7C likely: identity view matrix, default scale */
#include "wb/libs.h"

s32 memset(s32 arg0);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_drawInfo.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* The table of virtual functions has a name of its own in the symbol list, so the constructor is written out. */
extern "C" void* nw4hbm_lyt_DrawInfo_vtable[];

/* Default drawing state: an empty view rectangle, no scaling, fully opaque, all options off
 * and an identity view matrix. */
extern "C" DrawInfo* __ct__Q36nw4hbm3lyt8DrawInfoFv(DrawInfo* self) {
    *reinterpret_cast<void***>(self) = nw4hbm_lyt_DrawInfo_vtable;

    self->mViewRect.left = 0.0f;
    self->mViewRect.top = 0.0f;
    self->mViewRect.right = 0.0f;
    self->mViewRect.bottom = 0.0f;
    self->mLocationAdjustScale.x = 1.0f;
    self->mLocationAdjustScale.y = 1.0f;
    self->mGlobalAlpha = 1.0f;

    std::memset(&self->mFlag, 0, sizeof(self->mFlag));
    math::MTX34Identity(&self->mViewMtx);
    return self;
}
