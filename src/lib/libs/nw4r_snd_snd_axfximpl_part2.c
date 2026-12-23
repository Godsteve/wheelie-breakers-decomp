/* lib/libs/nw4r_snd_snd_axfximpl_part2.c  0x801FA634-0x801FA668. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void AXFXSetHooks(s32 arg0, s32 arg1);
s32 RestoreAlloc__Q44nw4r3snd6detail8AxfxImplFPFUl_PvPFPv_v(s32 arg0, s32 arg1, s32 arg2);
extern s32 mAllocatedSize__Q44nw4r3snd6detail8AxfxImpl;
extern s32 mCurrentFx__Q44nw4r3snd6detail8AxfxImpl;

/* 801FA634 size 0x34 likely: AXFX alloc hook helpers, object order */
s32 RestoreAlloc__Q44nw4r3snd6detail8AxfxImplFPFUl_PvPFPv_v(s32 arg0, s32 arg1, s32 arg2) {
    AXFXSetHooks(arg1, arg2);
    mCurrentFx__Q44nw4r3snd6detail8AxfxImpl = 0;
    return mAllocatedSize__Q44nw4r3snd6detail8AxfxImpl;
}
