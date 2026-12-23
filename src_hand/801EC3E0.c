typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;
void OSUnlockMutex(OSMutex *mutex);

/* Gives the lock of the sound library back. */
void Sdy_Unlock(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
