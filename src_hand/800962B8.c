extern void *gSoundManager;
u64 OSGetTime(void);
void SoundManager_SetCategoryVolume(void *self, s32 category, s32 frames, f32 volume);

/* Makes a save slot the active one, sets the volumes stored in it and starts counting its play time from now. */
void GameData_SelectSlot(GameData *self, s32 slot) {
    s32 i;
    s32 offset;

    self->activeSlot = &self->slots[slot];
    offset = 0;
    for (i = 0; i < 3; i++, offset += 2) {
        /* At +0x910 are the volumes of effects, music and voice, 1 to 10. */
        SoundManager_SetCategoryVolume(gSoundManager, i + 3, 0, *(s16 *) ((u8 *) self->activeSlot + offset + 0x910) / 10.0f);
    }
    *(u64 *) &self->clockHi = OSGetTime();
}
