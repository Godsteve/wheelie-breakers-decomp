void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
extern void *gSoundManager;

/* Asks for an announcer line. Less important lines are dropped while the announcer is speaking; important ones
 * interrupt him. */
void RaceVoice_RequestNavi(RaceVoice *self, s32 kind, s32 naviNo, s32 variant) {
    s32 isImportant;
    s32 isResult;

    isImportant = 0;
    /* Important kinds. */
    if (kind == 4 || kind == 6 || kind == 0xF || kind == 0xE || kind == 5) {
        isImportant = 1;
    }
    isResult = 0;
    /* Kind 7 is never dropped, but does not interrupt either. */
    if (kind == 7) {
        isResult = 1;
    }
    if ((self->naviHandle != NULL || self->naviRequest != 0) && !isImportant && !isResult) {
        return;
    }
    /* These three important lines cannot be interrupted. */
    if (isImportant && self->naviHandle != NULL && (self->naviPlaying == 4 || self->naviPlaying == 5 || self->naviPlaying == 6)) {
        return;
    }
    if (self->unk1E6[1] != 0 && !isImportant && !isResult) {
        return;
    }
    if (isImportant && self->naviHandle != NULL && self->naviPlaying != 7) {
        /* Cut the current line off within 5 frames. */
        SoundManager_Stop(gSoundManager, &self->naviHandle, 5);
        self->naviHandle = NULL;
    }
    self->naviRequest = kind;
    self->naviArg0 = naviNo;
    self->naviArg1 = variant;
    self->naviArg2 = 0;
}
