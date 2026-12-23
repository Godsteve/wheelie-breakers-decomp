extern void *gSoundManager;
s32 SoundManager_GetStatus(void *manager, void **handle);
void SoundManager_Prepare(void *manager, s32 soundId, void **handle, s32 loop, s32 playParam);

/* Returns 1 when the prepared line can be played, or when none was asked for. If preparing has failed or
 * stopped, it is started again. */
s32 RaceVoice_IsPreparedLineReady(RaceVoice *self) {
    s32 status;

    if (self->prepared != 0) {
        status = SoundManager_GetStatus(gSoundManager, &self->preparedHandle);
        /* 2 = ready; 0 = no sound there, prepare it again. 4 is tested too, but SoundManager_GetStatus never returns it. */
        if (status == 2) {
            return 1;
        }
        if (status == 0 || status == 4) {
            SoundManager_Prepare(gSoundManager, self->naviIds[0], &self->preparedHandle, 0, 0);
        }
        return 0;
    }
    return 1;
}
