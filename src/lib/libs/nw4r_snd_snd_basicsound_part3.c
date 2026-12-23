/* lib/libs/nw4r_snd_snd_basicsound_part3.c  0x801FC758-0x801FC7B0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_AttachExternalSoundPlayer(void *arg0, s32 arg1);
void nw4r_snd_BasicSound_AttachPlayerHeap(void *arg0, s32 arg1);
void nw4r_snd_BasicSound_AttachSoundActor(void *arg0, s32 arg1);
void nw4r_snd_BasicSound_AttachSoundPlayer(void *arg0, s32 arg1);
void nw4r_snd_BasicSound_DetachExternalSoundPlayer(void *arg0);
void nw4r_snd_BasicSound_DetachPlayerHeap(void *arg0);
void nw4r_snd_BasicSound_DetachSoundActor(void *arg0);
void nw4r_snd_BasicSound_DetachSoundPlayer(void *arg0);
u8 nw4r_snd_BasicSound_GetVoiceOutCount(void *arg0);

/* 801FC758 size 0x8 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_AttachPlayerHeap(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

/* 801FC760 size 0xC likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_DetachPlayerHeap(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
}

/* 801FC76C size 0x8 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_AttachSoundPlayer(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x10) = arg1;
}

/* 801FC774 size 0xC likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_DetachSoundPlayer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
}

/* 801FC780 size 0x8 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_AttachSoundActor(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
}

/* 801FC788 size 0xC likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_DetachSoundActor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
}

/* 801FC794 size 0x8 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_AttachExternalSoundPlayer(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
}

/* 801FC79C size 0xC likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_DetachExternalSoundPlayer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

/* 801FC7A8 size 0x8 likely: vtable 802A2E60, object order, behaviour */
u8 nw4r_snd_BasicSound_GetVoiceOutCount(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x8D);
}
