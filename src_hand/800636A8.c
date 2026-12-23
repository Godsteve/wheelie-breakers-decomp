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
