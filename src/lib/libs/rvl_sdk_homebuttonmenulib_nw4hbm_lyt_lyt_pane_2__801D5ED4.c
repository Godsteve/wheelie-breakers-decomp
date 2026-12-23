/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2__801D5ED4.c: GetColorElement__Q36nw4hbm3lyt4PaneCFUl. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D5ED4 size 0x28 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Reads one colour value of the pane by its animation number. Number 16 is the transparency
 * of the whole pane, all smaller numbers are parts of the corner colours. */
u8 Pane::GetColorElement(u32 index) const {
    switch (index) {
    case ANIMTARGET_PANE_COLOR_ALPHA:
        return mAlpha;
    default:
        return GetVtxColorElement(index);
    }
}
