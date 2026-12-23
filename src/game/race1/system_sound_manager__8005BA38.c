/* game/race1/system_sound_manager__8005BA38.c: SoundManager_IsGroupLoaded. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005BA38 size 0xA0 likely: polls the group load | live: ran only where expected */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);

/* small functions of SoundManager that were built into their callers */
static inline s32 SoundManager_IsSystemReady(SoundManager *self) {
    if (self->systemReady == 0) {
        if (Sdy_IsReady() == 0) {
            return 0;
        }
        self->systemReady = 1;
    }
    return 1;
}

/* Returns 1 when the chosen group of sounds has been loaded. The answer is kept, so the library is asked only
 * until it says yes. */
s32 SoundManager_IsGroupLoaded(SoundManager *self) {

    if (self->groupReady == 0) {
        if (SoundManager_IsSystemReady(self)) {
            /* 0xFF = no group chosen; library state 3 = loaded. */
            if (self->group == 0xFF || Sdy_IsGroupLoading(self->group) != 3) {
                return 0;
            }
            self->groupReady = 1;
        } else {
            return 0;
        }
    }
    return 1;
}
