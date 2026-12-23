typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);

/* Takes the lock that protects all calls of the sound library. */
void Sdy_Lock(void) {
    OSLockMutex(&Sdy_Mutex);
}
