/* lib/libs/nw4r_snd_snd_axfximpl__801FA5E0.c: HookAlloc__Q44nw4r3snd6detail8AxfxImplFPPFUl_PvPPFPv_v. Belongs to lib/libs/nw4r_snd_snd_axfximpl.c, kept apart because its declarations differ from its neighbours'. */
/* 801FA5E0 size 0x54 likely: AXFX alloc hook helpers, object order */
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

/* Leads the effects' memory calls to this heap. The old hooks are returned so
   that they can be put back afterwards. */
void AxfxImpl::HookAlloc(void* (**alloc)(ulong size), void (**free)(void* block)) {
    AXFXGetHooks(alloc, free);
    AXFXSetHooks(Alloc, Free);
    mCurrentFx = this;
    mAllocatedSize = 0;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
