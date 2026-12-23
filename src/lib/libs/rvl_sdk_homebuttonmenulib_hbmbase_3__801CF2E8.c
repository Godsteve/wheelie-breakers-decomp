/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CF2E8.c: getPaneNo__Q210homebutton10HomeButtonFPCQ36nw4hbm3lyt4Pane. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CF2E8 size 0xB0 likely: compares pane names */
#include "wb/libs.h"

s32 strcmp(u8 *arg0, u8 *arg1);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Returns the number of the button a pane stands for: first the main buttons, then the areas of scFuncTouchPaneName.
 * Panes are found by their names; -1 means that the pane is no button. */
int HomeButton::getPaneNo(const nw4hbm::lyt::Pane *pane) {
    int buttonCount = mButtonNum;
    int number = -1;
    const char *name = pane->GetName();

    for (int i = 0; i < buttonCount; i++) {
        if (std::strcmp(name, scBtnName[i]) == 0) {
            number = i;
            break;
        }
    }

    for (int i = 0; i < TOUCH_COUNT; i++) {
        if (std::strcmp(name, scFuncTouchPaneName[i]) == 0) {
            number = i + buttonCount;
            break;
        }
    }

    return number;
}

} // namespace homebutton
