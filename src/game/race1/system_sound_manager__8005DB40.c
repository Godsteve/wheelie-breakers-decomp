/* game/race1/system_sound_manager__8005DB40.c: SoundManager_StopAll. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005DB40 size 0x184 tested: stops all slots | live: off: slots remain */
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

/* Stops all sounds at once and empties the 96 sound slots. */
void SoundManager_StopAll(SoundManager *self) {
    s32 i;

    if (SoundManager_IsGroupReady(self)) {
        Sdy_StopAll();
        for (i = 0; i < 96; i++) {

            /* Standard values of an empty slot. */
            self->slots[i].handle = 0;
            self->slots[i].used = 0;
            self->slots[i].paused = 0;
            self->slots[i].volume = 1.0f;
            self->slots[i].pitch = 1.0f;
            self->slots[i].category = 0;
            self->slots[i].mode13 = 0;
            self->slots[i].isVoice = 0;
        }
    }
}
