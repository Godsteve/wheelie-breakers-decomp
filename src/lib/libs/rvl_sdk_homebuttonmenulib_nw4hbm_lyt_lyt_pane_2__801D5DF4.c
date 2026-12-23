/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2__801D5DF4.c: GetPaneRect__Q36nw4hbm3lyt4PaneCFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D5DF4 size 0xD0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Returns the pane's rectangle in its own coordinates, before position, rotation and scale. */
const ut::Rect Pane::GetPaneRect(const DrawInfo &drawInfo) const {
    ut::Rect rect;
    math::VEC2 corner = GetVtxPos();

    rect.left = corner.x;
    rect.top = corner.y;
    rect.right = rect.left + mSize.width;
    rect.bottom = rect.top + mSize.height;

    /* sizes are stored with y pointing down; turn the rectangle over if the screen uses y up */
    if (drawInfo.IsYAxisUp()) {
        rect.top = -rect.top;
        rect.bottom = -rect.bottom;
    }

    return rect;
}
