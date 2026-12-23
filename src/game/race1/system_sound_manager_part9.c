/* game/race1/system_sound_manager_part9.c  0x800636A8-0x80063728. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void SoundManager_SetSoundAreaListenerEnable(s32 arg0, s32 arg1, s8 arg2);

/* 800636A8 size 0x70 likely: stores the count for area sounds | live: ran only where expected */
typedef struct SoundAreaListener {
    /* 0x00 */ u8 used;
    /* 0x04 */ RaceVec3 pos;
} SoundAreaListener; /* size 0x10 */
typedef struct SoundManagerListeners {
    u8 unk0[0xC3C];
    /* 0xC3C */ u32 listenerCount;
    /* 0xC40 */ SoundAreaListener listeners[4];
} SoundManagerListeners;

/* Sets how many of the 4 sound area listeners are in use. */
void SoundManager_SetSoundAreaListenerCount(SoundManagerListeners *self, u32 count) {
    u32 i;

    self->listenerCount = count;
    for (i = 0; i < 4; i++) {
        if (i < count) {
            self->listeners[i].used = 1;
        } else {
            self->listeners[i].used = 0;
        }
    }
}

/* 80063718 size 0x10 likely: per listener flag | live: ran only where expected */
void SoundManager_SetSoundAreaListenerEnable(s32 arg0, s32 arg1, s8 arg2) {
    M2C_FIELD((arg0 + (arg1 * 0x10)), s8 *, 0xC40) = arg2;
}
