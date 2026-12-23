/* lib/libs/nw4r_snd_snd_playerheap_part2.c  0x802015E4-0x80201608. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void AttachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(void *arg0, s32 arg1);
void DetachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(void *arg0);
s32 GetFreeSize__Q44nw4r3snd6detail10PlayerHeapCFv(void *arg0);

/* 802015E4 size 0x10 likely: vtable 802A31A0, object order */
s32 GetFreeSize__Q44nw4r3snd6detail10PlayerHeapCFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10) - M2C_FIELD(arg0, s32 *, 0x14);
}

/* 802015F4 size 0x8 likely: vtable 802A31A0, object order */
void AttachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

/* 802015FC size 0xC likely: vtable 802A31A0, object order */
void DetachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
