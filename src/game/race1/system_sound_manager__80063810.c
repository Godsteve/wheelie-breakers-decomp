/* game/race1/system_sound_manager__80063810.c: SoundManager_SetEngineListenerPos. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80063810 size 0x2C tested: writes +0xDA8 | live: field = racer position; off: old position stays */
#include "wb/race1.h"

typedef struct EngineListener {
    /* 0x00 */ u8 used;
    /* 0x04 */ RaceVec3 pos;
} EngineListener; /* size 0x10 */
typedef struct SoundManagerListeners {
    u8 unk0[0xDA4];
    /* 0xDA4 */ EngineListener listeners[4];
} SoundManagerListeners;

/* Stores the position of one engine sound listener and marks it as used. */
void SoundManager_SetEngineListenerPos(SoundManagerListeners *self, s32 listener, const RaceVec3 *pos) {
    self->listeners[listener].used = 1;
    self->listeners[listener].pos.x = pos->x;
    self->listeners[listener].pos.y = pos->y;
    self->listeners[listener].pos.z = pos->z;
}
