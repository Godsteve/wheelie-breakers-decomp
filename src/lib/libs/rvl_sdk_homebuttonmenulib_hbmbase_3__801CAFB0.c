/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CAFB0.c: RetrySimpleSyncCallback__10homebuttonFP7OSAlarmP9OSContext. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CAFB0 size 0xCC likely: retries WPADStartSimpleSync */
#include "wb/libs.h"

s32 OSGetAlarmUserData(void *arg0);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

extern "C" BOOL WPADStartSimpleSync(void);
extern "C" BOOL WPADStopSimpleSync(void);

namespace homebutton {

/* Runs when the time of setSimpleSyncAlarm is over. The wireless system refuses to start or stop the search for remotes
 * while it is busy, so this tries again until it works. */
void RetrySimpleSyncCallback(OSAlarm *alarm, OSContext *) {
    HomeButton *menu = HomeButton::getInstance();
    int type = (int)OSGetAlarmUserData(alarm);
    bool done = false;

    if (type == SYNC_START) {
        if (WPADStartSimpleSync()) {
            menu->mSimpleSyncFlag = true;
            done = true;
        }
    } else if (WPADStopSimpleSync()) {
        done = true;
    }

    if (!done) {
        menu->setSimpleSyncAlarm(type);
    }
}

} // namespace homebutton
