/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CB0B4.c: update__Q210homebutton10HomeButtonFPC17HBMControllerData. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CB0B4 size 0x948 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

u8 homebutton_Controller_getBatteryFlag(s32 *arg0);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The functions in front of this one come first in the file too: together they decide where the numbers lie. */
#include "801C8E88.c"
#include "801CAD50.c"

extern "C" s32 WPADProbe(s32 chan, u32 *type);

namespace homebutton {

/* Remotes with the Classic Controller point with the stick, so for them there is always a pointer. */
static const int CLASSIC = WPAD_DEV_CLASSIC;

/* Moves the picture of a pointer to the place on the screen its remote points at. */
inline void HomeButton::update_posController(int id) {
    HBController *controller = mpController[id]->getController();
    nw4hbm::ut::Rect screen = mpLayout->GetLayoutRect();
    f32 x = controller->x * screen.right;
    f32 y = controller->y * screen.bottom;
    nw4hbm::math::VEC2 position(x, y);

    mpCursorLayout[id]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetTranslate(position);
}

/* Runs once in every frame while the menu is open. For each of the four remotes it shows or hides the pointer, notices
 * that a remote came or went, turns the hand of the pointer the way the remote is held and hands the buttons on. */
void HomeButton::update(const HBMControllerData *controllers) {
    int i;

    mFader.calc();

    for (i = 0; i < 4; i++) {
        if (controllers->wiiCon[i].kpad != NULL) {
            if (controllers->wiiCon[i].kpad->wpad_err != WPAD_ERR_NO_CONTROLLER) {
                /* a new remote gets its pointer after a few frames, when its data is steady */
                if (mPadDrawTime[i] > (int)(5.0f / getInstance()->getHBMDataInfo()->frameDelta + 0.5f)) {
                    if (controllers->wiiCon[i].kpad->wpad_err == WPAD_ERR_OK ||
                        controllers->wiiCon[i].kpad->wpad_err == WPAD_ERR_CORRUPTED) {
                        bool pointerValid;

                        if (controllers->wiiCon[i].use_devtype != CLASSIC &&
                            controllers->wiiCon[i].kpad->dev_type != CLASSIC) {
                            if (controllers->wiiCon[i].kpad->dpd_valid_fg > 0) {
                                pointerValid = true;
                            } else {
                                pointerValid = false;
                            }
                        } else {
                            pointerValid = true;
                        }

                        mpController[i]->setKpad(&controllers->wiiCon[i], pointerValid);

                        if (!mpHBInfo->cursor) {
                            mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetVisible(true);
                        }
                    }
                } else {
                    mPadDrawTime[i]++;
                }

                /* the remote does not point at the screen */
                if (controllers->wiiCon[i].use_devtype != CLASSIC &&
                    controllers->wiiCon[i].kpad->dev_type != CLASSIC) {
                    if (controllers->wiiCon[i].kpad->dpd_valid_fg <= 0) {
                        u32 type;
                        s32 result = WPADProbe(i, &type);

                        if (controllers->wiiCon[i].kpad->wpad_err != WPAD_ERR_BUSY && result != WPAD_ERR_BUSY) {
                            mpController[i]->setInValidPos();
                        }
                    }
                }
            } else {
                mpController[i]->setInValidPos();

                if (!mpHBInfo->cursor) {
                    mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetVisible(false);
                }
            }

            if (!mControllerFlag[i]) {
                /* This remote is new: the menu plays a sound, the remote shakes for a moment and later plays a sound itself. */
                mConnectedCount = i;
                mControllerFlag[i] = true;
                getController(i)->getInfoAsync(&mWpadInfo[i]);

                startGroupAnimation(GROUP_PLAYER_1 + i, ANIM_BATTERY_WHITE);
                stopGroupAnimation(GROUP_PLAYER_1 + i, ANIM_BATTERY_WINK_GREY);
                startGroupAnimation(GROUP_PLAYER_1 + i, ANIM_BATTERY_WINK);

                play_sound(SOUND_CONNECTED + i);
                getController(i)->connect();
                getController(i)->startMotor();

                OSSetAlarmUserData(&mAlarm[i], getController(i));
                OSCancelAlarm(&mAlarm[i]);
                OSSetAlarm(&mAlarm[i], OSMillisecondsToTicks(300), &MotorCallback);

                setSpeakerAlarm(i, 400);
            }

            if (controllers->wiiCon[i].kpad->wpad_err == WPAD_ERR_OK ||
                controllers->wiiCon[i].kpad->wpad_err == WPAD_ERR_CORRUPTED) {
                nw4hbm::math::VEC3 rotation;

                if (controllers->wiiCon[i].use_devtype == CLASSIC &&
                    controllers->wiiCon[i].kpad->dev_type == CLASSIC) {
                    /* the stick has no direction in which it is held */
                    rotation = nw4hbm::math::VEC3(0.0f, 0.0f, 15.0f);
                } else {
                    Vec2 horizon = controllers->wiiCon[i].kpad->horizon;
                    f32 angle = nw4hbm::math::Atan2Deg(-horizon.y, horizon.x);

                    rotation = nw4hbm::math::VEC3(0.0f, 0.0f, angle);
                }

                if (!mpHBInfo->cursor) {
                    mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorRotPaneName, true)->SetRotate(rotation);
                    mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorSRotPaneName, true)->SetRotate(rotation);
                }

                if (mGetPadInfoTime > 100) {
                    getController(i)->getInfoAsync(&mWpadInfo[i]);
                }

                update_controller(i);

                if (!mpHBInfo->cursor) {
                    update_posController(i);
                }
            }

            if (homebutton_Controller_getBatteryFlag(getController(i))) {
                calc_battery(i);
            }
        } else {
            if (mControllerFlag[i]) {
                /* This remote is gone: grey picture, no charge, no pointer. */
                startGroupAnimation(GROUP_PLAYER_1 + i, ANIM_BATTERY_WHITE);
                startGroupAnimation(GROUP_PLAYER_1 + i, ANIM_BATTERY_WINK_GREY);

                for (int bar = 0; bar < 4; bar++) {
                    mpLayout->GetRootPane()->FindPaneByName(scBatteryPaneName[i][bar], true)->SetVisible(false);
                }

                if (!mpHBInfo->cursor) {
                    mpCursorLayout[i]->GetRootPane()->FindPaneByName(scCursorPaneName, true)->SetVisible(false);
                }

                mPadDrawTime[i] = 0;
                mControllerFlag[i] = false;

                mpController[i]->setInValidPos();
                mpController[i]->clrKpadButton();
                mpController[i]->disconnect();
            }

            reset_guiManager(i);
        }
    }

    if (mGetPadInfoTime > 100) {
        mGetPadInfoTime = 0;
    } else {
        mGetPadInfoTime++;
    }
}

} // namespace homebutton
