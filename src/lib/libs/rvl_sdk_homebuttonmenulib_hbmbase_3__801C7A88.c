/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C7A88.c: deleteInstance__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7A88 size 0x44 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

void HBMFreeMem(void *block);

extern "C" void __dt__Q210homebutton10HomeButtonFv(HomeButton *menu, short freeMemory);

/* Destroys the menu and gives its memory back. It has its symbol name because hbm_home_button.h does not
   declare it. */
extern "C" void deleteInstance__Q210homebutton10HomeButtonFv(void) {
    __dt__Q210homebutton10HomeButtonFv(homebutton_HomeButton_spHomeButtonObj, -1);
    HBMFreeMem(homebutton_HomeButton_spHomeButtonObj);
    homebutton_HomeButton_spHomeButtonObj = NULL;
}
