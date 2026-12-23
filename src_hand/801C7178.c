/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct MEMAllocator;
void *MEMAllocFromAllocator(struct MEMAllocator *allocator, u32 size);

/* the allocator the game handed to the Home Button menu */
extern struct MEMAllocator *HBMBase_spAllocator;

/* All memory of the Home Button menu comes from the game's own allocator. */
void *HBMAllocMem__FUl(u32 size) {
    return MEMAllocFromAllocator(HBMBase_spAllocator, size);
}
