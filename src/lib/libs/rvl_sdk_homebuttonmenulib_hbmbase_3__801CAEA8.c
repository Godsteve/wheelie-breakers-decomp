/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CAEA8.c: SpeakerCallback__10homebuttonFP7OSAlarmP9OSContext. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CAEA8 size 0xE4 likely: alarm handler playing connect sound */
#include "wb/libs.h"

s32 OSGetAlarmUserData(void *arg0);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

extern "C" BOOL WPADIsSpeakerEnabled(s32 chan);

namespace homebutton {

/* Runs when the time of setSpeakerAlarm is over: a newly connected remote answers with a sound from its own speaker. */
void SpeakerCallback(OSAlarm *alarm, OSContext *) {
    u32 data = (u32)OSGetAlarmUserData(alarm);
    int chan = (data >> 16) & 0xFFFF;
    int sound = data & 0xFFFF;
    HomeButton *menu = HomeButton::getInstance();

    if (!WPADIsSpeakerEnabled(chan) || !menu->getController(chan)->isPlayReady()) {
        /* the speaker needs some time after the connection, so look again a little later */
        menu->setSpeakerAlarm(chan, 50);
    } else {
        menu->getController(chan)->playSound(sound);
    }
}

} // namespace homebutton
