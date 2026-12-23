/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

extern "C" {
void OSRegisterVersion(const char *version);
HomeButton *getInstance__Q210homebutton10HomeButtonFv(void);
void init__Q210homebutton10HomeButtonFv(HomeButton *menu);

extern const char *__HBMVersion;                    /* name and date of the library */
}

/* Opens the menu. Like every library it first leaves its version in the debug output. */
extern "C" void HBMInit(void) {
    OSRegisterVersion(__HBMVersion);
    init__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}
