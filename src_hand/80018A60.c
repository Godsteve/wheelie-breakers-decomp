extern u8 g_dvdMutex[];
extern s32 g_dvdStatus;
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
s32 DVDGetDriveStatus(void);
void OSSleepTicks(s64 ticks);

/* Thread that asks for the state of the disc drive about every 16 ms and stores it in g_dvdStatus. The slow
 * question is kept out of the main loop this way. */
void *FileManager_ThreadMain(void *arg) {
    while (1) {
        if (OSTryLockMutex(g_dvdMutex)) {
            g_dvdStatus = DVDGetDriveStatus();
            OSUnlockMutex(g_dvdMutex);
        }
        /* 0x800000F8 holds the bus clock; a quarter of it is the timer clock, so this is 16 ms. */
        OSSleepTicks((s64)16 * (*(u32 *)0x800000F8 / 4 / 1000));
    }
}
