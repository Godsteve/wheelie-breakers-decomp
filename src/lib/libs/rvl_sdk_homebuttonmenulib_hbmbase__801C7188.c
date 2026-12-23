/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase__801C7188.c: HBMFreeMem__FPv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7188 size 0x10 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct MEMAllocator;
void MEMFreeToAllocator(struct MEMAllocator *allocator, void *block);

/* the allocator the game handed to the Home Button menu */
extern struct MEMAllocator *HBMBase_spAllocator;

/* Gives a block from HBMAllocMem back to the game's allocator. */
void HBMFreeMem__FPv(void *block) {
    MEMFreeToAllocator(HBMBase_spAllocator, block);
}
