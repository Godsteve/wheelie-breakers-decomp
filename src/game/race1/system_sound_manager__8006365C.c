/* game/race1/system_sound_manager__8006365C.c: SoundManager_AddSoundArea. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8006365C size 0x4C likely: appends an area pointer | live: ran only where expected */
#include "wb/race1.h"

typedef struct SoundAreaSet {
    /* 0x00 */ u8 active;
    /* 0x04 */ f32 volume;
    /* 0x08 */ s32 areaCount;
    /* 0x0C */ void *areas[32];
    u8 unk8C[0x4];
} SoundAreaSet; /* size 0x90 */
typedef struct SoundManagerAreas {
    u8 unk0[0xB20];
    /* 0xB20 */ SoundAreaSet sets[2];
} SoundManagerAreas;
typedef struct SoundAreaDef {
    s32 unk0;
    s16 kind;
} SoundAreaDef;

/* Adds a sound area to one of the two sets: kind 0 goes to the first, every other kind to the second. Returns 0
 * when that set already has 32 areas. */
s32 SoundManager_AddSoundArea(SoundManagerAreas *self, SoundAreaDef *area) {
    s32 setNo = area->kind != 0;

    if (self->sets[setNo].areaCount < 32) {
        self->sets[setNo].areas[self->sets[setNo].areaCount] = area;
        self->sets[setNo].areaCount++;
        return 1;
    }
    return 0;
}
