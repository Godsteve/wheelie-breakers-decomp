typedef struct BoostBikeParam { u8 unk0[0x40]; s32 thrusterCount; } BoostBikeParam;
typedef struct BoostBody { u8 unk0[0xA8]; f32 maxSpeed; } BoostBody;
typedef struct BoostRacer {
    u8 unk0[0x24];
    struct { u8 unk0[0x418]; u8 soundOn; } *raceManager; /* 0x024 */
    void *resource; /* 0x028 */
    u8 unk2C[0x270];
    Effect *boostEffects[7]; /* 0x29C */
    u8 unk2B8[0x174];
    Vec3f pos; /* 0x42C */
    u8 unk438[0x94];
    BoostBikeParam *bikeParam; /* 0x4CC */
    BoostBody *rigidBody; /* 0x4D0 */
    u8 unk4D4[0x34];
    u32 flags; /* 0x508, 0x10000: boost running */
    u8 unk50C[0xE];
    s8 boostCount[3]; /* 0x51A, one for each boost level */
    s8 boostTotal; /* 0x51D */
    u8 unk51E[0x2A];
    s32 soundBoost; /* 0x548 */
    u8 unk54C[0x14];
    u8 inTunnel; /* 0x560 */
    u8 unk561[0x7];
    u8 soundEnabled; /* 0x568 */
} BoostRacer;
extern void *gSoundManager;
extern EffectManager *g_effectManager;
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
extern const f32 lbl_80244530[3]; /* top speed of the three boost levels */
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 on);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
void *Effect_dtor(Effect *effect, s16 inCharge);
void Effect_SetLoop(Effect *effect, s32 paused);
void *RaceResource_GetCommonEffectHandle(void *self, s32 cardNo);
Effect *EffectManager_CreateEffect(EffectManager *self, void *handle);

/* Starts or ends a boost. level (0 to 2) selects the top speed. Several boosts can run at once, so they are
 * counted; the effects stop when the last one ends. */
void Racer_SetBoost(BoostRacer *self, s32 on, s32 level) {
    s32 i;

    if (on) {
        if (self->raceManager->soundOn && self->soundEnabled) {
            /* Boost sound; in a tunnel it gets reverb. */
            SoundManager_Play3D(gSoundManager, 0x3C5, &self->pos, &self->soundBoost, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &self->soundBoost, 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->soundBoost, 0);
            }
        }
        /* Flag 0x10000 = boost is on. Make the flames only for the first one. */
        if (!(self->flags & 0x10000)) {
            self->flags |= 0x10000;
            for (i = 0; i < 7; i++) {
                if (self->boostEffects[i] != NULL) {
                    Effect_dtor(self->boostEffects[i], 1);
                    self->boostEffects[i] = NULL;
                }
            }
            /* The number of flames depends on the bike: 2, 7 or 1. */
            if (self->bikeParam->thrusterCount == 1) {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 5);

                self->boostEffects[0] = EffectManager_CreateEffect(g_effectManager, handle);
                self->boostEffects[1] = EffectManager_CreateEffect(g_effectManager, handle);
                Effect_SetLoop(self->boostEffects[0], 1);
                Effect_SetLoop(self->boostEffects[1], 1);
            } else if (self->bikeParam->thrusterCount == 2) {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 5);
                s32 j;

                for (j = 0; j < 7; j++) {
                    self->boostEffects[j] = EffectManager_CreateEffect(g_effectManager, handle);
                    Effect_SetLoop(self->boostEffects[j], 1);
                }
            } else {
                self->boostEffects[0] =
                    EffectManager_CreateEffect(g_effectManager, RaceResource_GetCommonEffectHandle(self->resource, 4));
                Effect_SetLoop(self->boostEffects[0], 1);
            }
        }
        /* Count this boost and raise the speed limit. */
        self->boostCount[level]++;
        self->boostTotal++;
        for (i = 0; i < 3; i++) {
            if (self->boostCount[i] > 0) {
                /* Speed limits in m/s: 83.3, 91.7 and 100, which is 300, 330 and 360 km/h. */
                self->rigidBody->maxSpeed = lbl_80244530[level];
            }
        }
    } else {
        s32 isActive;

        /* End of one boost. */
        self->boostCount[level]--;
        self->boostTotal--;
        /* It was the last one: stop the sound and remove the flames. */
        if (self->boostTotal <= 0) {
            self->flags &= ~0x10000;
            if (self->raceManager->soundOn) {
                SoundManager_Stop(gSoundManager, &self->soundBoost, 0);
            }
            for (i = 0; i < 7; i++) {
                if (self->boostEffects[i] != NULL) {
                    Effect_dtor(self->boostEffects[i], 1);
                    self->boostEffects[i] = NULL;
                }
            }
        }
        /* Set the speed limit again. While other boosts run, the limit of the level that just ended is used. */
        isActive = 0;
        for (i = 0; i < 3; i++) {
            if (self->boostCount[i] > 0) {
                self->rigidBody->maxSpeed = lbl_80244530[level];
                isActive = 1;
            }
        }
        /* No boost left: back to 300 km/h. */
        if (!isActive) {
            self->rigidBody->maxSpeed = lbl_80244530[0];
        }
    }
}
