/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase__801C7360.c: HBMCalc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7360 size 0x3C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

extern "C" {
HomeButton *getInstance__Q210homebutton10HomeButtonFv(void);
void calc__Q210homebutton10HomeButtonFPC17HBMControllerData(HomeButton *menu, const HBMControllerData *controllers);
int getSelectBtnNum__Q210homebutton10HomeButtonFv(HomeButton *menu);
}

/* Moves the menu one frame on. Returns the button that was chosen, or a negative number as long as there is none. */
extern "C" int HBMCalc(const HBMControllerData *controllers) {
    calc__Q210homebutton10HomeButtonFPC17HBMControllerData(getInstance__Q210homebutton10HomeButtonFv(), controllers);
    return getSelectBtnNum__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}
