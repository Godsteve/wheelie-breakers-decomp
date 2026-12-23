/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CF3B4.c: setAdjustFlag__Q210homebutton10HomeButtonFi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CF3B4 size 0x124 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Turns the adjustment for wide screens on or off. With it the menu and the pointers are drawn with the scale the game
 * chose, without it in their normal size. */
void HomeButton::setAdjustFlag(int flag) {
    nw4hbm::math::VEC2 scale;

    mAdjustFlag = flag != 0;
    mDrawInfo.SetLocationAdjust(mAdjustFlag);

    if (mAdjustFlag) {
        scale = nw4hbm::math::VEC2(mpHBInfo->adjust.x, mpHBInfo->adjust.y);
        mpLayout->GetRootPane()->SetScale(scale);

        /* the game may draw the pointers itself */
        if (!mpHBInfo->cursor) {
            for (int i = 0; i < 4; i++) {
                mpCursorLayout[i]->GetRootPane()->SetScale(scale);
            }
        }
    } else {
        scale = nw4hbm::math::VEC2(1.0f, 1.0f);
        mpLayout->GetRootPane()->SetScale(scale);

        if (!mpHBInfo->cursor) {
            for (int i = 0; i < 4; i++) {
                mpCursorLayout[i]->GetRootPane()->SetScale(scale);
            }
        }
    }
}

} // namespace homebutton
