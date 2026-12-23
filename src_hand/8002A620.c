extern void *gSoundManager;
extern const f32 lbl_803B2FA8;
void RacerDuel_HideMessage(RacerDuel *duel, s32 message);
void RacerDuel_ShowMessage(RacerDuel *duel, s32 message);
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 enable);

/* Turns the bike around to drive backward or forward again. The half turn takes 30 frames. Nothing happens
 * while flag 1 is set or a turn is still running. */
void Racer_ToggleBackward(Racer *self, s8 direction) {
    if (!(self->flags & 1) && self->turnTimer == 0) {
        /* Flag 0x20000 = driving backward; message 8 is switched on and off with it, but has no notice on the display. */
        if (self->flags & 0x20000) {
            self->flags &= ~0x20000;
            RacerDuel_HideMessage(self->duel, 8);
        } else {
            self->flags |= 0x20000;
            RacerDuel_ShowMessage(self->duel, 8);
        }
        /* unk510 keeps the side of the turn. */
        self->unk510[0] = direction;
        self->turnTimer = 30;
        if (self->raceManager->soundEnabled && self->sound558 == 0 && self->soundEnabled) {
            /* Sound of the turn; in a tunnel it gets reverb. */
            SoundManager_Play3D(gSoundManager, 0x420, &self->pos, &self->sound558, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &self->sound558, 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->sound558, 0);
            }
        }
    }
}
