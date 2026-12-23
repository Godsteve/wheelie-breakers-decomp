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
