typedef struct SoundArea {
    s32 hitIndex[2];
} SoundArea;
typedef struct SoundAreaSet {
    /* 0x00 */ u8 active;
    /* 0x04 */ f32 volume;
    /* 0x08 */ s32 areas[34];
} SoundAreaSet; /* size 0x90 */
typedef struct SoundAreaVoice {
    /* 0x00 */ u8 used;
    u8 pad[0xF];
} SoundAreaVoice; /* size 0x10 */
typedef struct SoundManagerAreas {
    u8 unk0[0xB1C];
    /* 0xB1C */ s32 areaCount;
    /* 0xB20 */ SoundAreaSet sets[2];
    /* 0xC40 */ SoundAreaVoice voices[4];
} SoundManagerAreas;

/* Empties the two sets of sound areas and marks the 4 listeners of the areas as unused. */
void SoundManager_ClearSoundAreas(SoundManagerAreas *self) {
    s32 i, j;

    self->areaCount = 0;
    for (i = 0; i < 2; i++) {
        self->sets[i].active = 0;
        self->sets[i].volume = 0.0f;
        /* 34 words: the number of areas, the 32 area pointers and the first word behind them. */
        for (j = 0; j < 34; j++) {
            self->sets[i].areas[j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        self->voices[i].used = 0;
    }
}
