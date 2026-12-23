/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_2__801C7670.c: __ct__Q210homebutton10HomeButtonFPC11HBMDataInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7670 size 0x108 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

extern "C" {
void __ct__Q36nw4hbm3lyt8DrawInfoFv(nw4hbm::lyt::DrawInfo *drawInfo);

extern OSMutex lbl_8030AF28;                      /* the lock for the sounds of the menu */
}

#define FADE_LENGTH 30                              /* frames */

/* Puts a fade back to its beginning. "length" is its duration in frames. */
inline void InitFader(BlackFader *fader, int length) {
    fader->frame_ = 0;
    fader->maxFrame_ = length;
    fader->state_ = BlackFader::STATE_NONE;
}

/* Chooses the colour that the fade covers the screen with. */
inline void SetFaderColor(BlackFader *fader, u8 red, u8 green, u8 blue) {
    fader->red_ = red;
    fader->green_ = green;
    fader->blue_ = blue;
}

/* Returns alarm number i of a list. The distance is worked out in bytes: with alarms[i] the compiler would walk
   through both lists with a pointer each instead of using one distance for the two of them. */
inline OSAlarm *GetAlarm(OSAlarm *alarms, int i) {
    return (OSAlarm *)((u8 *)alarms + i * (int)sizeof(OSAlarm));
}

/* The constructor. It only gives the members their first values; the parts of the menu are made by create.
   It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" HomeButton *__ct__Q210homebutton10HomeButtonFPC11HBMDataInfo(HomeButton *menu, const HBMDataInfo *info) {
    menu->mpHBInfo = info;
    menu->mpExtraInfo = NULL;
    menu->mpLayout = NULL;
    menu->mpPaneManager = NULL;
    __ct__Q36nw4hbm3lyt8DrawInfoFv(&menu->mDrawInfo);
    InitFader(&menu->mFader, FADE_LENGTH);
    SetFaderColor(&menu->mFader, 0, 0, 0);
    menu->mFader.flag = true;
    menu->mScreenIsBlack = true;

    menu->mState = STATE_ACTIVE;
    menu->mSelectBtnNum = -1;
    menu->mSelectAnmNum = -1;
    menu->mMsgCount = 0;
    menu->mSequence = SEQUENCE_MAIN;
    menu->mForcusSEWaitTime = 0;
    menu->mLetterFlag = false;
    menu->mBar0AnmRev = 0;
    menu->mBar1AnmRev = 0;
    menu->mBar0AnmRevHold = 0;
    menu->mBar1AnmRevHold = 0;
    menu->mAdjustFlag = false;
    menu->mReassignedFlag = false;

    for (int i = 0; i < 4; i++) {
        OSCreateAlarm(GetAlarm(menu->mAlarm, i));
        OSCreateAlarm(GetAlarm(menu->mSpeakerAlarm, i));
    }
    OSCreateAlarm(&menu->mSimpleSyncAlarm);
    OSInitMutex(&lbl_8030AF28);
    return menu;
}
