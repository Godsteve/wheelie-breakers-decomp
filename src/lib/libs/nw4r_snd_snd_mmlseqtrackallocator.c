/* lib/libs/nw4r_snd_snd_mmlseqtrackallocator.c  0x802013B8-0x80201408. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 CountImpl__Q44nw4r3snd6detail8PoolImplCFv(s32 **arg0);
M2C_UNK DestroyImpl__Q44nw4r3snd6detail8PoolImplFPvUl(s32);
void __dl__FPv(s32 arg0);
void nw4r_snd_MmlSeqTrackAllocator_Destroy(s32 arg0);
void nw4r_snd_MmlSeqTrackAllocator_GetAllocatableTrackCount(s32 arg0);
s32 nw4r_snd_MmlSeqTrackAllocator_dtor(s32 arg0, s32 arg1);

/* 802013B8 size 0x8 likely: vtable 802A3188 slot order */
void nw4r_snd_MmlSeqTrackAllocator_Destroy(s32 arg0) {
    DestroyImpl__Q44nw4r3snd6detail8PoolImplFPvUl(arg0 + 8);
}

/* 802013C0 size 0x8 likely: vtable 802A3188 slot order */
void nw4r_snd_MmlSeqTrackAllocator_GetAllocatableTrackCount(s32 arg0) {
    CountImpl__Q44nw4r3snd6detail8PoolImplCFv(arg0 + 8);
}

/* 802013C8 size 0x40 likely: vtable 802A3188 slot order */
s32 nw4r_snd_MmlSeqTrackAllocator_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
