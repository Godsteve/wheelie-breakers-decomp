/* game/race1/system_sound_manager_part11.c  0x8006383C-0x80063878. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 8006383C size 0x3C tested: fills one +0xDE4 entry | live: field = position of the racer whose engine it is */
typedef struct EngineSoundEx {
    /* 0x00 */ u8 active;
    u8 unk1[0xB];
    /* 0x0C */ s32 engineType;
    /* 0x10 */ f32 rpmRate;
    /* 0x14 */ f32 throttle;
    /* 0x18 */ s32 racerNo;
    /* 0x1C */ RaceVec3 pos;
} EngineSoundEx; /* size 0x28 */
typedef struct SoundManagerEngines {
    u8 unk0[0xDE4];
    /* 0xDE4 */ EngineSoundEx engineSounds[8];
} SoundManagerEngines;

/* Stores the current engine values of one bike (engine type, rpm rate, throttle, racer number, position) and
 * marks its engine sound as active. */
void SoundManager_SetEngineSound(SoundManagerEngines *self, s32 bikeNo, s32 engineType, const RaceVec3 *pos, s32 racerNo, f32 rpmRate, f32 throttle) {
    self->engineSounds[bikeNo].active = 1;
    self->engineSounds[bikeNo].engineType = engineType;
    self->engineSounds[bikeNo].rpmRate = rpmRate;
    self->engineSounds[bikeNo].throttle = throttle;
    self->engineSounds[bikeNo].racerNo = racerNo;
    self->engineSounds[bikeNo].pos.x = pos->x;
    self->engineSounds[bikeNo].pos.y = pos->y;
    self->engineSounds[bikeNo].pos.z = pos->z;
}
