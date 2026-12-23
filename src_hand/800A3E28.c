extern void *gSoundManager;
void SoundManager_Prepare(void *manager, s32 soundId, void **handle, s32 loop, s32 playParam);

/* Prepares one announcer line in advance, so that it can start without a delay. */
void RaceVoice_PrepareLine(RaceVoice *self, s32 soundId) {
    if (self->prepared == 0) {
        SoundManager_Prepare(gSoundManager, soundId, &self->preparedHandle, 0, 0);
        self->naviIds[0] = soundId;
        self->prepared = 1;
    }
}
