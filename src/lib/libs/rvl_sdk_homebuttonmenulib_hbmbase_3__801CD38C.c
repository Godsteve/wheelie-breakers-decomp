/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CD38C.c: startLeftEvent__Q210homebutton10HomeButtonFPCQ36nw4hbm3lyt4Pane. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CD38C size 0xAC0 likely: event type 2 */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* A pointer has left a button: the button goes back to its normal look when no other pointer rests on it. */
void HomeButton::startLeftEvent(const nw4hbm::lyt::Pane *pane) {
    int index;
    int number = getPaneNo(pane);

    if (mPaneCounter[number] > 0) {
        /* the lower bar and the window of the settings are one button with two areas */
        if (number == mButtonNum + TOUCH_OPTION_BAR || number == mButtonNum + TOUCH_SETTINGS) {
            mPaneCounter[mButtonNum + TOUCH_OPTION_BAR]--;
            mPaneCounter[mButtonNum + TOUCH_SETTINGS]--;
        } else {
            mPaneCounter[number]--;
        }
    }

    if (isActive() && number != -1 && mPaneCounter[number] == 0) {
        if (mSequence != SEQUENCE_MESSAGE && number < mButtonNum) {
            index = findAnimator(number, BUTTON_OUT);
            mpAnmController[index]->start();
        } else {
            switch (number - mButtonNum) {
            case TOUCH_HOME_BAR:
                if (mSequence == SEQUENCE_MAIN) {
                    if (isUpBarActive()) {
                        mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->start();
                        mBar0AnmRevHold = PAIR_HOME_BAR_OUT;
                        mBar0AnmRev = 0;
                    } else {
                        /* another animation is still running: calc() starts this one after it */
                        mBar0AnmRev = PAIR_HOME_BAR_OUT;
                    }
                }
                break;

            case TOUCH_OPTION_BAR:
            case TOUCH_SETTINGS:
                if (mSequence == SEQUENCE_MAIN) {
                    index = findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_OPTION_BAR_OUT);

                    if (isDownBarActive()) {
                        mpGroupAnmController[index]->start();
                        mBar1AnmRevHold = index;
                        mBar1AnmRev = 0;
                    } else {
                        mBar1AnmRev = index;
                    }
                } else if (mSequence == SEQUENCE_SETTINGS) {
                    index = findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_CLOSE_BAR_OUT);

                    if (isDownBarActive()) {
                        mpGroupAnmController[index]->start();
                        mBar1AnmRevHold = index;
                        mBar1AnmRev = 0;
                    } else {
                        mBar1AnmRev = index;
                    }
                }
                break;

            case TOUCH_VOLUME_DOWN:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VOLUME_DOWN_IN_OUT, ANIM_OPTION_BUTTON_OUT);
                }
                break;

            case TOUCH_VOLUME_UP:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VOLUME_UP_IN_OUT, ANIM_OPTION_BUTTON_OUT);
                }
                break;

            case TOUCH_VIBRATION_ON:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VIBRATION_ON_IN_OUT, ANIM_OPTION_BUTTON_OUT);
                }
                break;

            case TOUCH_VIBRATION_OFF:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VIBRATION_OFF_IN_OUT, ANIM_OPTION_BUTTON_OUT);
                }
                break;

            case TOUCH_RECONNECT:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_RECONNECT_IN_OUT, ANIM_OPTION_BUTTON_OUT);
                }
                break;

            case TOUCH_YES:
                if (mSequence == SEQUENCE_MESSAGE) {
                    startGroupAnimation(GROUP_YES_IN_OUT, ANIM_MESSAGE_BUTTON_OUT);
                }
                break;

            case TOUCH_NO:
                if (mSequence == SEQUENCE_MESSAGE) {
                    startGroupAnimation(GROUP_NO_IN_OUT, ANIM_MESSAGE_BUTTON_OUT);
                }
                break;
            }
        }
    }
}

} // namespace homebutton
