/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CDE4C.c: startTrigEvent__Q210homebutton10HomeButtonFPCQ36nw4hbm3lyt4Pane. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CDE4C size 0x123C likely: event type 0 with A button */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The functions in front of this one come first in the file too: together they decide where the numbers lie. */
#include "801C8AF0.c"

namespace homebutton {

/* The A button was pressed on a pane. Starts what the button stands for: the animation, the sound and the next step of
 * the menu, which calc() then carries on. */
void HomeButton::startTrigEvent(const nw4hbm::lyt::Pane *pane) {
    int number = getPaneNo(pane);

    if (isActive() && number != -1) {
        if (mSequence == SEQUENCE_MAIN && number < mButtonNum) {
            /* one of the main buttons: Wii Menu, reset and so on */
            mSelectBtnNum = number + 1;
            mSelectAnmNum = findAnimator(number + 4, BUTTON_PUSH);
            mpAnmController[mSelectAnmNum]->start();
            play_sound(SOUND_SELECT);

            if (mDialogFlag[number]) {
                /* ask first whether the player is sure */
                mState = 11;
                mSequence = SEQUENCE_MESSAGE;

                nw4hbm::lyt::Pane *textPane = mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[2], true);
                nw4hbm::lyt::TextBox *textBox = nw4hbm::ut::DynamicCast<nw4hbm::lyt::TextBox *>(textPane);
                u16 length;

                /* The text holds a question and a warning. Without the warning it ends at the question mark, which may
                 * also be a Japanese one; with it, it ends before the closing quotation mark. */
                if (mpHBInfo->messageFlag & (number + 1)) {
                    for (length = 0;; length++) {
                        if (mpText[mpHBInfo->region][number + 2][length] == 0xFF1F) {
                            break;
                        }
                        if (mpText[mpHBInfo->region][number + 2][length] == L'?') {
                            break;
                        }
                    }
                } else {
                    for (length = 0;; length++) {
                        if (mpText[mpHBInfo->region][number + 2][length + 1] == L'"') {
                            break;
                        }
                    }
                }

                textBox->SetString(mpText[mpHBInfo->region][number + 2], 0, ++length);
                mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[2], true)->SetVisible(true);
            } else {
                mState = 15;
            }
        } else {
            switch (number - mButtonNum) {
            case TOUCH_HOME_BAR:
                if (mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->isPlaying()) {
                    mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->stop();
                }
                if (mpPairGroupAnmController[PAIR_HOME_BAR_IN]->isPlaying()) {
                    mpPairGroupAnmController[PAIR_HOME_BAR_IN]->stop();
                }

                mSelectBtnNum = 0;
                mSelectAnmNum = PAIR_HOME_BAR_PUSH;
                mpPairGroupAnmController[mSelectAnmNum]->start();
                mState = 14;
                play_sound(SOUND_RETURN_TO_GAME);
                break;

            case TOUCH_OPTION_BAR:
            case TOUCH_SETTINGS:
                if (mSequence == SEQUENCE_SETTINGS) {
                    mpPairGroupAnmController[PAIR_HOME_BAR_PUSH]->start();
                    mpPairGroupAnmController[PAIR_SETTINGS_DOWN]->start();
                    mSelectAnmNum = PAIR_CLOSE_BAR_PUSH;
                    mpPairGroupAnmController[mSelectAnmNum]->start();

                    mState = 10;
                    mSequence = SEQUENCE_MAIN;
                    play_sound(SOUND_CLOSE_SETTINGS);
                } else if (mSequence == SEQUENCE_MAIN) {
                    mpPairGroupAnmController[PAIR_OPTION_BAR_PUSH]->start();
                    mSelectAnmNum = PAIR_SETTINGS_UP;
                    mpPairGroupAnmController[mSelectAnmNum]->start();
                    mState = 10;

                    for (int i = TOUCH_VOLUME_DOWN; i < TOUCH_RECONNECT + 1; i++) {
                        mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true)->SetVisible(true);
                    }

                    mSequence = SEQUENCE_SETTINGS;
                    play_sound(SOUND_SELECT);
                }
                break;

            case TOUCH_VOLUME_DOWN:
                if (mVolumeNum > 0) {
                    mVolumeNum--;

                    stopGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_YELLOW);
                    startGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_GREY);

                    if (mVolumeNum == 0) {
                        play_sound(SOUND_VOLUME_MINIMUM);

                        for (int i = 0; i < 4; i++) {
                            getController(i)->setSpeakerVol(mVolumeNum / 10.0f);
                            getController(i)->playSound(SPEAKER_SOUND_CONNECTED);
                        }
                    } else {
                        play_sound(SOUND_VOLUME_DOWN);

                        for (int i = 0; i < 4; i++) {
                            getController(i)->setSpeakerVol(mVolumeNum / 10.0f);
                            getController(i)->playSound(SPEAKER_SOUND_CONNECTED);
                        }
                    }

                    startGroupAnimation(GROUP_VOLUME_DOWN_PUSH, ANIM_OPTION_BUTTON_PUSH);
                } else {
                    play_sound(SOUND_NOTHING_DONE);
                }
                break;

            case TOUCH_VOLUME_UP:
                if (mVolumeNum < 10) {
                    stopGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_GREY);
                    startGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_YELLOW);

                    mVolumeNum++;

                    if (mVolumeNum == 10) {
                        play_sound(SOUND_VOLUME_MAXIMUM);

                        for (int i = 0; i < 4; i++) {
                            getController(i)->setSpeakerVol(mVolumeNum / 10.0f);
                            getController(i)->playSound(SPEAKER_SOUND_CONNECTED);
                        }
                    } else {
                        play_sound(SOUND_VOLUME_UP);

                        for (int i = 0; i < 4; i++) {
                            getController(i)->setSpeakerVol(mVolumeNum / 10.0f);
                            getController(i)->playSound(SPEAKER_SOUND_CONNECTED);
                        }
                    }

                    startGroupAnimation(GROUP_VOLUME_UP_PUSH, ANIM_OPTION_BUTTON_PUSH);
                } else {
                    play_sound(SOUND_NOTHING_DONE);
                }
                break;

            case TOUCH_VIBRATION_ON:
                if (!mVibFlag) {
                    mVibFlag = true;
                    WPADEnableMotor(mVibFlag);

                    startGroupAnimation(GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_YELLOW_PUSH);
                    mSelectAnmNum = findGroupAnimator(GROUP_VIBRATION_ON_CONTROL, ANIM_VIBRATION_WHITE_PUSH);
                    mpGroupAnmController[mSelectAnmNum]->start();
                    play_sound(SOUND_VIBRATION_ON);
                } else {
                    mSelectAnmNum = findGroupAnimator(GROUP_VIBRATION_ON_CONTROL, ANIM_VIBRATION_YELLOW);
                    mpGroupAnmController[mSelectAnmNum]->start();
                    play_sound(SOUND_NOTHING_DONE);
                }

                /* all remotes show what shaking feels like */
                for (int i = 0; i < 4; i++) {
                    getController(i)->startMotor();
                    mOnPaneVibFrame[i] = 0.0f;
                    mOnPaneVibWaitFrame[i] = 0.0f;
                }
                mState = 9;
                break;

            case TOUCH_VIBRATION_OFF:
                if (mVibFlag) {
                    mVibFlag = false;
                    WPADEnableMotor(mVibFlag);

                    startGroupAnimation(GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_WHITE_PUSH);
                    mSelectAnmNum = findGroupAnimator(GROUP_VIBRATION_ON_PUSH, ANIM_VIBRATION_YELLOW_PUSH);
                    mpGroupAnmController[mSelectAnmNum]->start();
                    play_sound(SOUND_VIBRATION_OFF);
                } else {
                    play_sound(SOUND_NOTHING_DONE);
                }
                mState = 9;
                break;

            case TOUCH_RECONNECT:
                mSelectAnmNum = findGroupAnimator(GROUP_RECONNECT_PUSH, ANIM_OPTION_BUTTON_PUSH);
                mpGroupAnmController[mSelectAnmNum]->start();
                mState = 3;
                mReassignedFlag = true;

                /* the remotes will be disconnected, so they have to rest */
                for (int i = 0; i < 4; i++) {
                    mOnPaneVibFrame[i] = 0.0f;
                    mOnPaneVibWaitFrame[i] = 0.0f;
                    getController(i)->stopMotor();
                    getController(i)->setEnableRumble(false);
                }
                mWaitStopMotorCount = 30 / getInstance()->getHBMDataInfo()->frameDelta;

                mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[0], true)->SetVisible(true);
                mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[1], true)->SetVisible(true);
                play_sound(SOUND_SELECT);
                play_sound(SOUND_START_CONNECTING);
                break;

            case TOUCH_YES:
                mSelectAnmNum = findGroupAnimator(GROUP_YES_PUSH, ANIM_MESSAGE_BUTTON_PUSH);
                mpGroupAnmController[mSelectAnmNum]->start();
                mState = 13;
                mSequence = SEQUENCE_MAIN;

                /* after a reset the screen fades to the colour the game has chosen, otherwise to black */
                if (mSelectBtnNum == 1) {
                    play_sound(SOUND_GO_TO_WII_MENU);
                    mFader.flag = false;
                } else if (mSelectBtnNum == 2) {
                    play_sound(SOUND_RESET_GAME);
                    mFader.flag = true;
                } else if (mSelectBtnNum == 4) {
                    play_sound(SOUND_RESET_GAME);
                    mFader.flag = false;
                }
                break;

            case TOUCH_NO:
                mSelectAnmNum = findGroupAnimator(GROUP_NO_PUSH, ANIM_MESSAGE_BUTTON_PUSH);
                mpGroupAnmController[mSelectAnmNum]->start();
                mState = 13;
                mSelectBtnNum = -1;
                mSequence = SEQUENCE_MAIN;
                play_sound(SOUND_CANCEL);
                break;
            }
        }
    }
}

} // namespace homebutton
