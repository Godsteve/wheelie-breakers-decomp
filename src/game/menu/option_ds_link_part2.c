/* game/menu/option_ds_link_part2.c  0x80106FC0-0x801071A0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 DsLink_GetState(s32 *arg0);
void DsLink_Setup(s32 *arg0);
void DsLink_StartThread(DsLink *self);
void *DsLink_ThreadMain(void *arg);
void DsLink_ctor(void);
s32 DsLink_dtor(DsLink *self, s32 arg1);
s32 OSCreateThread(void *thread, void *(*func)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(void *thread);
void __dl__FPv(s32 arg0);
extern s32 *gDsLink;
extern s32 gDsLinkRequest;
extern u8 gDsLinkThreadStack[0x1000];

/* 80106FC0 size 0x4 guess: empty, creator passes 0x328 bytes | live: ran only where expected */
void DsLink_ctor(void) {

}

/* 80106FC4 size 0x40 proven: clears global then delete */
s32 DsLink_dtor(DsLink *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 80107004 size 0x10 tested: stores the object in lbl_803B2038 | live: one call after the ctor: gDsLink = the object, state 0 */
void DsLink_Setup(s32 *arg0) {
    gDsLink = arg0;
    *arg0 = 0;
}

/* 80107014 size 0x64 proven: thread create and resume, stack 0x1000 */
/* Starts the thread for the DS link with no open request. The stack grows downwards, so its end address is
 * given; 16 is the priority of the thread. */
void DsLink_StartThread(DsLink *self) {
    gDsLinkRequest = 0;
    OSCreateThread(self->thread, DsLink_ThreadMain, NULL, gDsLinkThreadStack + sizeof(gDsLinkThreadStack), sizeof(gDsLinkThreadStack), 16, 1);
    OSResumeThread(self->thread);
}

/* 80107078 size 0x8C tested: request word lbl_803B203C = 2 and short sleep | live: called after the send: the thread ends the link, state 8 */
typedef long long OSTime;
extern u8 gDsLinkMutex[0x18];
extern s32 gDsLinkRequest; /* read by the link thread: 1 send, 2 stop */
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
void OSSleepTicks(OSTime ticks);

#define OS_TIMER_CLOCK (*(u32 *)0x800000F8 / 4)
#define OSMillisecondsToTicks(ms) ((OSTime)(OS_TIMER_CLOCK / 1000) * (ms))

/* Asks the DS link thread to stop (request 2). Waits until the lock is free, trying again every 2 milliseconds,
 * but does not wait for the thread to end. */
void DsLink_RequestStop(DsLink *self) {
    while (1) {
        if (OSTryLockMutex(gDsLinkMutex)) {
            gDsLinkRequest = 2;
            OSUnlockMutex(gDsLinkMutex);
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(2));
    }
}

/* 80107104 size 0x8 proven: returns state +0 */
s32 DsLink_GetState(s32 *arg0) {
    return *arg0;
}

/* 8010710C size 0x94 tested: data and size to +320/+324, request 1 | live: called after the faked connect with data and size 4: +320/+324 set, request 1, the data go out and the send callback comes */
typedef long long OSTime;
extern u8 gDsLinkMutex[0x18];
extern s32 gDsLinkRequest; /* read by the link thread: 1 send, 2 stop */
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
void OSSleepTicks(OSTime ticks);

#define OS_TIMER_CLOCK (*(u32 *)0x800000F8 / 4)
#define OSMillisecondsToTicks(ms) ((OSTime)(OS_TIMER_CLOCK / 1000) * (ms))

/* Asks the DS link thread to send data (request 1). Waits until the lock is free, trying again every 2
 * milliseconds. The data must stay in memory, because only its address is kept. */
void DsLink_RequestSend(DsLink *self, const void *data, u32 dataSize) {
    self->data = data;
    self->dataSize = dataSize;
    while (1) {
        if (OSTryLockMutex(gDsLinkMutex)) {
            gDsLinkRequest = 1;
            OSUnlockMutex(gDsLinkMutex);
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(2));
    }
}
