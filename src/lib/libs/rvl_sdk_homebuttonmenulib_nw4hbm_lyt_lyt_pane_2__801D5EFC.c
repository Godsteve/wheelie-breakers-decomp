/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2__801D5EFC.c: SetColorElement__Q36nw4hbm3lyt4PaneFUlUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D5EFC size 0x28 likely: 0x10 is alpha */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Changes one colour value of the pane by its animation number. Number 16 is the transparency
 * of the whole pane, all smaller numbers are parts of the corner colours. */
void Pane::SetColorElement(u32 index, u8 value) {
    switch (index) {
    case ANIMTARGET_PANE_COLOR_ALPHA:
        mAlpha = value;
        break;
    default:
        SetVtxColorElement(index, value);
        break;
    }
}
