typedef struct VolumeSlot {
    u8 unk0[0x910];
    s16 volume[3]; /* 0x910: 0 to 10 */
} VolumeSlot;
typedef struct GameDataView {
    u8 unk0[0x3200];
    VolumeSlot *slot; /* 0x3200 */
} GameDataView;

extern void *gSoundManager;
void SoundManager_SetCategoryVolume(void *self, s32 category, s32 frames, f32 volume);

/* Sets the three volumes (effects, music, voice) from the save slot. They are stored as 1 to 10. */
void GameData_ApplyVolume(GameDataView *self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        SoundManager_SetCategoryVolume(gSoundManager, i + 3, 0, self->slot->volume[i] / 10.0f);
    }
}
