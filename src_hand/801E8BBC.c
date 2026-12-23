typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;

/* Returns the lock that protects all calls of the sound library. */
OSMutex *Sdy_GetMutex(void) {
    return &Sdy_Mutex;
}
