/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CF598.c: startBlackOut__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CF598 size 0x1F8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

extern "C" WPADSyncDeviceCallback WPADSetSimpleSyncCallback(WPADSyncDeviceCallback callback);
extern "C" BOOL WPADStopSimpleSync(void);

namespace homebutton {

/* Ends the menu at once with a fade to black, for example when the console is switched off. Whatever the menu is doing
 * at this moment has to be stopped or marked, so that calc() can finish it during the fade. */
void HomeButton::startBlackOut() {
    if (mStartBlackOutFlag) {
        return;
    }
    mStartBlackOutFlag = true;

    for (int i = 0; i < 4; i++) {
        getController(i)->stopMotor();
    }

    mForceSttInitProcFlag = false;
    mForceSttFadeInProcFlag = false;
    mForceStopSyncFlag = false;
    mForceEndMsgAnmFlag = false;

    switch (mState) {
    case STATE_START:
        /* nothing was prepared yet */
        mForceSttInitProcFlag = true;
        /* fall through */
    case STATE_OPENING:
        mForceSttFadeInProcFlag = true;
        break;

    case 3:
    case 5:
    case 6:
    case 7:
        /* the window for connecting remotes is open */
        if ((mState == 3 && mSelectAnmNum == PAIR_LINK_MESSAGE_IN) || (mState == 5 && !mSimpleSyncFlag)) {
            /* the search has not started: only the alarm that would start it has to go */
            OSCancelAlarm(&mSimpleSyncAlarm);
            WPADSetSimpleSyncCallback(mSimpleSyncCallback);
        } else if (!mEndSimpleSyncFlag && mState > 3) {
            /* the search is running */
            mForceStopSyncFlag = true;

            if (!WPADStopSimpleSync()) {
                setSimpleSyncAlarm(SYNC_STOP);
            }
        } else {
            WPADSetSimpleSyncCallback(mSimpleSyncCallback);
        }

        mForceEndMsgAnmFlag = true;
        break;
    }

    mState = STATE_FADE_OUT;
    mFader.start();
    mSelectBtnNum = 2;
    mFadeOutSeTime = mFader.getMaxFrame();

    if (mpHBInfo->sound_callback != NULL) {
        mpHBInfo->sound_callback(SOUND_EVENT_FADE_OUT, mFadeOutSeTime);
    }
}

} // namespace homebutton
