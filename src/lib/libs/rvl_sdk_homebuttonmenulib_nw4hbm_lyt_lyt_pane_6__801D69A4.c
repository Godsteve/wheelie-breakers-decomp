/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_6__801D69A4.c: GetVtxPos__Q36nw4hbm3lyt4PaneCFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_6.c, kept apart because its declarations differ from its neighbours'. */
/* 801D69A4 size 0x100 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Finds the upper left corner of the pane relative to its position. The base position
 * is a number from 0 to 8, counted row by row: 0 = top left, 4 = centre, 8 = bottom right. */
math::VEC2 Pane::GetVtxPos() const {
    math::VEC2 corner(0.0f, 0.0f);

    switch (mBasePosition % HORIZONTALPOSITION_MAX) {
    default:
    case HORIZONTALPOSITION_LEFT:
        corner.x = 0.0f;
        break;
    case HORIZONTALPOSITION_CENTER:
        corner.x = -mSize.width / 2.0f;
        break;
    case HORIZONTALPOSITION_RIGHT:
        corner.x = -mSize.width;
        break;
    }

    switch (mBasePosition / VERTICALPOSITION_MAX) {
    default:
    case VERTICALPOSITION_TOP:
        corner.y = 0.0f;
        break;
    case VERTICALPOSITION_CENTER:
        corner.y = -mSize.height / 2.0f;
        break;
    case VERTICALPOSITION_BOTTOM:
        corner.y = -mSize.height;
        break;
    }

    return corner;
}
