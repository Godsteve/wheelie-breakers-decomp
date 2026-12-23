/* lib/libs/nw4r_snd_snd_playerheap.c  0x802014FC-0x8020155C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Alloc__Q44nw4r3snd6detail10PlayerHeapFUl(void *arg0, s32 arg1);
s32 Create__Q44nw4r3snd6detail10PlayerHeapFPvUl(void *arg0, s32 arg1, s32 arg2);

/* 802014FC size 0x30 likely: vtable 802A31A0, object order */
s32 Create__Q44nw4r3snd6detail10PlayerHeapFPvUl(void *arg0, s32 arg1, s32 arg2) {
    u32 temp_r0;
    u32 temp_r4;

    temp_r4 = arg2 + arg1;
    temp_r0 = (arg1 + 0x1F) & 0xFFFFFFE0;
    if (temp_r0 > temp_r4) {
        return 0;
    }
    M2C_FIELD(arg0, u32 *, 0xC) = temp_r0;
    M2C_FIELD(arg0, u32 *, 0x10) = temp_r4;
    M2C_FIELD(arg0, u32 *, 0x14) = temp_r0;
    return 1;
}

/* 8020152C size 0x30 likely: vtable 802A31A0, object order */
s32 Alloc__Q44nw4r3snd6detail10PlayerHeapFUl(void *arg0, s32 arg1) {
    s32 temp_r5;
    u32 temp_r4;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x14);
    temp_r4 = arg1 + temp_r5;
    if (temp_r4 > (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((temp_r4 + 0x1F) & 0xFFFFFFE0);
    return temp_r5;
}
