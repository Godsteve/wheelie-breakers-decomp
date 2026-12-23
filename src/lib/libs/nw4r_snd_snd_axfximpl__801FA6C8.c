/* lib/libs/nw4r_snd_snd_axfximpl__801FA6C8.c: Free__Q44nw4r3snd6detail8AxfxImplFPv. Belongs to lib/libs/nw4r_snd_snd_axfximpl.c, kept apart because its declarations differ from its neighbours'. */
/* 801FA6C8 size 0x38 likely: AXFX alloc hook helpers, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
typedef unsigned long ulong;     /* the library's own 32-bit type; it is part of the symbol names */

extern "C" {
void AXFXGetHooks(void* (**alloc)(ulong size), void (**free)(void* block));
void AXFXSetHooks(void* (*alloc)(ulong size), void (*free)(void* block));
void* MEMAllocFromFrmHeapEx(void* heap, u32 size, s32 align);
void MEMFreeToFrmHeap(void* heap, int mode);
}

namespace nw4r {
namespace snd {
namespace detail {

/* Gives the system's sound effects memory from the sound library's heap: while an effect
   starts or stops, its allocation calls are led to the functions below. */
class AxfxImpl {
public:
    void HookAlloc(void* (**alloc)(ulong size), void (**free)(void* block));

    static void* Alloc(ulong size);
    static void Free(void* block);

    void* mHeap;                    // 0x0
    u32 mAllocCount;                // 0x4

    static AxfxImpl* mCurrentFx;
    static u32 mAllocatedSize;
};

#define FREE_ALL 3      /* from both ends of the heap */

/* A frame heap cannot give back single blocks, so the blocks are only counted
   and the heap is emptied together with the last one. */
void AxfxImpl::Free(void* block) {
    if (mCurrentFx->mAllocCount != 0) {
        mCurrentFx->mAllocCount--;
    }
    if (mCurrentFx->mAllocCount == 0) {
        MEMFreeToFrmHeap(mCurrentFx->mHeap, FREE_ALL);
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
