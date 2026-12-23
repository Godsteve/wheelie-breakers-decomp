typedef struct OSSemaphoreHead {
    /* 0x00 */ s32 count;                      /* the list of waiting threads follows */
} OSSemaphoreHead;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);

/* Takes one unit from the semaphore if there is one, but never waits. Returns the count from before; 0 or less
 * means that nothing was taken. */
s32 OSTryWaitSemaphore(OSSemaphoreHead *semaphore) {
    s32 enabled = OSDisableInterrupts();
    s32 count = semaphore->count;

    if (count > 0) {
        semaphore->count = count - 1;
    }
    OSRestoreInterrupts(enabled);
    return count;
}
