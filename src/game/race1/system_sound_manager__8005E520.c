/* game/race1/system_sound_manager__8005E520.c: SoundManager_SetListener. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005E520 size 0x184 tested: stores listener matrix | live: off: listener position frozen */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
/* place and direction the sounds are heard from, one for each player */
typedef struct SoundListener {
    VEC3 pos; /* 0x0 in front of the camera */
    VEC3 direction; /* 0xC */
    VEC3 up; /* 0x18 */
    u8 unk24[0x4];
} SoundListener; /* size 0x28 */
typedef struct SoundManagerEx {
    u8 unk0[0x781];
    u8 systemReady; /* 0x781 */
    u8 unk782[0x57E];
    f32 listenerDistance; /* 0xD00 */
    SoundListener listeners[1]; /* 0xD04 number of them not known */
} SoundManagerEx;
extern "C" {
s32 Sdy_IsReady(void);
void Sdy_SetListener(s32 listener, VEC3 pos, VEC3 direction, VEC3 up);

static inline s32 SoundManager_IsSystemReady(SoundManagerEx *self) {
    if (self->systemReady == 0) {
        if (Sdy_IsReady() == 0) {
            return 0;
        }
        self->systemReady = 1;
    }
    return 1;
}

/* Sets position, viewing direction and up vector of one 3D sound listener. The copy kept in the manager is
 * moved forward along the direction by listenerDistance; the sound library gets the position without that
 * shift. */
void SoundManager_SetListener(SoundManagerEx *self, s32 listener, const VEC3 *pos, const VEC3 *direction, const VEC3 *up) {
    if (SoundManager_IsSystemReady(self)) {
        SoundListener *entry = &self->listeners[listener];
        VEC3 sdyPos;
        sdyPos = *pos;
        VEC3 sdyDirection;
        sdyDirection = *direction;
        VEC3 sdyUp;
        sdyUp = *up;
        /* Stored position: a little in front of the given one. */
        entry->pos = *pos + *direction * self->listenerDistance;
        entry->direction = *direction;
        entry->up = *up;
        Sdy_SetListener(listener, sdyPos, sdyDirection, sdyUp);
    }
}
}
#pragma cplusplus reset
