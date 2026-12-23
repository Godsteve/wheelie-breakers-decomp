/* lib/libs/sound_sdy_play_3__801EC3D4.c: Sdy_Lock. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EC3D4 size 0xC likely: locks sdy mutex */
#include "wb/libs.h"

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);

/* Takes the lock that protects all calls of the sound library. */
void Sdy_Lock(void) {
    OSLockMutex(&Sdy_Mutex);
}
