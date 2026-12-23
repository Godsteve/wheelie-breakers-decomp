/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CF088.c: reset_btn__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CF088 size 0x260 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Takes back the highlighting of every button that a pointer still rests on, and forgets the pointers.
 * The game clears the counters of the two bars crosswise: the upper bar resets the one of the lower bar and the other way
 * round. That looks like a mistake, but it is what the machine code does. */
void HomeButton::reset_btn() {
    for (int i = 0; i < mButtonNum; i++) {
        if (mPaneCounter[i] != 0) {
            int index = findAnimator(i, BUTTON_OUT);
            mpAnmController[index]->start();
            mPaneCounter[i] = 0;
        }
    }

    if (mPaneCounter[mButtonNum + TOUCH_HOME_BAR] != 0) {
        mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->start();
        mPaneCounter[mButtonNum + TOUCH_OPTION_BAR] = 0;
    }

    if (mPaneCounter[mButtonNum + TOUCH_OPTION_BAR] != 0) {
        /* the lower bar is called "close" while the settings are open */
        if (mSequence == SEQUENCE_SETTINGS) {
            if (mMsgCount == 0) {
                startGroupAnimation(GROUP_OPTION_BAR_OUT, ANIM_CLOSE_BAR_OUT);
                mPaneCounter[mButtonNum + TOUCH_HOME_BAR] = 0;
            }
        } else {
            startGroupAnimation(GROUP_OPTION_BAR_OUT, ANIM_OPTION_BAR_OUT);
            mPaneCounter[mButtonNum + TOUCH_HOME_BAR] = 0;
        }
    }
}

} // namespace homebutton
