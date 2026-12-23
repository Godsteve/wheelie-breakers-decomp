/* lib/sdk/rvl_axfx_axfxhooks.c  0x801461D4-0x8014620C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void AXFXGetHooks(s32 *arg0, s32 *arg1);
void AXFXSetHooks(s32 arg0, s32 arg1);
void *OSAllocFromHeap(s32 arg0, s32 arg1);
void OSFreeToHeap(s32 arg0, s32 arg1);
void __AXFXAlloc(s32 arg0);
extern s32 __AXFXAllocHook;
void __AXFXFree(s32 arg0);
extern s32 __AXFXFreeHook;
extern s32 __OSCurrHeap;

/* 801461D4 size 0xC proven: OSAllocFromHeap(__OSCurrHeap) */
void __AXFXAlloc(s32 arg0) {
    OSAllocFromHeap(__OSCurrHeap, arg0);
}

/* 801461E0 size 0xC proven: OSFreeToHeap(__OSCurrHeap) */
void __AXFXFree(s32 arg0) {
    OSFreeToHeap(__OSCurrHeap, arg0);
}

/* 801461EC size 0xC proven: stores alloc and free */
void AXFXSetHooks(s32 arg0, s32 arg1) {
    __AXFXAllocHook = arg0;
    __AXFXFreeHook = arg1;
}

/* 801461F8 size 0x14 proven: returns alloc and free */
void AXFXGetHooks(s32 *arg0, s32 *arg1) {
    *arg0 = __AXFXAllocHook;
    *arg1 = __AXFXFreeHook;
}
