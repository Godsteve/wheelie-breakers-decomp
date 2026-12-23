/* lib/libs/nw4r_snd_snd_axmanager_2.c  0x801F65B0-0x801F667C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void *Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(s32 *arg0, void *arg1);
s32 GetZeroBufferAddress__Q44nw4r3snd6detail9AxManagerFv(void *arg0);
M2C_UNK Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(s32, s32 *, void *);
s32 OSDisableInterrupts();
M2C_UNK OSRestoreInterrupts(s32);
void RegisterCallback__Q44nw4r3snd6detail9AxManagerFPQ54nw4r3snd6detail9AxManager16CallbackListNodePFv_v(s32 arg0, void *arg1, s32 arg2);
void UnregisterCallback__Q44nw4r3snd6detail9AxManagerFPQ54nw4r3snd6detail9AxManager16CallbackListNode(s32 arg0, s32 arg1);

/* 801F65B0 size 0x8 exact match: NW4R snd object order (alphabetical), behaviour, call structure */
s32 GetZeroBufferAddress__Q44nw4r3snd6detail9AxManagerFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

/* 801F65B8 size 0x6C exact match: NW4R snd object order (alphabetical), behaviour, call structure */
void RegisterCallback__Q44nw4r3snd6detail9AxManagerFPQ54nw4r3snd6detail9AxManager16CallbackListNodePFv_v(s32 arg0, void *arg1, s32 arg2) {
    s32 sp8;
    s32 temp_r3;

    temp_r3 = OSDisableInterrupts();
    M2C_FIELD(arg1, s32 *, 8) = arg2;
    sp8 = arg0 + 0xC;
    Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(arg0 + 8, &sp8, arg1);
    OSRestoreInterrupts(temp_r3);
}

/* 801F6624 size 0x58 exact match: NW4R snd object order (alphabetical), behaviour, call structure */
#define OSDisableInterrupts ((s32 (*)(void))OSDisableInterrupts)
#define OSRestoreInterrupts ((s32 (*)(s32 arg0))OSRestoreInterrupts)
void UnregisterCallback__Q44nw4r3snd6detail9AxManagerFPQ54nw4r3snd6detail9AxManager16CallbackListNode(s32 arg0, s32 arg1) {
    s32 temp_r31;

    temp_r31 = OSDisableInterrupts();
    Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(arg0 + 8, (void *) arg1);
    OSRestoreInterrupts(temp_r31);
}
#undef OSDisableInterrupts
#undef OSRestoreInterrupts
