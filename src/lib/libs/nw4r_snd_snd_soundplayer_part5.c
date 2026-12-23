/* lib/libs/nw4r_snd_snd_soundplayer_part5.c  0x8020BEC4-0x8020C074. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK AttachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(s32, s32);
M2C_UNK Clear__Q44nw4r3snd6detail10PlayerHeapFv(s32);
M2C_UNK DetachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(s32, void *);
M2C_UNK Erase__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8Iterator(void *, s32 *, s32);
s32 GetInstance__Q44nw4r3snd6detail11SoundThreadFv();
M2C_UNK Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(s32, s32 *, void *);
M2C_UNK OSLockMutex(s32);
M2C_UNK OSUnlockMutex(s32);
void detail_AppendPlayerHeap__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10PlayerHeap(s32 arg0, void *arg1);
M2C_UNK nw4r_snd_BasicSound_AttachPlayerHeap(s32, s32);
M2C_UNK nw4r_snd_BasicSound_DetachPlayerHeap(void *, s32);
s32 nw4r_snd_SoundPlayer_detail_AllocPlayerHeap(void *arg0, s32 arg1);
void nw4r_snd_SoundPlayer_detail_FreePlayerHeap(s32 arg0, void *arg1);

/* 8020BEC4 size 0x68 likely: object order, SoundThread mutex around BasicSound lists */
void detail_AppendPlayerHeap__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10PlayerHeap(s32 arg0, void *arg1) {
    s32 sp8;

    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    M2C_FIELD(arg1, s32 *, 8) = arg0;
    sp8 = arg0 + 0x1C;
    Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(arg0 + 0x18, &sp8, arg1 + 0x18);
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
}

/* 8020BF2C size 0xA8 likely: object order, SoundThread mutex around BasicSound lists */
s32 nw4r_snd_SoundPlayer_detail_AllocPlayerHeap(void *arg0, s32 arg1) {
    s32 sp8;
    s32 temp_r31;
    s32 temp_r5;

    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x18) == 0) {
        OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
        return 0;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x1C);
    sp8 = temp_r5;
    temp_r31 = temp_r5 - 0x18;
    Erase__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8Iterator(arg0 + 0x18, &sp8, temp_r5);
    AttachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(temp_r31, arg1);
    nw4r_snd_BasicSound_AttachPlayerHeap(arg1, temp_r31);
    Clear__Q44nw4r3snd6detail10PlayerHeapFv(temp_r31);
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    return temp_r31;
}

/* 8020BFD4 size 0xA0 likely: object order, SoundThread mutex around BasicSound lists */
#define Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode ((M2C_UNK (*)(s32, s32 *, s32))Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode)
void nw4r_snd_SoundPlayer_detail_FreePlayerHeap(s32 arg0, void *arg1) {
    s32 sp8;
    s32 temp_r31;

    OSLockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
    temp_r31 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r31 == 0) {
        OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
        return;
    }
    DetachSound__Q44nw4r3snd6detail10PlayerHeapFPQ44nw4r3snd6detail10BasicSound(temp_r31, arg1);
    nw4r_snd_BasicSound_DetachPlayerHeap(arg1, temp_r31);
    sp8 = arg0 + 0x1C;
    Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(arg0 + 0x18, &sp8, temp_r31 + 0x18);
    OSUnlockMutex(GetInstance__Q44nw4r3snd6detail11SoundThreadFv() + 0x354);
}
#undef Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode
