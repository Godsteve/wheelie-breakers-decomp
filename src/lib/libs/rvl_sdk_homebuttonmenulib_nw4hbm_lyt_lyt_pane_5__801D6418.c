/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_5__801D6418.c: DrawSelf__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6418 size 0x7C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* The library function for the outline is listed under its nw4r name. */
extern "C" void DrawLine__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeQ34nw4r2ut5Color(
    const math::VEC2 &corner, const Size &size, ut::Color color);

/* A plain pane shows nothing, it only holds other panes together. In debug mode its outline
 * is drawn in green. The root pane has no parent and is left out: it covers the whole screen. */
void Pane::DrawSelf(const DrawInfo &drawInfo) {
    if (mpParent != NULL && drawInfo.IsDebugDrawMode()) {
        LoadMtx(drawInfo);
        DrawLine__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeQ34nw4r2ut5Color(
            GetVtxPos(), mSize, ut::Color(ut::Color::GREEN));
    }
}
