#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

/* Starts loading a group of sounds. Nothing happens when a group is ready already or the sound library has not
 * started yet. */
void SoundManager_LoadGroup(SoundManager *self, s32 group) {

    if (self->groupReady == 0) {
        if (SoundManager_IsSystemReady(self)) {
            Sdy_LoadGroup(group);
            self->group = group;
            self->groupReady = 0;
        }
    }
}
