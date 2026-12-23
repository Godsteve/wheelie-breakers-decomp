/* The Home Button menu itself: the big HomeButton object, its settings and the tables of its animations.
 *
 * The names and the order of the members were taken from the CC0 project ogws (libs/ogws, homebuttonMiniLib) and compared
 * with the offsets this game uses. The game has an older version of the menu, which plays its sounds with PlaySeq
 * instead of the nw4r sound library and also counts the connected remotes, so some members differ from ogws.
 * A file that includes this header needs the wb-flags line of its neighbours, which holds the include folders. */
#ifndef WB_HBM_HOME_BUTTON_H
#define WB_HBM_HOME_BUTTON_H

#include "wb/hbm_gui.h"

#include <revolution/gx.h>
#include <revolution/os/OSAlarm.h>

/* these two do not say themselves that their functions are C */
extern "C" {
#include <revolution/kpad.h>
#include <revolution/wpad.h>
}

namespace nw4hbm {
namespace lyt {
class ArcResourceAccessor;
}
}

/* what the game hands to the menu when it creates it */
struct HBMDataInfo {
    /* 0x00 */ void *layoutBuf;
    /* 0x04 */ void *spkSeBuf;
    /* 0x08 */ void *msgBuf;
    /* 0x0C */ void *configBuf;
    /* 0x10 */ void *mem;
    /* 0x14 */ int (*sound_callback)(int event, int number);
    /* 0x18 */ int backFlag;                    /* the menu gets a background of its own */
    /* 0x1C */ int region;
    /* 0x20 */ int cursor;                      /* not 0: the game draws the pointers itself */
    /* 0x24 */ int messageFlag;                 /* one bit for each button that asks before it acts */
    /* 0x28 */ u32 configBufSize;
    /* 0x2C */ u32 memSize;
    /* 0x30 */ f32 frameDelta;                  /* length of a frame, 1.0 = 1/60 second */
    /* 0x34 */ Vec2 adjust;                     /* scale of the menu on wide screens */
};

/* the state of one remote, handed over by the game once in every frame */
struct HBMKPadData {
    /* 0x0 */ KPADStatus *kpad;                 /* NULL when no remote is connected */
    /* 0x4 */ Vec2 pos;
    /* 0xC */ u32 use_devtype;
};
struct HBMControllerData {
    HBMKPadData wiiCon[4];
};

namespace homebutton {

/* ---------- panes and animations ---------- */

/* the areas that react to the pointer, in the order of scFuncTouchPaneName */
enum TouchPane {
    TOUCH_HOME_BAR,                             /* B_btn_00: upper bar, back to the game */
    TOUCH_OPTION_BAR,                           /* B_bar_10: lower bar, opens the remote settings */
    TOUCH_VOLUME_DOWN,                          /* B_optnBtn_00 */
    TOUCH_VOLUME_UP,                            /* B_optnBtn_01 */
    TOUCH_VIBRATION_ON,                         /* B_optnBtn_10 */
    TOUCH_VIBRATION_OFF,                        /* B_optnBtn_11 */
    TOUCH_RECONNECT,                            /* B_optnBtn_20 */
    TOUCH_YES,                                  /* B_BtnA */
    TOUCH_NO,                                   /* B_BtnB */
    TOUCH_SETTINGS,                             /* cntrl_00: the whole window of the settings */
    TOUCH_COUNT
};

/* animations of the main buttons, in the order of the names in the layout archive */
enum ButtonAnimation { BUTTON_IN, BUTTON_PUSH, BUTTON_OUT };
enum { BUTTON_ANIMATOR_COUNT = 12 };

/* pane groups that belong to the animations of GroupAnimation */
enum PaneGroup {
    GROUP_MENU_START,
    GROUP_MENU_FINISH,
    GROUP_MENU_BACK_START,
    GROUP_MENU_BACK_FINISH,
    GROUP_OPTION_BAR_IN,
    GROUP_OPTION_BAR_OUT,
    GROUP_VOLUME_DOWN_IN_OUT,
    GROUP_VOLUME_UP_IN_OUT,
    GROUP_VIBRATION_ON_IN_OUT,
    GROUP_VIBRATION_OFF_IN_OUT,
    GROUP_RECONNECT_IN_OUT,
    GROUP_VOLUME_DOWN_PUSH,
    GROUP_VOLUME_UP_PUSH,
    GROUP_VIBRATION_ON_PUSH,
    GROUP_VIBRATION_OFF_PUSH,
    GROUP_RECONNECT_PUSH,
    GROUP_VIBRATION_ON_CONTROL,
    GROUP_YES_IN_OUT,
    GROUP_NO_IN_OUT,
    GROUP_YES_PUSH,
    GROUP_NO_PUSH,
    GROUP_VOLUME_0,                             /* ten bars, one after the other */
    GROUP_PLAYER_1 = GROUP_VOLUME_0 + 10,       /* four players, one after the other */
    GROUP_COUNT = GROUP_PLAYER_1 + 4
};

enum GroupAnimation {
    ANIM_MENU_START,
    ANIM_MENU_FINISH,
    ANIM_OPTION_BAR_IN,
    ANIM_OPTION_BAR_OUT,
    ANIM_OPTION_BUTTON_IN,
    ANIM_OPTION_BUTTON_PUSH,
    ANIM_VIBRATION_WHITE_PUSH,
    ANIM_OPTION_BUTTON_OUT,
    ANIM_VIBRATION_YELLOW_PUSH,
    ANIM_VOLUME_GREY,
    ANIM_VOLUME_YELLOW,
    ANIM_MESSAGE_BUTTON_IN,
    ANIM_MESSAGE_BUTTON_OUT,
    ANIM_MESSAGE_BUTTON_PUSH,
    ANIM_VIBRATION_YELLOW,
    ANIM_BATTERY_WINK,
    ANIM_BATTERY_GREY,
    ANIM_BATTERY_WHITE,
    ANIM_BATTERY_WINK_GREY,
    ANIM_CLOSE_BAR_IN,
    ANIM_CLOSE_BAR_OUT,
    ANIM_BATTERY_RED,
    ANIM_COUNT
};
enum { GROUP_ANIMATOR_COUNT = 74 };

/* animations that belong to a fixed pane group */
enum PairAnimation {
    PAIR_LETTER_ICON,
    PAIR_OPTION_BAR_PUSH,
    PAIR_CLOSE_BAR_PUSH,
    PAIR_HOME_BAR_IN,
    PAIR_HOME_BAR_PUSH,
    PAIR_LINK_MESSAGE_IN,
    PAIR_LINK_MESSAGE_OUT,
    PAIR_MESSAGE_IN,
    PAIR_MESSAGE_OUT,
    PAIR_SETTINGS_UP,
    PAIR_SETTINGS_WINDOW_OPEN,
    PAIR_SETTINGS_DOWN,
    PAIR_HOME_BAR_OUT,
    PAIR_MESSAGE_RETURN,
    PAIR_REMOTE_BUTTONS,
    PAIR_COUNT
};

/* which animation runs on which pane or group; the position in the table is the number of the player object */
struct AnmTable {
    /* 0x0 */ int pane;
    /* 0x4 */ int anm;
};

/* ---------- parts of the menu ---------- */

/* what the menu asks the sound callback of the game to do */
enum SoundEvent { SOUND_EVENT_INIT, SOUND_EVENT_POST_INIT, SOUND_EVENT_GO_TO_WII_MENU, SOUND_EVENT_FADE_OUT, SOUND_EVENT_STOP, SOUND_EVENT_PLAY };

/* the sounds of the menu */
enum Sound {
    SOUND_OPEN_MENU,
    SOUND_RETURN_TO_GAME,
    SOUND_GO_TO_WII_MENU,
    SOUND_RESET_GAME,
    SOUND_FOCUS,
    SOUND_SELECT,
    SOUND_CANCEL,
    SOUND_OPEN_SETTINGS,
    SOUND_CLOSE_SETTINGS,
    SOUND_VOLUME_UP,
    SOUND_VOLUME_DOWN,
    SOUND_VOLUME_MAXIMUM,
    SOUND_VOLUME_MINIMUM,
    SOUND_NOTHING_DONE,
    SOUND_VIBRATION_ON,
    SOUND_VIBRATION_OFF,
    SOUND_START_CONNECTING,
    SOUND_CONNECTED,                            /* four sounds, one for each player */
    SOUND_END_CONNECTING = SOUND_CONNECTED + 4
};

/* the sounds that come from the speaker of the remote */
enum SpeakerSound {
    SPEAKER_SOUND_VOLUME,
    SPEAKER_SOUND_CONNECTED                     /* four sounds, one for each player */
};

/* Plays one of the menu's own sounds. */
void PlaySeq(int id);
/* Prepares the graphics hardware for coloured areas without textures. */
void initgx();

class FrameController { /* size 0x1C */
public:
    enum { STATE_STOP, STATE_PLAY };

    virtual ~FrameController();
    void initFrame();
    void start() {
        initFrame();
        mState = STATE_PLAY;
    }
    void stop() { mState = STATE_STOP; }
    bool isPlaying() const { return mState == STATE_PLAY; }

    /* 0x04 */ f32 mMaxFrame;
    /* 0x08 */ f32 mMinFrame;
    /* 0x0C */ f32 mFrame;
    /* 0x10 */ f32 mFrameDelta;
    /* 0x14 */ int mState;
    /* 0x18 */ int mAnmType;
};
class GroupAnmController : public FrameController {};

/* what the menu knows about a remote */
struct HBController { /* size 0x20 */
    /* 0x00 */ int chan;
    /* 0x04 */ f32 spVol;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ u32 trig;
    /* 0x14 */ u32 hold;
    /* 0x18 */ u32 release;
    /* 0x1C */ bool rumble;
};

class Controller { /* size 0x48 */
public:
    void setKpad(const HBMKPadData *data, bool updatePosition);
    void clrKpadButton();
    void setInValidPos();
    void connect();
    void disconnect();
    void setSpeakerVol(f32 volume);
    void playSound(int id);
    bool isPlayReady() const;
    HBController *getController();
    void startMotor();
    void stopMotor();
    void getInfoAsync(WPADInfo *info);
    void clrBatteryFlag();
    bool isRumbling() const { return mHBController.rumble; }

    void setEnableRumble(bool enable) { mRumbleFlag = enable; }

    /* 0x00 */ HBController mHBController;
    /* 0x20 */ u8 mSoundState[0x24];            /* what playSound and updateSound need, see hbm_remote.h */
    /* 0x44 */ bool mRumbleFlag;                /* the remote may shake */
};

class HomeButton;

/* passes the reports of the window system on to the menu */
class HomeButtonEventHandler : public gui::EventHandler {
public:
    virtual void onEvent(u32 id, u32 event, void *data);

    /* 0x8 */ HomeButton *mpHomeButton;
};

/* the coloured area that covers the screen when the menu ends */
class BlackFader { /* size 0x10 */
public:
    enum { STATE_NONE, STATE_FORWARD, STATE_BACKWARD };

    void calc() {
        if (state_ == STATE_FORWARD) {
            frame_++;
        } else if (state_ == STATE_BACKWARD) {
            frame_--;
        }

        if (frame_ < 0) {
            frame_ = 0;
        } else if (frame_ > maxFrame_) {
            frame_ = maxFrame_;
        }
    }
    int getMaxFrame() const { return maxFrame_; }
    void start() { state_ = STATE_FORWARD; }
    void draw();

    /* 0x0 */ int frame_;
    /* 0x4 */ int maxFrame_;
    /* 0x8 */ int state_;
    /* 0xC */ bool flag;                        /* the colour was set, otherwise black is used */
    /* 0xD */ u8 red_;
    /* 0xE */ u8 green_;
    /* 0xF */ u8 blue_;
};

/* ---------- the menu ---------- */

/* the names of the panes with the charge of the batteries, four bars for each player */
/* The file that builds the menu (it defines this macro) and those that start with it bring the table itself, in
 * hbm_home_data.h. A declaration in front of the table would take it out of the data with a common start address. */
#ifndef WB_HBM_GUI_CONSTRUCTORS
extern "C" const char *lbl_8029EDC8[4][4];
#endif
#define scBatteryPaneName lbl_8029EDC8

/* the only menu, NULL while there is none */
extern "C" HomeButton *homebutton_HomeButton_spHomeButtonObj;

/* the window that has the input */
enum Sequence { SEQUENCE_MAIN, SEQUENCE_SETTINGS, SEQUENCE_MESSAGE };

/* the steps of the menu, as far as their meaning is known */
enum State {
    STATE_START,
    STATE_OPENING,
    STATE_ACTIVE,                               /* waits for input */
    STATE_FADE_OUT = 19
};

class HomeButton { /* size 0x7A0 */
public:
    static HomeButton *getInstance() { return homebutton_HomeButton_spHomeButtonObj; }

    const HBMDataInfo *getHBMDataInfo() { return mpHBInfo; }
    Controller *getController(int chan) { return mpController[chan]; }
    const char *getPaneName(int number) const { return scBtnName[number]; }
    const char *getFuncPaneName(int number) const { return scFuncTouchPaneName[number]; }
    bool isActive() const { return mState == STATE_ACTIVE; }

    void draw();
    void update(const HBMControllerData *controllers);
    void startPointEvent(const nw4hbm::lyt::Pane *pane, void *data);
    void startLeftEvent(const nw4hbm::lyt::Pane *pane);
    void startTrigEvent(const nw4hbm::lyt::Pane *pane);
    void setAdjustFlag(int flag);
    void startBlackOut();
    int getPaneNo(const nw4hbm::lyt::Pane *pane);

    void calc_battery(int chan);
    void update_controller(int id);
    void updateTrigPane();
    void reset_btn();

    void setSpeakerAlarm(int chan, int msec);
    void setSimpleSyncAlarm(int type);
    void callSimpleSyncCallback(s32 result, s32 num);
    int findAnimator(int pane, int anm);
    int findGroupAnimator(int grPane, int grAnm);
    bool isUpBarActive() const;
    bool isDownBarActive();
    void setForcusSE();
    void reset_guiManager(int pointer);
    void update_posController(int id);
    void stopGroupAnimation(int grPane, int grAnm);
    void startGroupAnimation(int grPane, int grAnm);
    void play_sound(int id);

    /* names of panes; the other names are in hbm_home_data.h */
    static const char *scBtnName[4];
    static const char *scFuncTouchPaneName[TOUCH_COUNT];

    /* 0x000 */ int mSequence;                  /* see Sequence */
    /* 0x004 */ const HBMDataInfo *mpHBInfo;
    /* 0x008 */ const void *mpExtraInfo;
    /* 0x00C */ int mButtonNum;                 /* main buttons in use */
    /* 0x010 */ int mAnmNum;
    /* 0x014 */ int mState;                     /* see State */
    /* 0x018 */ int mSelectAnmNum;              /* the animation the current step waits for */
    /* 0x01C */ int mMsgCount;
    /* 0x020 */ int mPaneCounter[4 + TOUCH_COUNT];      /* pointers on each button, then on each touch pane */
    /* 0x058 */ int mPadDrawTime[4];
    /* 0x068 */ int mForcusSEWaitTime;
    /* 0x06C */ int mBar0AnmRev;
    /* 0x070 */ int mBar1AnmRev;
    /* 0x074 */ int mBar0AnmRevHold;
    /* 0x078 */ int mBar1AnmRevHold;
    /* 0x07C */ int mGetPadInfoTime;
    /* 0x080 */ bool mControllerFlag[4];        /* remotes that are connected */
    /* 0x084 */ int mVolumeNum;
    /* 0x088 */ int mConnectedCount;
    /* 0x08C */ bool mVibFlag;
    /* 0x08D */ bool mControlFlag;
    /* 0x08E */ bool mLetterFlag;
    /* 0x08F */ bool mAdjustFlag;
    /* 0x090 */ bool mReassignedFlag;
    /* 0x091 */ bool mSimpleSyncFlag;
    /* 0x092 */ bool mEndSimpleSyncFlag;
    /* 0x093 */ bool mFourthConnected;
    /* 0x094 */ bool mInitFlag;
    /* 0x095 */ bool mForceSttInitProcFlag;
    /* 0x096 */ bool mForceSttFadeInProcFlag;
    /* 0x097 */ bool mEndInitSoundFlag;
    /* 0x098 */ bool mForceStopSyncFlag;
    /* 0x099 */ bool mForceEndMsgAnmFlag;
    /* 0x09A */ bool mStartBlackOutFlag;
    /* 0x09C */ int mSoundRetryCnt;
    /* 0x0A0 */ int mDialogFlag[4];
    /* 0x0B0 */ char *mpLayoutName;
    /* 0x0B4 */ char *mpAnmName;
    /* 0x0B8 */ int mSelectBtnNum;
    /* 0x0BC */ wchar_t *mpText[10][6];         /* a text for each language */
    /* 0x1AC */ WPADInfo mWpadInfo[4];
    /* 0x20C */ WPADSyncDeviceCallback mSimpleSyncCallback; /* belongs to the game, put back at the end */
    /* 0x210 */ f32 mOnPaneVibFrame[4];
    /* 0x220 */ f32 mOnPaneVibWaitFrame[4];
    /* 0x230 */ int mWaitStopMotorCount;
    /* 0x234 */ int mDisConnectCount;
    /* 0x238 */ nw4hbm::lyt::Layout *mpLayout;
    /* 0x23C */ nw4hbm::lyt::Layout *mpCursorLayout[4];
    /* 0x24C */ nw4hbm::lyt::ArcResourceAccessor *mpResAccessor;
    /* 0x250 */ gui::PaneManager *mpPaneManager;
    /* 0x254 */ HomeButtonEventHandler *mpHomeButtonEventHandler;
    /* 0x258 */ nw4hbm::lyt::DrawInfo mDrawInfo;
    /* 0x2AC */ Controller *mpController[4];
    /* 0x2BC */ void *mpRemoteSpk;
    /* 0x2C0 */ GroupAnmController *mpAnmController[BUTTON_ANIMATOR_COUNT];
    /* 0x2F0 */ GroupAnmController *mpGroupAnmController[GROUP_ANIMATOR_COUNT];
    /* 0x418 */ GroupAnmController *mpPairGroupAnmController[PAIR_COUNT];
    /* 0x454 */ BlackFader mFader;
    /* 0x468 */ OSAlarm mAlarm[4];              /* ends the rumbling of a new remote */
    /* 0x528 */ OSAlarm mSpeakerAlarm[4];       /* waits for the speaker of a new remote */
    /* 0x5E8 */ OSAlarm mSimpleSyncAlarm;       /* tries again to start or stop the search for remotes */
    /* 0x618 */ int mScreenIsBlack;
    /* 0x61C */ int iReConnectTime;
    /* 0x620 */ int iReConnectTime2;
    /* 0x624 */ u16 mAppVolume[3];
    /* 0x62A */ bool mBatteryLow;
    /* 0x62C */ u8 mReverb[0x170];              /* echo of the sounds, not needed by the functions here */
    /* 0x79C */ f32 mFadeOutSeTime;
};

/* Controller::getBatteryFlag: the charge of the battery has been read and is not shown yet. */
extern "C" bool homebutton_Controller_getBatteryFlag(Controller *controller);

/* ---------- the tables of the animations ---------- */

/* Every function that looks for an animation searches one of these two tables. */
static const AnmTable scAnmTable[BUTTON_ANIMATOR_COUNT] = {
    {0, BUTTON_IN}, {0, BUTTON_OUT}, {4, BUTTON_PUSH},
    {1, BUTTON_IN}, {1, BUTTON_OUT}, {5, BUTTON_PUSH},
    {2, BUTTON_IN}, {2, BUTTON_OUT}, {6, BUTTON_PUSH},
    {3, BUTTON_IN}, {3, BUTTON_OUT}, {7, BUTTON_PUSH},
};

static const AnmTable scGroupAnmTable[GROUP_ANIMATOR_COUNT] = {
    {GROUP_MENU_START, ANIM_MENU_START},
    {GROUP_MENU_FINISH, ANIM_MENU_FINISH},
    {GROUP_MENU_BACK_START, ANIM_MENU_START},
    {GROUP_MENU_BACK_FINISH, ANIM_MENU_FINISH},
    {GROUP_OPTION_BAR_IN, ANIM_OPTION_BAR_IN},
    {GROUP_OPTION_BAR_IN, ANIM_CLOSE_BAR_IN},
    {GROUP_OPTION_BAR_OUT, ANIM_OPTION_BAR_OUT},
    {GROUP_OPTION_BAR_OUT, ANIM_CLOSE_BAR_OUT},
    {GROUP_VOLUME_DOWN_IN_OUT, ANIM_OPTION_BUTTON_IN},
    {GROUP_VOLUME_DOWN_IN_OUT, ANIM_OPTION_BUTTON_OUT},
    {GROUP_VOLUME_UP_IN_OUT, ANIM_OPTION_BUTTON_IN},
    {GROUP_VOLUME_UP_IN_OUT, ANIM_OPTION_BUTTON_OUT},
    {GROUP_VIBRATION_ON_IN_OUT, ANIM_OPTION_BUTTON_IN},
    {GROUP_VIBRATION_ON_IN_OUT, ANIM_OPTION_BUTTON_OUT},
    {GROUP_VIBRATION_OFF_IN_OUT, ANIM_OPTION_BUTTON_IN},
    {GROUP_VIBRATION_OFF_IN_OUT, ANIM_OPTION_BUTTON_OUT},
    {GROUP_RECONNECT_IN_OUT, ANIM_OPTION_BUTTON_IN},
    {GROUP_RECONNECT_IN_OUT, ANIM_OPTION_BUTTON_OUT},
    {GROUP_VOLUME_DOWN_PUSH, ANIM_OPTION_BUTTON_PUSH},
    {GROUP_VOLUME_UP_PUSH, ANIM_OPTION_BUTTON_PUSH},
    {GROUP_VIBRATION_ON_PUSH, ANIM_VIBRATION_WHITE_PUSH},
    {GROUP_VIBRATION_ON_PUSH, ANIM_VIBRATION_YELLOW_PUSH},
    {GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_YELLOW},
    {GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_WHITE_PUSH},
    {GROUP_VIBRATION_OFF_PUSH, ANIM_VIBRATION_YELLOW_PUSH},
    {GROUP_RECONNECT_PUSH, ANIM_OPTION_BUTTON_PUSH},
    {GROUP_VIBRATION_ON_CONTROL, ANIM_VIBRATION_WHITE_PUSH},
    {GROUP_VIBRATION_ON_CONTROL, ANIM_VIBRATION_YELLOW},
    {GROUP_YES_IN_OUT, ANIM_MESSAGE_BUTTON_IN},
    {GROUP_YES_IN_OUT, ANIM_MESSAGE_BUTTON_OUT},
    {GROUP_NO_IN_OUT, ANIM_MESSAGE_BUTTON_IN},
    {GROUP_NO_IN_OUT, ANIM_MESSAGE_BUTTON_OUT},
    {GROUP_YES_PUSH, ANIM_MESSAGE_BUTTON_PUSH},
    {GROUP_NO_PUSH, ANIM_MESSAGE_BUTTON_PUSH},
#define VOLUME_BAR(bar) \
    {GROUP_VOLUME_0 + bar, ANIM_VOLUME_GREY}, \
    {GROUP_VOLUME_0 + bar, ANIM_VOLUME_YELLOW}
    VOLUME_BAR(0), VOLUME_BAR(1), VOLUME_BAR(2), VOLUME_BAR(3), VOLUME_BAR(4),
    VOLUME_BAR(5), VOLUME_BAR(6), VOLUME_BAR(7), VOLUME_BAR(8), VOLUME_BAR(9),
#undef VOLUME_BAR
#define PLAYER(player) \
    {GROUP_PLAYER_1 + player, ANIM_BATTERY_WINK}, \
    {GROUP_PLAYER_1 + player, ANIM_BATTERY_GREY}, \
    {GROUP_PLAYER_1 + player, ANIM_BATTERY_WHITE}, \
    {GROUP_PLAYER_1 + player, ANIM_BATTERY_WINK_GREY}, \
    {GROUP_PLAYER_1 + player, ANIM_BATTERY_RED}
    PLAYER(0), PLAYER(1), PLAYER(2), PLAYER(3),
#undef PLAYER
};

/* ---------- small functions that the compiler puts into their callers ---------- */

/* Returns the number of the player object for an animation of a main button, -1 if there is none. */
inline int HomeButton::findAnimator(int pane, int anm) {
    for (int i = 0; i < mAnmNum; i++) {
        if (scAnmTable[i].pane == pane && scAnmTable[i].anm == anm) {
            return i;
        }
    }
    return -1;
}

/* Returns the number of the player object for an animation of a pane group, -1 if there is none. */
inline int HomeButton::findGroupAnimator(int grPane, int grAnm) {
    for (int i = 0; i < GROUP_ANIMATOR_COUNT; i++) {
        if (scGroupAnmTable[i].pane == grPane && scGroupAnmTable[i].anm == grAnm) {
            return i;
        }
    }
    return -1;
}

void SpeakerCallback(OSAlarm *alarm, OSContext *context);
void MotorCallback(OSAlarm *alarm, OSContext *context);
void RetrySimpleSyncCallback(OSAlarm *alarm, OSContext *context);

/* Calls SpeakerCallback after some time. The number of the remote and the sound it plays then travel in one word. */
inline void HomeButton::setSpeakerAlarm(int chan, int msec) {
    OSSetAlarmUserData(&mSpeakerAlarm[chan], (void *)((chan << 16) | (chan + 2)));
    OSCancelAlarm(&mSpeakerAlarm[chan]);
    OSSetAlarm(&mSpeakerAlarm[chan], OSMillisecondsToTicks(msec), &SpeakerCallback);
}

enum SyncType { SYNC_START, SYNC_STOP };

/* Tries again after a tenth of a second to start or stop the search for remotes. */
inline void HomeButton::setSimpleSyncAlarm(int type) {
    OSCancelAlarm(&mSimpleSyncAlarm);
    OSSetAlarmUserData(&mSimpleSyncAlarm, (void *)type);
    OSSetAlarm(&mSimpleSyncAlarm, OSMillisecondsToTicks(100), &RetrySimpleSyncCallback);
}

/* Passes the result of the search on to the callback of the game. */
inline void HomeButton::callSimpleSyncCallback(s32 result, s32 num) {
    if (mSimpleSyncCallback != NULL) {
        mSimpleSyncCallback(result, num);
    }
}

/* True while the upper bar rests, so that a new animation of it may start. */
inline bool HomeButton::isUpBarActive() const {
    bool active = true;

    if (!isActive() || mpPairGroupAnmController[PAIR_HOME_BAR_OUT]->isPlaying() ||
        mpPairGroupAnmController[PAIR_HOME_BAR_IN]->isPlaying()) {
        active = false;
    }
    return active;
}

/* The same for the lower bar, which has four animations. */
inline bool HomeButton::isDownBarActive() {
    bool active = true;
    int index[4];

    index[0] = findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_OPTION_BAR_IN);
    index[1] = findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_OPTION_BAR_OUT);
    index[2] = findGroupAnimator(GROUP_OPTION_BAR_IN, ANIM_CLOSE_BAR_IN);
    index[3] = findGroupAnimator(GROUP_OPTION_BAR_OUT, ANIM_CLOSE_BAR_OUT);

    if (!isActive() || mpGroupAnmController[index[0]]->isPlaying() || mpGroupAnmController[index[1]]->isPlaying() ||
        mpGroupAnmController[index[2]]->isPlaying() || mpGroupAnmController[index[3]]->isPlaying()) {
        active = false;
    }
    return active;
}

/* Plays the soft sound for a pointer that comes to a button, but not twice within two frames. */
inline void HomeButton::setForcusSE() {
    if (mForcusSEWaitTime > 2) {
        play_sound(SOUND_FOCUS);
        mForcusSEWaitTime = 0;
    }
}

/* Tells the window system that a pointer is far away from everything; -1 stands for all eight pointers. */
inline void HomeButton::reset_guiManager(int pointer) {
    if (pointer < 0) {
        for (int i = 0; i < 8; i++) {
            mpPaneManager->update(i, -10000.0f, -10000.0f, 0, 0, 0, NULL);
        }
    } else {
        mpPaneManager->update(pointer, -10000.0f, -10000.0f, 0, 0, 0, NULL);
    }
}

/* Starts the animation of a pane group from its first frame. */
inline void HomeButton::startGroupAnimation(int grPane, int grAnm) {
    int index = findGroupAnimator(grPane, grAnm);
    mpGroupAnmController[index]->start();
}

inline void HomeButton::stopGroupAnimation(int grPane, int grAnm) {
    int index = findGroupAnimator(grPane, grAnm);
    mpGroupAnmController[index]->stop();
}

/* Plays a sound. The game's own callback comes first; if it returns 0 the menu plays the sound itself. */
inline void HomeButton::play_sound(int id) {
    int handled = 0;

    if (mpHBInfo->sound_callback != NULL) {
        handled = mpHBInfo->sound_callback(SOUND_EVENT_PLAY, id);
    }
    if (handled == 0) {
        PlaySeq(id);
    }
}

} // namespace homebutton

#endif
