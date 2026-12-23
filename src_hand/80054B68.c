typedef struct StageSoundArea { s32 used; u8 unk4[0x48]; } StageSoundArea; /* size 0x4C */
typedef struct StageSoundView { u8 unk0[0x2600]; /* 0x2600 */ StageSoundArea soundAreas[10]; } StageSoundView;
extern SoundManager *gSoundManager;

/* Tells the sound manager about the areas of the course that have their own sound. At most ten; unused places
 * are left out. */
void Stage_RegisterSoundAreas(StageSoundView *self) {
    SoundManager *sound = gSoundManager;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->soundAreas[i].used) {
            SoundManager_AddSoundArea(sound, &self->soundAreas[i]);
        }
    }
}
