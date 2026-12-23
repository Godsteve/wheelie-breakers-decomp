/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8514.c: init__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8514 size 0x3DC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The function in front of this one comes first in the file too: together they decide where the numbers lie. */
#include "801C7AD8.c"

extern "C" {
void setInValidPos__Q210homebutton10ControllerFv(Controller *controller);
void clrKpadButton__Q210homebutton10ControllerFv(Controller *controller);
void disconnect__Q210homebutton10ControllerFv(Controller *controller);
void clrBatteryFlag__Q210homebutton10ControllerFv(Controller *controller);
void initCallback__Q210homebutton10ControllerFv(Controller *controller);
void initSound__Q210homebutton10ControllerFv(Controller *controller);
void Start__Q210homebutton9RemoteSpkFv(void *speaker);

BOOL WPADStopSimpleSync(void);
void calc__Q210homebutton10HomeButtonFPC17HBMControllerData(HomeButton *menu, const HBMControllerData *controllers);
}

#define POINTER_COUNT 8
#define BUTTON_HOME 3                               /* the choice that means "back to the game" */

/* a place far outside of the screen, for pointers that are not in use */
#define NOWHERE -10000.0f

/* Puts a fade back to its beginning. "length" is its duration in frames. */
inline void InitFader(BlackFader *fader, int length) {
    fader->frame_ = 0;
    fader->maxFrame_ = length;
    fader->state_ = BlackFader::STATE_NONE;
}

/* Takes all pointers away from the buttons, without a button pressed. */
inline void ReleasePointers(HomeButton *menu) {
    for (int i = 0; i < POINTER_COUNT; i++) {
        menu->mpPaneManager->update(i, NOWHERE, NOWHERE, 0, 0, 0, NULL);
    }
}

/* Opens the menu: puts everything back to the state at the beginning. A menu that is already open stays as it is. */
extern "C" void init__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    int i;

    if (menu->mInitFlag) {
        return;
    }
    menu->mInitFlag = true;

    /* the game may still be looking for new remotes */
    WPADStopSimpleSync();

    menu->mForceSttInitProcFlag = false;
    menu->mForceSttFadeInProcFlag = false;
    menu->mStartBlackOutFlag = false;
    menu->mForceStopSyncFlag = false;
    menu->mSimpleSyncCallback = NULL;

    /* a minute of 60 frames a second, converted to the frame rate of the game */
    menu->iReConnectTime = scReConnectTime / HomeButton::getInstance()->getHBMDataInfo()->frameDelta;
    menu->iReConnectTime2 = scReConnectTime2 / HomeButton::getInstance()->getHBMDataInfo()->frameDelta;

    if (menu->mSelectBtnNum != BUTTON_HOME) {
        menu->mEndInitSoundFlag = false;
    }
    for (i = 0; i < 4 + TOUCH_COUNT; i++) {
        menu->mPaneCounter[i] = 0;
    }
    menu->mState = STATE_START;
    menu->mSequence = SEQUENCE_MAIN;
    menu->mReassignedFlag = false;

    /* only the main buttons and the areas of the first window can be pressed */
    menu->mpPaneManager->init();
    menu->mpPaneManager->setAllComponentTriggerTarget(false);
    for (i = 0; i < menu->mButtonNum; i++) {
        nw4hbm::lyt::Pane *pane = menu->mpLayout->GetRootPane()->FindPaneByName(menu->getPaneName(i), true);
        menu->mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(true);
    }
    menu->updateTrigPane();

    menu->mDrawInfo.SetViewRect(menu->mpLayout->GetLayoutRect());
    menu->mpLayout->CalculateMtx(menu->mDrawInfo);
    for (i = 0; i < 4; i++) {
        menu->mpCursorLayout[i]->CalculateMtx(menu->mDrawInfo);
    }
    ReleasePointers(menu);

    for (int chan = 0; chan < 4; chan++) {
        menu->mPadDrawTime[chan] = 0;
        setInValidPos__Q210homebutton10ControllerFv(menu->mpController[chan]);
        clrKpadButton__Q210homebutton10ControllerFv(menu->mpController[chan]);
        disconnect__Q210homebutton10ControllerFv(menu->mpController[chan]);
        clrBatteryFlag__Q210homebutton10ControllerFv(menu->mpController[chan]);
        initCallback__Q210homebutton10ControllerFv(menu->mpController[chan]);
        initSound__Q210homebutton10ControllerFv(menu->mpController[chan]);
        menu->mOnPaneVibFrame[chan] = 0.0f;
        menu->mOnPaneVibWaitFrame[chan] = 0.0f;
    }

    /* what belongs to the other windows is hidden */
    menu->mpLayout->GetRootPane()->FindPaneByName(scFuncPaneName[0], true)->SetVisible(false);
    for (i = TOUCH_VOLUME_DOWN; i < TOUCH_RECONNECT + 1; i++) {
        menu->mpLayout->GetRootPane()->FindPaneByName(HomeButton::scFuncTouchPaneName[i], true)->SetVisible(false);
    }
    for (i = 0; i < 3; i++) {
        menu->mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[i], true)->SetVisible(false);
    }

    Start__Q210homebutton9RemoteSpkFv(menu->mpRemoteSpk);
    calc__Q210homebutton10HomeButtonFPC17HBMControllerData(menu, NULL);

    InitFader(&menu->mFader, 30.0f / HomeButton::getInstance()->getHBMDataInfo()->frameDelta);
    menu->mFader.flag = true;
}
