/* lib/libs/sound_sdy_play_3__801EC3E0.c: Sdy_Unlock. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EC3E0 size 0xC likely: unlocks sdy mutex */
#include "wb/libs.h"

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;
void OSUnlockMutex(OSMutex *mutex);

/* Gives the lock of the sound library back. */
void Sdy_Unlock(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
