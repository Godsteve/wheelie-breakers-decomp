/* lib/libs/nw4r_snd_snd_basicplayer.c  0x801FB3FC-0x801FB49C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
f32 nw4r_snd_BasicPlayer_GetFxSend(s32 arg0, s32 arg1);
f32 nw4r_snd_BasicPlayer_GetRemoteFxSend(s32 arg0, s32 arg1);
f32 nw4r_snd_BasicPlayer_GetRemoteOutVolume(s32 arg0, s32 arg1);
f32 nw4r_snd_BasicPlayer_GetRemoteSend(s32 arg0, s32 arg1);
void nw4r_snd_BasicPlayer_SetFxSend(s32 arg0, s32 arg1, f32 farg0);
void nw4r_snd_BasicPlayer_SetRemoteOutVolume(s32 arg0, s32 arg1, f32 farg0);
s32 nw4r_snd_BasicPlayer_dtor(s32 arg0, s32 arg1);

/* 801FB3FC size 0x10 likely: vtable 802A2E38, object order */
void nw4r_snd_BasicPlayer_SetFxSend(s32 arg0, s32 arg1, f32 farg0) {
    M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x30) = farg0;
}

/* 801FB40C size 0x10 likely: vtable 802A2E38, object order */
f32 nw4r_snd_BasicPlayer_GetFxSend(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x30);
}

/* 801FB41C size 0x10 likely: vtable 802A2E38, object order */
void nw4r_snd_BasicPlayer_SetRemoteOutVolume(s32 arg0, s32 arg1, f32 farg0) {
    M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x3C) = farg0;
}

/* 801FB42C size 0x10 likely: vtable 802A2E38, object order */
f32 nw4r_snd_BasicPlayer_GetRemoteOutVolume(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x3C);
}

/* 801FB43C size 0x10 likely: vtable 802A2E38, object order */
f32 nw4r_snd_BasicPlayer_GetRemoteSend(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x4C);
}

/* 801FB44C size 0x10 likely: vtable 802A2E38, object order */
f32 nw4r_snd_BasicPlayer_GetRemoteFxSend(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), f32 *, 0x5C);
}

/* 801FB45C size 0x40 likely: vtable 802A2E38, object order */
s32 nw4r_snd_BasicPlayer_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
