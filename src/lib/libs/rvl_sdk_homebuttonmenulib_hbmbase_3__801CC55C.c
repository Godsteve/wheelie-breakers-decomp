/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CC55C.c: startPointEvent__Q210homebutton10HomeButtonFPCQ36nw4hbm3lyt4PanePv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CC55C size 0xE30 likely: event type 1 */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The functions in front of this one come first in the file too: together they decide where the numbers lie. */
#include "801CB9FC.c"

namespace homebutton {

/* A pointer has come to a button: the button lights up, a soft sound plays and the remote shakes for a moment.
 * "data" is the remote of the pointer. */
void HomeButton::startPointEvent(const nw4hbm::lyt::Pane *pane, void *data) {
    int index;
    int number = getPaneNo(pane);
    HBController *controller = static_cast<HBController *>(data);
    bool newButton = false;

    /* nothing changes for a button that another pointer already rests on */
    if (isActive() && number != -1 && mPaneCounter[number] == 0) {
        if (mSequence != SEQUENCE_MESSAGE && number < mButtonNum) {
            index = findAnimator(number, BUTTON_IN);
            mpAnmController[index]->start();

            if (mSequence == SEQUENCE_MAIN) {
                setForcusSE();
                newButton = true;
            }
        } else {
            switch (number - mButtonNum) {
            case TOUCH_HOME_BAR:
                if (mSequence == SEQUENCE_MAIN) {
                    if (isUpBarActive()) {
                        mpPairGroupAnmController[PAIR_HOME_BAR_IN]->start();
                        mBar0AnmRevHold = PAIR_HOME_BAR_IN;
                        mBar0AnmRev = 0;
                        setForcusSE();
                        newButton = true;
                    } else {
                        /* another animation is still running: calc() starts this one after it */
                        mBar0AnmRev = PAIR_HOME_BAR_IN;
                    }
                }
                break;

            case TOUCH_OPTION_BAR:
            case TOUCH_SETTINGS:
                if (mSequence == SEQUENCE_MAIN) {
                    index = findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_OPTION_BAR_IN);

                    if (isDownBarActive()) {
                        mpGroupAnmController[index]->start();
                        mBar1AnmRevHold = index;
                        mBar1AnmRev = 0;
                        setForcusSE();
                        newButton = true;
                    } else {
                        mBar1AnmRev = index;
                    }
                } else if (mSequence == SEQUENCE_SETTINGS) {
                    index = findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_CLOSE_BAR_IN);

                    if (isDownBarActive()) {
                        mpGroupAnmController[index]->start();
                        mBar1AnmRevHold = index;
                        mBar1AnmRev = 0;
                        setForcusSE();
                        newButton = true;
                    } else {
                        mBar1AnmRev = index;
                    }
                }
                break;

            case TOUCH_VOLUME_DOWN:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VOLUME_DOWN_IN_OUT, ANIM_OPTION_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_VOLUME_UP:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VOLUME_UP_IN_OUT, ANIM_OPTION_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_VIBRATION_ON:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VIBRATION_ON_IN_OUT, ANIM_OPTION_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_VIBRATION_OFF:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_VIBRATION_OFF_IN_OUT, ANIM_OPTION_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_RECONNECT:
                if (mSequence == SEQUENCE_SETTINGS) {
                    startGroupAnimation(GROUP_RECONNECT_IN_OUT, ANIM_OPTION_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_YES:
                if (mSequence == SEQUENCE_MESSAGE) {
                    startGroupAnimation(GROUP_YES_IN_OUT, ANIM_MESSAGE_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;

            case TOUCH_NO:
                if (mSequence == SEQUENCE_MESSAGE) {
                    startGroupAnimation(GROUP_NO_IN_OUT, ANIM_MESSAGE_BUTTON_IN);
                    setForcusSE();
                    newButton = true;
                }
                break;
            }
        }
    }

    /* the lower bar and the window of the settings are one button with two areas */
    if (number == mButtonNum + TOUCH_OPTION_BAR || number == mButtonNum + TOUCH_SETTINGS) {
        mPaneCounter[mButtonNum + TOUCH_OPTION_BAR]++;
        mPaneCounter[mButtonNum + TOUCH_SETTINGS]++;
    } else {
        mPaneCounter[number]++;
    }

    if (newButton && controller != NULL) {
        if (!getController(controller->chan)->isRumbling() && mOnPaneVibWaitFrame[controller->chan] <= 0.0f) {
            mOnPaneVibFrame[controller->chan] = 3.0f;
            getController(controller->chan)->startMotor();
        }
    }
}

} // namespace homebutton
