/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D22E4.c: GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout.c, kept apart because its declarations differ from its neighbours'. */
/* 801D22E4 size 0x6C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Returns the rectangle the layout covers. A centred layout has its origin in the middle of
 * the screen with y pointing up, so its top edge is positive and its bottom edge negative.
 * Otherwise the origin is the upper left corner and y points down. */
const ut::Rect Layout::GetLayoutRect() const {
    if (mOriginType == ORIGINTYPE_CENTER) {
        return ut::Rect(-mLayoutSize.width / 2.0f, mLayoutSize.height / 2.0f,
                        mLayoutSize.width / 2.0f, -mLayoutSize.height / 2.0f);
    } else {
        return ut::Rect(0.0f, 0.0f, mLayoutSize.width, mLayoutSize.height);
    }
}
