/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* The system calls this when the search for remotes is over (1) or has found one. It leaves a note for the menu, which
 * waits for the end, and then tells the callback the game had set before the menu took its place. */
void SimpleSyncCallback(s32 result, s32 num) {
    if (result == 1) {
        HomeButton::getInstance()->mEndSimpleSyncFlag = true;
    }

    HomeButton::getInstance()->callSimpleSyncCallback(result, num);
}

} // namespace homebutton
