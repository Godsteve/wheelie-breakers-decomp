/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C7A3C.c: createInstance__Q210homebutton10HomeButtonFPC11HBMDataInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7A3C size 0x4C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

void *HBMAllocMem(u32 size);

extern "C" HomeButton *__ct__Q210homebutton10HomeButtonFPC11HBMDataInfo(HomeButton *menu, const HBMDataInfo *info);

/* what "new" does with memory that is already there */
static inline HomeButton *Construct(void *memory, const HBMDataInfo *info) {
    HomeButton *menu = (HomeButton *)memory;

    if (menu != NULL) {
        menu = __ct__Q210homebutton10HomeButtonFPC11HBMDataInfo(menu, info);
    }
    return menu;
}

/* Creates the only menu there is. It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" void createInstance__Q210homebutton10HomeButtonFPC11HBMDataInfo(const HBMDataInfo *info) {
    void *memory = HBMAllocMem(sizeof(HomeButton));

    if (memory != NULL) {
        homebutton_HomeButton_spHomeButtonObj = Construct(memory, info);
    }
}
