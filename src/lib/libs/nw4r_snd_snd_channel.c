/* lib/libs/nw4r_snd_snd_channel.c  0x801FCC04-0x801FCD04. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u32 CreateImpl__Q44nw4r3snd6detail8PoolImplFPvUlUl(s32 **arg0, s32 arg1, s32 arg2, s32 arg3);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 arg0);
void __dl__FPv(s32 arg0);
void *__dt__Q44nw4r2ut6detail12LinkListImplFv(void *arg0, s32 arg1);
s32 __dt__Q44nw4r3snd6detail14ChannelManagerFv(s32 arg0, s32 arg1);
s32 nw4r_snd_ChannelManager_GetRequiredMemSize(s32 arg0, s32 arg1);
void nw4r_snd_ChannelManager_Setup(void *arg0, s32 arg1, s32 arg2);

/* 801FCC04 size 0x60 likely: object order, envelope/LFO/voice use */
s32 __dt__Q44nw4r3snd6detail14ChannelManagerFv(s32 arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != 0) {
        temp_r3 = arg0 + 4;
        if (temp_r3 != NULL) {
            __dt__Q44nw4r2ut6detail12LinkListImplFv(temp_r3, 0);
        }
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 801FCC64 size 0xC likely: object order, envelope/LFO/voice use */
s32 nw4r_snd_ChannelManager_GetRequiredMemSize(s32 arg0, s32 arg1) {
    return (arg1 + 1) * 0xFC;
}

/* 801FCC70 size 0x94 likely: object order, envelope/LFO/voice use */
void nw4r_snd_ChannelManager_Setup(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    temp_r3 = OSDisableInterrupts();
    if ((s32) M2C_FIELD(arg0, u8 *, 0x10) != 0) {
        OSRestoreInterrupts(temp_r3);
        return;
    }
    M2C_FIELD(arg0, u32 *, 0x14) = CreateImpl__Q44nw4r3snd6detail8PoolImplFPvUlUl((s32 **) arg0, arg1, arg2, 0xFC);
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1C) = arg2;
    M2C_FIELD(arg0, u8 *, 0x10) = 1U;
    OSRestoreInterrupts(temp_r3);
}
