/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CB9FC.c: update_controller__Q210homebutton10HomeButtonFi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CB9FC size 0x898 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The functions in front of this one come first in the file too: together they decide where the numbers lie. */
#include "801CB0B4.c"

namespace homebutton {

/* Hands the pointer and the buttons of one remote to the window system and carries out what the buttons do without a
 * pointer: HOME closes the menu or the settings, and in the settings plus and minus change the volume of the speakers. */
void HomeButton::update_controller(int id) {
    if (isActive()) {
        HBController *controller = mpController[id]->getController();
        f32 x = controller->x * 608.0f / 2.0f;
        f32 y = controller->y * 456.0f / 2.0f;

        if (mAdjustFlag) {
            x *= mpHBInfo->adjust.x;
            y *= mpHBInfo->adjust.y;
        }

        mpPaneManager->update(id, x, -y, controller->trig, controller->hold, controller->release, controller);

        if ((controller->trig & WPAD_BUTTON_HOME) && isActive()) {
            if (mSequence == SEQUENCE_SETTINGS) {
                /* back to the main window; the pointer is put on the lower bar, which plays its animation */
                mpPaneManager->update(id, 0.0f, -180.0f, 0, 0, 0, NULL);

                mpPairGroupAnmController[PAIR_HOME_BAR_PUSH]->start();

                mSelectAnmNum = PAIR_CLOSE_BAR_PUSH;
                mpPairGroupAnmController[mSelectAnmNum]->start();
                mpPairGroupAnmController[PAIR_SETTINGS_DOWN]->start();

                mState = 10;
                mSequence = SEQUENCE_MAIN;
                play_sound(SOUND_CLOSE_SETTINGS);
            } else if (mSequence == SEQUENCE_MAIN) {
                /* back to the game */
                if (mpPairGroupAnmController[PAIR_HOME_BAR_IN]->isPlaying()) {
                    mpPairGroupAnmController[PAIR_HOME_BAR_IN]->stop();
                }
                if (mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->isPlaying()) {
                    mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->stop();
                }

                mSelectBtnNum = 0;
                mSelectAnmNum = PAIR_HOME_BAR_PUSH;
                mpPairGroupAnmController[mSelectAnmNum]->start();

                mState = 14;
                play_sound(SOUND_RETURN_TO_GAME);
            }
        } else if (mSequence == SEQUENCE_SETTINGS && isActive()) {
            if (controller->trig & WPAD_BUTTON_MINUS) {
                if (mVolumeNum > 0) {
                    mVolumeNum--;

                    stopGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_YELLOW);
                    startGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_GREY);
                    startGroupAnimation(GROUP_VOLUME_DOWN_PUSH, ANIM_OPTION_BUTTON_PUSH);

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
                } else {
                    play_sound(SOUND_NOTHING_DONE);
                }
            } else if (controller->trig & WPAD_BUTTON_PLUS) {
                if (mVolumeNum < 10) {
                    stopGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_GREY);
                    startGroupAnimation(GROUP_VOLUME_0 + mVolumeNum, ANIM_VOLUME_YELLOW);

                    mVolumeNum++;

                    startGroupAnimation(GROUP_VOLUME_UP_PUSH, ANIM_OPTION_BUTTON_PUSH);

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
                } else {
                    play_sound(SOUND_NOTHING_DONE);
                }
            }
        }
    } else if (mSequence == SEQUENCE_SETTINGS && mState == 5 && !mpPairGroupAnmController[mSelectAnmNum]->isPlaying()) {
        /* any button ends the wait for new remotes */
        if (mpController[id]->getController()->trig != 0) {
            mMsgCount = iReConnectTime;
        }
    }
}

} // namespace homebutton
