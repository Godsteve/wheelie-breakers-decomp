/* game/race1/system_sound_manager_part8.c  0x80062C64-0x80062EC4. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 80062C64 size 0x120 likely: clears 24 x 0x1C entries at +0x79C | live: ran only where expected */
typedef struct LoopSoundEx {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ RaceVec3 pos;
} LoopSoundEx; /* size 0x1C */
typedef struct SoundManagerLoops {
    u8 unk0[0x798];
    /* 0x798 */ s32 loopSoundCount;
    /* 0x79C */ LoopSoundEx loopSounds[32];
} SoundManagerLoops;

/* Empties the list of up to 32 looping sounds that are placed on the course. */
void SoundManager_ClearLoopSounds(SoundManagerLoops *self) {
    s32 i;

    self->loopSoundCount = 0;
    for (i = 0; i < 32; i++) {
        self->loopSounds[i].handle = 0;
        self->loopSounds[i].pos.x = self->loopSounds[i].pos.y = self->loopSounds[i].pos.z = 0.0f;
    }
}

/* 80062D84 size 0x140 likely: clears the area blocks at +0xB1C | live: ran only where expected */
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
