/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CAB50.c: calc_battery__Q210homebutton10HomeButtonFi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CAB50 size 0x200 likely: shows four battery panes by info level */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Shows the charge of a remote: up to four bars, and the picture of the player turns red when only one is left. */
void HomeButton::calc_battery(int chan) {
    for (int i = 0; i < 4; i++) {
        if (i < mWpadInfo[chan].battery) {
            mpLayout->GetRootPane()->FindPaneByName(scBatteryPaneName[chan][i], true)->SetVisible(true);
        } else {
            mpLayout->GetRootPane()->FindPaneByName(scBatteryPaneName[chan][i], true)->SetVisible(false);
        }
    }

    if (mWpadInfo[chan].battery < 2) {
        startGroupAnimation(GROUP_PLAYER_1 + chan, ANIM_BATTERY_RED);
    } else {
        startGroupAnimation(GROUP_PLAYER_1 + chan, ANIM_BATTERY_WHITE);
    }

    /* the answer came: begin a new period until the next question */
    if (mGetPadInfoTime < 100) {
        mGetPadInfoTime = 0;
    }

    getController(chan)->clrBatteryFlag();
}

} // namespace homebutton
