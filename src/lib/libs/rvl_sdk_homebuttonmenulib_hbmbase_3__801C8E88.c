/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8E88.c: calc__Q210homebutton10HomeButtonFPC17HBMControllerData. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8E88 size 0x1CC8 likely: main state machine */
#include "wb/libs.h"

s32 WPADProbe(s32 arg0, s32 *arg1);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The functions in front of this one come first in the file too: together they decide where the numbers lie. */
#include "801C8AF0.c"

extern "C" {
void do_calc__Q210homebutton18GroupAnmControllerFv(GroupAnmController *controller);
bool isPlayingSoundId__Q210homebutton10ControllerCFi(const Controller *controller, int id);
void clearCallback__Q210homebutton10ControllerFv(Controller *controller);
void ClearPcm__Q210homebutton9RemoteSpkFv(void *speaker);
void Stop__Q210homebutton9RemoteSpkFv(void *speaker);
void init_battery__Q210homebutton10HomeButtonFPC17HBMControllerData(HomeButton *menu,
                                                                    const HBMControllerData *controllers);

BOOL WPADStartSimpleSync(void);
BOOL WPADIsMotorEnabled(void);
BOOL WPADStopSimpleSync(void);
void AXFXReverbHiShutdown(Reverb *reverb);
void VISetBlack(BOOL black);
void VIFlush(void);
}

namespace homebutton {
void SimpleSyncCallback(s32 result, s32 num);
void StopAllSeq();
void SetVolumeAllSeq(f32 volume);
}

/* the states that hbm_home_button.h does not name; the menu waits in most of them for the end of an animation */
enum {
    STATE_DISCONNECT_REMOTES = 3,
    STATE_WAIT_DISCONNECTED,
    STATE_CONNECTING,
    STATE_ALL_CONNECTED,
    STATE_END_CONNECTING,
    STATE_WINDOW_CLOSES,
    STATE_VIBRATION_TEST,
    STATE_SETTINGS_MOVE,
    STATE_BUTTON_PUSHED,
    STATE_MESSAGE_OPENS,
    STATE_MESSAGE_ANSWERED,
    STATE_BACK_TO_GAME,
    STATE_BLACK_OUT,
    STATE_MENU_CLOSES,
    STATE_CLEAN_UP,
    STATE_CLOSED
};

#define MESSAGE_CONNECT_1 0                         /* texts of scFuncTextPaneName */
#define MESSAGE_CONNECT_2 1
#define MESSAGE_QUESTION 2

#define LAST_CONNECT_SOUND (SPEAKER_SOUND_CONNECTED + 4)
#define ANIMATION_LOOP 2
#define FULL_VOLUME_F 32768.0f

#define PAUSE_BETWEEN_VIBRATIONS 9.0f               /* frames */
#define LONGEST_WAIT_FOR_DISCONNECT 180.0f          /* frames */

/* a remote with the member that hbm_home_button.h leaves out */
struct RumblingController {
    /* 0x00 */ u8 otherMembers[0x44];
    /* 0x44 */ bool rumbleEnabled;
};

/* ---------- parts of calc ---------- */

/* Makes a pane of the menu invisible, together with everything inside it. */
inline void HidePane(HomeButton *menu, const char *name) {
    menu->mpLayout->GetRootPane()->FindPaneByName(name, true)->SetVisible(false);
}

/* Makes a pane of the menu visible again. */
inline void ShowPane(HomeButton *menu, const char *name) {
    menu->mpLayout->GetRootPane()->FindPaneByName(name, true)->SetVisible(true);
}

/* Shows on the settings window whether the remotes may vibrate: the button that applies is yellow. */
inline void InitVibration(HomeButton *menu) {
    menu->mVibFlag = WPADIsMotorEnabled();

    if (menu->mVibFlag) {
        menu->startGroupAnimation(GROUP_VIBRATION_ON_PUSH, ANIM_VIBRATION_WHITE_PUSH);
        menu->startGroupAnimation(GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_YELLOW_PUSH);
    } else {
        menu->startGroupAnimation(GROUP_VIBRATION_ON_PUSH, ANIM_VIBRATION_YELLOW_PUSH);
        menu->startGroupAnimation(GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_WHITE_PUSH);
    }
}

/* Hides the battery bars of all four players. */
inline void HideBatteryBars(HomeButton *menu) {
    for (int player = 0; player < 4; player++) {
        for (int bar = 0; bar < 4; bar++) {
            HidePane(menu, scBatteryPaneName[player][bar]);
        }
    }
}

/* Takes the highlight from all buttons of the settings window. */
inline void ResetSettingsButtons(HomeButton *menu) {
    for (int i = 0; i < GROUP_RECONNECT_IN_OUT - GROUP_VOLUME_DOWN_IN_OUT + 1; i++) {
        menu->startGroupAnimation(i + GROUP_VOLUME_DOWN_IN_OUT, ANIM_OPTION_BUTTON_OUT);
    }
}

/* Takes the highlight from "yes" and "no". */
inline void ResetMessageButtons(HomeButton *menu) {
    menu->startGroupAnimation(GROUP_YES_IN_OUT, ANIM_MESSAGE_BUTTON_OUT);
    menu->startGroupAnimation(GROUP_NO_IN_OUT, ANIM_MESSAGE_BUTTON_OUT);
}

/* Sets the volume of the sounds of the menu while the picture fades out. After "back to the game" the game goes
   on with its own sounds, so they are left alone. */
inline void FadeOutSound(HomeButton *menu, f32 volume) {
    if (menu->mSelectBtnNum != BUTTON_HOME) {
        if (menu->mEndInitSoundFlag) {
            AXSetAuxAReturnVolume(volume * FULL_VOLUME_F);
        }
        SetVolumeAllSeq(volume);
    }
}

/* Sets the speaker volume of the remotes to the given number of bars on the settings window. */
inline void SetVolume(int bars) {
    WPADSetSpeakerVolume((f32)SPEAKER_MAXIMUM / VOLUME_BARS * bars);
}

/* Starts the animation that takes the menu from the screen. The game learns how long that lasts. */
inline void StartClosing(HomeButton *menu) {
    HidePane(menu, scFuncTextPaneName[MESSAGE_QUESTION]);

    if (menu->mpHBInfo->backFlag) {
        menu->mSelectAnmNum = menu->findGroupAnimator(GROUP_MENU_BACK_FINISH, ANIM_MENU_FINISH);
    } else {
        menu->mSelectAnmNum = menu->findGroupAnimator(GROUP_MENU_FINISH, ANIM_MENU_FINISH);
    }
    menu->mpGroupAnmController[menu->mSelectAnmNum]->start();
    menu->mState = STATE_MENU_CLOSES;
    menu->mFadeOutSeTime = menu->mpGroupAnmController[menu->mSelectAnmNum]->mMaxFrame;

    if (menu->mpHBInfo->sound_callback != NULL) {
        menu->mpHBInfo->sound_callback(SOUND_EVENT_GO_TO_WII_MENU, menu->mFadeOutSeTime);
    }
}

inline f32 GetLastFrame(const GroupAnmController *animation) {
    return animation->mMaxFrame;
}
inline f32 GetFrame(const GroupAnmController *animation) {
    return animation->mFrame;
}

/* The fader can run in both directions; it is done at the end of the direction it runs in. */
inline bool IsFaderDone(const BlackFader *fader) {
    if (fader->state_ == BlackFader::STATE_FORWARD && fader->frame_ == fader->maxFrame_) {
        return true;
    }
    if (fader->state_ == BlackFader::STATE_BACKWARD && fader->frame_ == 0) {
        return true;
    }
    return false;
}

/* Tells whether the upper bar can start a new animation. */
inline bool IsUpperBarFree(const HomeButton *menu) {
    bool isFree = true;

    if (!menu->isActive() || menu->mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->isPlaying() ||
        menu->mpPairGroupAnmController[PAIR_HOME_BAR_IN]->isPlaying()) {
        isFree = false;
    }
    return isFree;
}

/* The same for the lower bar. It has two pairs of animations, for the closed and for the open settings. */
inline bool IsLowerBarFree(HomeButton *menu) {
    bool isFree = true;
    int in = menu->findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_OPTION_BAR_IN);
    int out = menu->findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_OPTION_BAR_OUT);
    int closeIn = menu->findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_CLOSE_BAR_IN);
    int closeOut = menu->findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_CLOSE_BAR_OUT);

    if (!menu->isActive() || menu->mpGroupAnmController[in]->isPlaying() ||
        menu->mpGroupAnmController[out]->isPlaying() || menu->mpGroupAnmController[closeIn]->isPlaying() ||
        menu->mpGroupAnmController[closeOut]->isPlaying()) {
        isFree = false;
    }
    return isFree;
}

/* Moves the menu one frame on. The main part is a chain of steps: each waits until the animation of the step before
   is over, then it starts the next one. At first the animations and the vibration of the remotes are moved on; at
   the end the input of the remotes is read and the panes are put to their new places.
   controllers is NULL for the call from init, which only prepares the first picture. */
extern "C" void calc__Q210homebutton10HomeButtonFPC17HBMControllerData(HomeButton *menu,
                                                                       const HBMControllerData *controllers) {
    int i;

    menu->mpPaneManager->calc();
    for (i = 0; i < menu->mAnmNum; i++) {
        do_calc__Q210homebutton18GroupAnmControllerFv(menu->mpAnmController[i]);
    }
    for (i = 0; i < PAIR_COUNT; i++) {
        do_calc__Q210homebutton18GroupAnmControllerFv(menu->mpPairGroupAnmController[i]);
    }
    for (i = 0; i < GROUP_ANIMATOR_COUNT; i++) {
        do_calc__Q210homebutton18GroupAnmControllerFv(menu->mpGroupAnmController[i]);
    }

    /* A remote vibrates shortly when its pointer comes to a button, then it has to rest for a while. */
    for (i = 0; i < 4; i++) {
        if (menu->mOnPaneVibFrame[i] > 0.0f) {
            if (!menu->mControllerFlag[i] || !menu->getController(i)->mHBController.rumble) {
                menu->mOnPaneVibFrame[i] = 0.0f;
                menu->mOnPaneVibWaitFrame[i] = 0.0f;
                if (menu->getController(i)->mHBController.rumble) {
                    menu->getController(i)->stopMotor();
                }
            } else {
                menu->mOnPaneVibFrame[i] -= menu->mpHBInfo->frameDelta;
                if (menu->mOnPaneVibFrame[i] <= 0.0f || menu->mState == STATE_CLEAN_UP) {
                    menu->getController(i)->stopMotor();
                    menu->mOnPaneVibFrame[i] = 0.0f;
                    menu->mOnPaneVibWaitFrame[i] = PAUSE_BETWEEN_VIBRATIONS;
                }
            }
        } else if (menu->mOnPaneVibWaitFrame[i] > 0.0f) {
            menu->mOnPaneVibWaitFrame[i] -= menu->mpHBInfo->frameDelta;
            if (menu->mOnPaneVibWaitFrame[i] <= 0.0f) {
                menu->mOnPaneVibWaitFrame[i] = 0.0f;
            }
        }
    }

    switch (menu->mState) {
    case STATE_START:
        /* there is one picture for the background of the game and one for a background of the menu's own */
        if (menu->mpHBInfo->backFlag) {
            menu->mSelectAnmNum = menu->findGroupAnimator(GROUP_MENU_BACK_START, ANIM_MENU_START);
            HidePane(menu, "back_00");
            ShowPane(menu, "back_02");
        } else {
            menu->mSelectAnmNum = menu->findGroupAnimator(GROUP_MENU_START, ANIM_MENU_START);
            ShowPane(menu, "back_00");
            HidePane(menu, "back_02");
        }
        menu->mpGroupAnmController[menu->mSelectAnmNum]->start();
        if (controllers != NULL) {
            menu->mState = STATE_OPENING;
            init_battery__Q210homebutton10HomeButtonFPC17HBMControllerData(menu, controllers);
        }
        break;

    case STATE_OPENING:
        if (!menu->mpGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            init_volume__Q210homebutton10HomeButtonFv(menu);
            InitVibration(menu);
            init_sound__Q210homebutton10HomeButtonFv(menu);
            menu->play_sound(SOUND_OPEN_MENU);
            menu->mState = STATE_ACTIVE;
        }
        break;

    case STATE_ACTIVE:
        break;

    case STATE_DISCONNECT_REMOTES:
        if (!menu->mpGroupAnmController[menu->mSelectAnmNum]->isPlaying() && menu->mSelectAnmNum != PAIR_LINK_MESSAGE_IN) {
            HideBatteryBars(menu);
            menu->mSelectAnmNum = PAIR_LINK_MESSAGE_IN;
            menu->mpPairGroupAnmController[menu->mSelectAnmNum]->start();
        }
        /* the remotes get some time to end their vibration first */
        if (--menu->mWaitStopMotorCount <= 0) {
            for (i = 0; i < 4; i++) {
                WPADDisconnect(i);
            }
            menu->mState = STATE_WAIT_DISCONNECTED;
            menu->mDisConnectCount = LONGEST_WAIT_FOR_DISCONNECT / HomeButton::getInstance()->getHBMDataInfo()->frameDelta;
        }
        break;

    case STATE_WAIT_DISCONNECTED:
        if (menu->mpGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        if (menu->mDisConnectCount > 0) {
            for (i = 0; i < 4; i++) {
                u32 type;

                if (WPADProbe(i, &type) != WPAD_ERR_NO_CONTROLLER) {
                    break;
                }
            }
            if (i < 4) {
                menu->mDisConnectCount--;           /* one is still there */
                break;
            }
            menu->mDisConnectCount = 0;
        }

        /* all are gone or the wait is over: now the players may connect their remotes in the order they like */
        menu->mState = STATE_CONNECTING;
        menu->mMsgCount = 0;
        menu->mSoundRetryCnt = 0;
        menu->mSimpleSyncCallback = WPADSetSimpleSyncCallback(SimpleSyncCallback);
        menu->mEndSimpleSyncFlag = false;
        menu->mFourthConnected = false;
        for (i = 0; i < 4; i++) {
            ((RumblingController *)menu->getController(i))->rumbleEnabled = true;
        }
        menu->mSimpleSyncFlag = WPADStartSimpleSync();
        if (!menu->mSimpleSyncFlag) {
            menu->setSimpleSyncAlarm(SYNC_START);
        }
        break;

    case STATE_CONNECTING:
    case STATE_ALL_CONNECTED:
        if (!menu->mSimpleSyncFlag || menu->mpPairGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        if (menu->mMsgCount == 0) {
            ResetSettingsButtons(menu);
            menu->reset_btn();
            menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->mAnmType = ANIMATION_LOOP;
            menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->start();
        }

        for (i = 0; i < 4; i++) {
            if (!menu->mControllerFlag[i]) {
                break;
            }
        }
        if (i >= 4) {
            menu->mFourthConnected = true;
        }

        if (menu->mFourthConnected) {
            if (menu->mState != STATE_ALL_CONNECTED) {
                /* wait until the last remote has begun to play its sound or cannot play one, but not forever */
                if (!menu->getController(menu->mConnectedCount)->isPlayReady() ||
                    isPlayingSoundId__Q210homebutton10ControllerCFi(menu->getController(menu->mConnectedCount),
                                                                    LAST_CONNECT_SOUND)) {
                    menu->mState = STATE_ALL_CONNECTED;
                    menu->mMsgCount = menu->iReConnectTime2;
                }
                if (++menu->mSoundRetryCnt > menu->iReConnectTime2) {
                    menu->mState = STATE_ALL_CONNECTED;
                    menu->mMsgCount = menu->iReConnectTime2;
                }
            } else if (++menu->mMsgCount > menu->iReConnectTime) {
                menu->mState = STATE_END_CONNECTING;
                if (!WPADStopSimpleSync()) {
                    menu->setSimpleSyncAlarm(SYNC_STOP);
                }
                menu->mEndSimpleSyncFlag = true;
            }
        } else if (++menu->mMsgCount > menu->iReConnectTime) {
            menu->mState = STATE_END_CONNECTING;
            if (!WPADStopSimpleSync()) {
                menu->setSimpleSyncAlarm(SYNC_STOP);
            }
            menu->mEndSimpleSyncFlag = true;
        }
        break;

    case STATE_END_CONNECTING:
        if (!menu->mEndSimpleSyncFlag) {
            break;
        }
        WPADSetSimpleSyncCallback(menu->mSimpleSyncCallback);
        ClearPcm__Q210homebutton9RemoteSpkFv(menu->mpRemoteSpk);
        ReleasePointers(menu);
        menu->mSelectAnmNum = PAIR_LINK_MESSAGE_OUT;
        menu->mpPairGroupAnmController[menu->mSelectAnmNum]->start();
        menu->mState = STATE_WINDOW_CLOSES;
        menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->mAnmType = ANIMATION_ONCE;
        menu->play_sound(SOUND_END_CONNECTING);
        break;

    case STATE_WINDOW_CLOSES:
        if (menu->mpPairGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        if (menu->mSelectAnmNum == PAIR_MESSAGE_RETURN) {
            ResetMessageButtons(menu);
            HidePane(menu, scFuncTextPaneName[MESSAGE_QUESTION]);
        } else if (menu->mSelectAnmNum == PAIR_LINK_MESSAGE_OUT) {
            HidePane(menu, scFuncTextPaneName[MESSAGE_CONNECT_1]);
            HidePane(menu, scFuncTextPaneName[MESSAGE_CONNECT_2]);
        }
        menu->mState = STATE_ACTIVE;
        break;

    case STATE_VIBRATION_TEST:
        if (menu->mpGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        if (menu->mVibFlag) {
            for (i = 0; i < 4; i++) {
                menu->getController(i)->stopMotor();
            }
        }
        menu->mState = STATE_ACTIVE;
        break;

    case STATE_SETTINGS_MOVE:
        if (menu->mpPairGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        menu->mBar0AnmRev = 0;
        menu->mBar1AnmRev = 0;
        menu->mBar0AnmRevHold = 0;
        menu->mBar1AnmRevHold = 0;
        if (menu->mSequence != SEQUENCE_SETTINGS) {
            for (i = TOUCH_VOLUME_DOWN; i < TOUCH_RECONNECT + 1; i++) {
                HidePane(menu, HomeButton::scFuncTouchPaneName[i]);
            }
            menu->mState = STATE_ACTIVE;
        } else if (menu->mSequence == SEQUENCE_SETTINGS) {
            menu->mSelectAnmNum = PAIR_SETTINGS_WINDOW_OPEN;
            menu->mpPairGroupAnmController[menu->mSelectAnmNum]->start();
            menu->mSelectAnmNum = PAIR_OPTION_BAR_PUSH;
            menu->play_sound(SOUND_OPEN_SETTINGS);
            menu->mState = STATE_WINDOW_CLOSES;
        }
        menu->updateTrigPane();
        break;

    case STATE_BUTTON_PUSHED:
        if (menu->mpAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        menu->mSelectAnmNum = PAIR_MESSAGE_IN;
        menu->mpPairGroupAnmController[menu->mSelectAnmNum]->start();
        menu->mState = STATE_MESSAGE_OPENS;
        break;

    case STATE_MESSAGE_OPENS:
        if (menu->mpPairGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        menu->updateTrigPane();
        menu->reset_btn();
        menu->mState = STATE_ACTIVE;
        break;

    case STATE_MESSAGE_ANSWERED:
        if (menu->mpGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        if (menu->mSelectBtnNum >= 0) {
            /* "yes": the picture fades out, to black or to the colour that the fader was given */
            menu->mFader.start();
            menu->mState = STATE_FADE_OUT;
            menu->mFadeOutSeTime = menu->mFader.getMaxFrame();
            if (menu->mSelectBtnNum != BUTTON_HOME && menu->mpHBInfo->sound_callback != NULL) {
                menu->mpHBInfo->sound_callback(SOUND_EVENT_FADE_OUT, menu->mFadeOutSeTime);
            }
        } else {
            /* "no": back to the main window */
            menu->updateTrigPane();
            menu->mSelectAnmNum = PAIR_MESSAGE_RETURN;
            menu->mpPairGroupAnmController[menu->mSelectAnmNum]->start();
            menu->mState = STATE_WINDOW_CLOSES;
        }
        ReleasePointers(menu);
        break;

    case STATE_BACK_TO_GAME:
        if (menu->mpPairGroupAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        StartClosing(menu);
        break;

    case STATE_BLACK_OUT:
        if (menu->mpAnmController[menu->mSelectAnmNum]->isPlaying()) {
            break;
        }
        menu->mFader.start();
        menu->mStartBlackOutFlag = true;
        menu->mState = STATE_FADE_OUT;
        menu->mFadeOutSeTime = menu->mFader.getMaxFrame();
        if (menu->mSelectBtnNum != BUTTON_HOME && menu->mpHBInfo->sound_callback != NULL) {
            menu->mpHBInfo->sound_callback(SOUND_EVENT_FADE_OUT, menu->mFadeOutSeTime);
        }
        break;

    case STATE_MENU_CLOSES: {
        GroupAnmController *animation;

        /* always true, there are only three windows */
        if (menu->mSequence <= SEQUENCE_MESSAGE) {
            animation = menu->mpGroupAnmController[menu->mSelectAnmNum];
        }
        if (!animation->isPlaying()) {
            menu->mState = STATE_CLEAN_UP;
            FadeOutSound(menu, 0.0f);
        } else {
            f32 framesLeft = GetLastFrame(animation) - GetFrame(animation);
            FadeOutSound(menu, framesLeft / menu->mFadeOutSeTime);
        }
        break;
    }

    case STATE_CLEAN_UP:
        menu->mState = STATE_CLOSED;

        /* the game gets its sound hardware back */
        if (menu->mSelectBtnNum != BUTTON_HOME) {
            StopAllSeq();
            if (menu->mEndInitSoundFlag) {
                HomeButtonReverb *work = (HomeButtonReverb *)menu;

                AXFXReverbHiShutdown(&work->reverb);
                AXRegisterAuxACallback((void (*)(void *, void *))work->oldCallback, work->oldContext);
                AXFXSetHooks((void *(*)(u32))work->oldAlloc, (void (*)(void *))work->oldFree);
                AXSetAuxAReturnVolume(menu->mAppVolume[0]);
                AXSetAuxBReturnVolume(menu->mAppVolume[1]);
                AXSetAuxCReturnVolume(menu->mAppVolume[2]);
            }
        }

        SetVolume(menu->mVolumeNum);
        WPADSaveConfig(NULL);
        ClearPcm__Q210homebutton9RemoteSpkFv(menu->mpRemoteSpk);
        Stop__Q210homebutton9RemoteSpkFv(menu->mpRemoteSpk);
        for (i = 0; i < 4; i++) {
            menu->mpController[i]->stopMotor();
            clearCallback__Q210homebutton10ControllerFv(menu->mpController[i]);
        }
        if (menu->mSelectBtnNum != BUTTON_HOME && menu->mpHBInfo->sound_callback != NULL) {
            menu->mpHBInfo->sound_callback(SOUND_EVENT_STOP, 0);
        }

        for (i = 0; i < 4; i++) {
            menu->mpGroupAnmController[menu->findGroupAnimator(i + GROUP_PLAYER_1, ANIM_BATTERY_WHITE)]->stop();
            menu->mpGroupAnmController[menu->findGroupAnimator(i + GROUP_PLAYER_1, ANIM_BATTERY_WINK_GREY)]->stop();
            menu->mpGroupAnmController[menu->findGroupAnimator(i + GROUP_PLAYER_1, ANIM_BATTERY_WINK)]->stop();
        }
        menu->mInitFlag = false;
        break;

    case STATE_CLOSED:
        menu->mState = STATE_ACTIVE;
        break;

    case STATE_FADE_OUT:
        /* The menu can be ended before it was open; then the steps of the opening are made up for here. */
        if (menu->mForceSttInitProcFlag) {
            init_battery__Q210homebutton10HomeButtonFPC17HBMControllerData(menu, controllers);
            menu->mForceSttInitProcFlag = false;
        }
        if (menu->mForceSttFadeInProcFlag) {
            init_volume__Q210homebutton10HomeButtonFv(menu);
            InitVibration(menu);
            menu->mForceSttFadeInProcFlag = false;
        }

        if (IsFaderDone(&menu->mFader)) {
            if (menu->mForceStopSyncFlag) {
                if (!menu->mEndSimpleSyncFlag) {
                    break;
                }
                WPADSetSimpleSyncCallback(menu->mSimpleSyncCallback);
                menu->mForceStopSyncFlag = false;
            }
            if (menu->mForceEndMsgAnmFlag) {
                menu->mpPairGroupAnmController[PAIR_LINK_MESSAGE_IN]->initFrame();
                menu->mpPairGroupAnmController[PAIR_LINK_MESSAGE_IN]->stop();
                HidePane(menu, scFuncTextPaneName[MESSAGE_CONNECT_1]);
                HidePane(menu, scFuncTextPaneName[MESSAGE_CONNECT_2]);
                if (menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->isPlaying()) {
                    menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->initFrame();
                    menu->mpPairGroupAnmController[PAIR_REMOTE_BUTTONS]->stop();
                }
            }
            menu->mState = STATE_CLEAN_UP;
            VISetBlack(menu->mScreenIsBlack || !menu->mFader.flag);
            VIFlush();
            FadeOutSound(menu, 0.0f);
        } else {
            f32 framesLeft = menu->mFader.getMaxFrame() - menu->mFader.frame_;
            FadeOutSound(menu, framesLeft / menu->mFadeOutSeTime);
        }
        break;
    }

    /* the bars at the top and at the bottom follow the pointer as soon as they are free */
    if (menu->mBar0AnmRev && IsUpperBarFree(menu)) {
        if (menu->mBar0AnmRev != 0 && menu->mBar0AnmRev != menu->mBar0AnmRevHold) {
            menu->mpPairGroupAnmController[menu->mBar0AnmRev]->start();
            menu->mBar0AnmRevHold = menu->mBar0AnmRev;
        }
        menu->mBar0AnmRev = 0;
    }
    if (menu->mBar1AnmRev && IsLowerBarFree(menu)) {
        if (menu->mBar1AnmRev != 0 && menu->mBar1AnmRev != menu->mBar1AnmRevHold) {
            menu->mpGroupAnmController[menu->mBar1AnmRev]->start();
            menu->mBar1AnmRevHold = menu->mBar1AnmRev;
        }
        menu->mBar1AnmRev = 0;
    }

    if (controllers != NULL) {
        menu->update(controllers);
    }

    menu->mpLayout->Animate(0);
    menu->mpLayout->CalculateMtx(menu->mDrawInfo);
    if (!menu->mpHBInfo->cursor) {
        for (i = 0; i < 4; i++) {
            menu->mpCursorLayout[i]->CalculateMtx(menu->mDrawInfo);
        }
    }
    if (menu->mForcusSEWaitTime <= 2) {
        menu->mForcusSEWaitTime++;
    }
}
