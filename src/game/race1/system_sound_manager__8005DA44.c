/* game/race1/system_sound_manager__8005DA44.c: SoundManager_IsHandleSlotPlaying. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005DA44 size 0xFC likely: status of the slot of a handle | live: ran only where expected */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);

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

static inline s32 SoundManager_IsGroupReady(SoundManager *self) {
    if (self->groupReady == 0) {
        if (SoundManager_IsSystemReady(self)) {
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

/* Returns 1 while the sound of this handle is playing. A sound that has ended is also stopped in the library. */
s32 SoundManager_IsHandleSlotPlaying(SoundManager *self, s32 *handle) {
    s32 status;
    s32 playing;

    if (SoundManager_IsGroupReady(self)) {
        status = Sdy_IsPlaying(*handle);
        /* States 0 and 5 mean that it no longer plays. */
        if (status == 5 || status == 0) {
            Sdy_Stop(*handle, 0);
        }
        playing = 0;
        if (status != 0 && status != 5) {
            playing = 1;
        }
        return playing;
    }
    return 0;
}
