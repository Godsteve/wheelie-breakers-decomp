extern void *gSoundManager;
extern const f32 lbl_803B2FA8;
void RacerDuel_SetDownFlags(RacerDuel *duel);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
void *Effect_dtor(Effect *effect, s16 inCharge);
void Racer_SetTireEffect(Racer *self, s32 slot, s32 type);
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 enable);
void RaceManager_OnPlayerDown(RaceManager *manager);

/* Knocks the racer down. It sets the down flags and a timer of 300 frames. With silent set, the effect, the
 * sound and the message to the race manager are left out. */
void Racer_StartDown(Racer *self, s32 silent) {
    /* Set the down flags and end looking back (0x1000). */
    self->flags |= 0x104;
    self->flags &= ~0x1000;
    self->downTimer = 300;
    self->downCount = 0;
    RacerDuel_SetDownFlags(self->duel);
    if (silent) {
        return;
    }
    /* End tyre effect 0 with its sound. The time is set to 40 just before the test for 30, so the test is always true. */
    if (self->tireEffectType[0] != 0) {
        self->tireEffectTime[0] = 40;
        if (self->tireEffectTime[0] > 30) {
            if (self->tireEffectType[0] == 2) {
                SoundManager_Stop(gSoundManager, &self->soundSkid, 5);
                self->soundSkid = 0;
            } else if (self->tireEffectType[0] == 3) {
                SoundManager_Stop(gSoundManager, &self->sound55C, 5);
                self->sound55C = 0;
            }
            if (self->tireEffects[0] != NULL) {
                Effect_dtor(self->tireEffects[0], 1);
                self->tireEffects[0] = NULL;
            }
            self->tireEffectType[0] = 0;
        }
    }
    /* Start smoke (type 1) as tyre effect 0. */
    Racer_SetTireEffect(self, 0, 1);
    if (self->raceManager->soundEnabled && self->soundEnabled) {
        /* Sound of the fall; in a tunnel it gets reverb. */
        SoundManager_Play3D(gSoundManager, 0x419, &self->pos, &self->sound550, 0, 0, 0, lbl_803B2FA8, 1.0f);
        if (self->inTunnel) {
            SoundManager_SetFxSend(gSoundManager, &self->sound550, 1);
        } else {
            SoundManager_SetFxSend(gSoundManager, &self->sound550, 0);
        }
    }
    if (self->isHuman) {
        RaceManager_OnPlayerDown(self->raceManager);
    }
}
