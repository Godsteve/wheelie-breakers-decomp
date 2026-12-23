/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct MEMAllocator;
void MEMFreeToAllocator(struct MEMAllocator *allocator, void *block);

/* the allocator the game handed to the Home Button menu */
extern struct MEMAllocator *HBMBase_spAllocator;

/* Gives a block from HBMAllocMem back to the game's allocator. */
void HBMFreeMem__FPv(void *block) {
    MEMFreeToAllocator(HBMBase_spAllocator, block);
}
