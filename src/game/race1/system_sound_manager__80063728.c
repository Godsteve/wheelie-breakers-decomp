/* game/race1/system_sound_manager__80063728.c: SoundManager_SetSoundAreaListenerPos. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80063728 size 0x24 tested: per listener position | live: field = camera position; off: old position stays */
#include "wb/race1.h"

typedef struct SoundAreaListener {
    /* 0x00 */ u8 used;
    /* 0x04 */ RaceVec3 pos;
} SoundAreaListener; /* size 0x10 */
typedef struct SoundManagerListeners {
    u8 unk0[0xC40];
    /* 0xC40 */ SoundAreaListener listeners[4];
} SoundManagerListeners;

/* Stores the position of one sound area listener. */
void SoundManager_SetSoundAreaListenerPos(SoundManagerListeners *self, s32 listener, const RaceVec3 *pos) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z;

    self->listeners[listener].pos.x = x;
    z = pos->z;
    self->listeners[listener].pos.y = y;
    self->listeners[listener].pos.z = z;
}
