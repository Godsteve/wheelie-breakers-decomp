/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase__801C72C0.c: HBMDelete. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801C72C0 size 0x70 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

/* the data of the game with the member that only the functions for the memory need */
struct HBMDataInfoWithAllocator : public HBMDataInfo {
    /* 0x3C */ MEMAllocator *allocator;             /* NULL: the menu takes care of its memory itself */
};

/* where the memory of the menu comes from */
enum AllocatorType {
    ALLOCATOR_FROM_GAME,                            /* the game handed over an allocator ... */
    ALLOCATOR_OWN_HEAP,                             /* ... or a piece of memory ... */
    ALLOCATOR_FROM_LAYOUT                           /* ... or neither: the one of the layout library */
};

/* An allocator from the game comes first, then a piece of memory from the game. */
static AllocatorType GetAllocatorType(const HBMDataInfoWithAllocator *info) {
    if (info->allocator != NULL) {
        return ALLOCATOR_FROM_GAME;
    }
    return info->mem != NULL ? ALLOCATOR_OWN_HEAP : ALLOCATOR_FROM_LAYOUT;
}

extern "C" {
HomeButton *getInstance__Q210homebutton10HomeButtonFv(void);
void deleteInstance__Q210homebutton10HomeButtonFv(void);

extern MEMAllocator *HBMBase_spAllocator;           /* the allocator in use */
}

/* Deletes the menu, and its heap too if the menu had made one. The data of the game outlives the menu, so
   it is fetched first and asked afterwards. */
extern "C" void HBMDelete(void) {
    const HBMDataInfoWithAllocator *info =
        (const HBMDataInfoWithAllocator *)getInstance__Q210homebutton10HomeButtonFv()->getHBMDataInfo();

    deleteInstance__Q210homebutton10HomeButtonFv();
    if (GetAllocatorType(info) == ALLOCATOR_OWN_HEAP) {
        MEMDestroyExpHeap((MEMHeapHandle)HBMBase_spAllocator->heap);
    }
}
