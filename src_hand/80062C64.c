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
