/* lib/libs/nw4r_snd_snd_axfximpl.c  0x801FA534-0x801FA5E0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 CreateHeap__Q44nw4r3snd6detail8AxfxImplFPvUl(s32 *arg0, s32 arg1, s32 arg2);
void DestroyHeap__Q44nw4r3snd6detail8AxfxImplFv(s32 *arg0);
u32 MEMCreateFrmHeapEx(s32 arg0, s32 arg1, s32 arg2);
s32 MEMDestroyFrmHeap(s32 arg0);

/* 801FA534 size 0x68 likely: AXFX alloc hook helpers, object order */
s32 CreateHeap__Q44nw4r3snd6detail8AxfxImplFPvUl(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    if ((arg1 == 0) || (arg2 == 0)) {
        *arg0 = 0;
        return 0;
    }
    temp_r3 = MEMCreateFrmHeapEx(arg1, arg2, 0);
    *arg0 = temp_r3;
    return temp_r3 != 0;
}

/* 801FA59C size 0x44 likely: AXFX alloc hook helpers, object order */
void DestroyHeap__Q44nw4r3snd6detail8AxfxImplFv(s32 *arg0) {
    s32 temp_r0;

    temp_r0 = *arg0;
    if (temp_r0 != 0) {
        MEMDestroyFrmHeap(temp_r0);
        *arg0 = 0;
    }
}
