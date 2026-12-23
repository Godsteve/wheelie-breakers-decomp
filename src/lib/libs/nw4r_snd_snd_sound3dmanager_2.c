/* lib/libs/nw4r_snd_snd_sound3dmanager_2.c  0x802068C4-0x80206900. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u32 CreateImpl__Q44nw4r3snd6detail8PoolImplFPvUlUl(s32 **arg0, s32 arg1, s32 arg2, s32 arg3);
void SetEngine__Q34nw4r3snd14Sound3DManagerFPQ34nw4r3snd13Sound3DEngine(void *arg0, s32 arg1);
s32 Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* 802068C4 size 0x34 likely: vtable 802A32C8, pool of 0x28 byte ambient args */
s32 Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    CreateImpl__Q44nw4r3snd6detail8PoolImplFPvUlUl(arg0 + 8, arg2, arg3, 0x28);
    return 1;
}

/* 802068F8 size 0x8 likely: writes +0x18 */
void SetEngine__Q34nw4r3snd14Sound3DManagerFPQ34nw4r3snd13Sound3DEngine(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
}
