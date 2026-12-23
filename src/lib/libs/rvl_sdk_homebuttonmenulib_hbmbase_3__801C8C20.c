/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8C20.c: init_battery__Q210homebutton10HomeButtonFPC17HBMControllerData. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8C20 size 0x268 guess: shows per-controller pane animations */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

/* the pane of a pointer that moves */
#define scCursorPaneName lbl_8029E330
extern "C" const char *scCursorPaneName;

using namespace homebutton;

/* Hides the battery bars of all four players. */
inline void HideBatteryBars(HomeButton *menu) {
    for (int player = 0; player < 4; player++) {
        for (int bar = 0; bar < 4; bar++) {
            menu->mpLayout->GetRootPane()->FindPaneByName(scBatteryPaneName[player][bar], true)->SetVisible(false);
        }
    }
}

/* Shows which remotes are connected, and asks each of them for the charge of its battery. The answers come later;
   until then all bars of the battery display are hidden. */
extern "C" void init_battery__Q210homebutton10HomeButtonFPC17HBMControllerData(HomeButton *menu,
                                                                              const HBMControllerData *controllers) {
    for (int i = 0; i < 4; i++) {
        if (controllers->wiiCon[i].kpad != NULL) {
            if (!menu->mpHBInfo->cursor) {
                menu->mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetVisible(true);
            }
            menu->startGroupAnimation(i + GROUP_PLAYER_1, ANIM_BATTERY_WHITE);
            menu->mControllerFlag[i] = true;
            menu->getController(i)->getInfoAsync(&menu->mWpadInfo[i]);
        } else {
            if (!menu->mpHBInfo->cursor) {
                menu->mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetVisible(false);
            }
            menu->startGroupAnimation(i + GROUP_PLAYER_1, ANIM_BATTERY_GREY);
            menu->mControllerFlag[i] = false;
        }
    }

    HideBatteryBars(menu);
    menu->mGetPadInfoTime = 0;
}
