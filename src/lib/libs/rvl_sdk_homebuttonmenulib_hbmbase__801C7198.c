/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase__801C7198.c: HBMCreate. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7198 size 0x128 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

u32 MEMCreateExpHeapEx(s32 arg0, s32 arg1, s32 arg2);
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
void createInstance__Q210homebutton10HomeButtonFPC11HBMDataInfo(const HBMDataInfo *info);
HomeButton *getInstance__Q210homebutton10HomeButtonFv(void);
void create__Q210homebutton10HomeButtonFv(HomeButton *menu);

extern MEMAllocator sAllocator;                     /* the menu's own allocator */
extern MEMAllocator *HBMBase_spAllocator;           /* the one in use */
}

/* Creates the menu. First it settles where its memory comes from; menu and layout library use the same source. */
extern "C" void HBMCreate(const HBMDataInfoWithAllocator *info) {
    if (GetAllocatorType(info) == ALLOCATOR_OWN_HEAP) {
        MEMInitAllocatorForExpHeap(&sAllocator, MEMCreateExpHeapEx(info->mem, info->memSize, 0), 32);
        HBMBase_spAllocator = &sAllocator;
    }

    switch (GetAllocatorType(info)) {
    case ALLOCATOR_FROM_GAME:
        nw4hbm::lyt::Layout::SetAllocator(info->allocator);
        HBMBase_spAllocator = info->allocator;
        break;
    case ALLOCATOR_OWN_HEAP:
        nw4hbm::lyt::Layout::SetAllocator(HBMBase_spAllocator);
        break;
    case ALLOCATOR_FROM_LAYOUT:
        HBMBase_spAllocator = nw4hbm::lyt::Layout::GetAllocator();
        break;
    }

    createInstance__Q210homebutton10HomeButtonFPC11HBMDataInfo(info);
    create__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}
