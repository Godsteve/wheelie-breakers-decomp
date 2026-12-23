/* game/engine/race_racer__8002FD0C.c: Racer_SetTireEffect. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002FD0C size 0x23C tested: effect type 1-3 per slot, called from tyre physics | live: type 1 smoke, 2 sparks at the side, 3 sparks at the tyre, 0 none */
#include "wb/engine.h"

#pragma use_lmw_stmw off
extern EffectManager *g_effectManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
Effect *Effect_dtor(Effect *self, s16 inCharge);
Effect *EffectManager_CreateEffect(EffectManager *self, void *handle);
void Effect_SetLoop(Effect *self, s32 paused);
void *RaceResource_GetCommonEffectHandle(void *self, s32 effectNo);
void SoundManager_Play3D(void *self, s32 soundNo, const Vec3f *pos, s32 *handle, s32 unk7, s32 unk8, s32 unk9, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);

/* sets one of the three tyre effects: type 1 smoke, 2 and 3 sparks from the same effect file. 2 and 3 repeat, and each has
   its own sound, which is played only for human racers */
void Racer_SetTireEffect(Racer *self, s32 index, s32 type) {
    if (self->retireState < 2 && type != self->tireEffectType[index]) {
        if (self->tireEffects[index] != NULL) {
            Effect_dtor(self->tireEffects[index], 1);
            self->tireEffects[index] = NULL;
        }
        self->tireEffectType[index] = type;
        self->tireEffectTime[index] = 0;
        switch (self->tireEffectType[index]) {
        case 1:
            self->tireEffects[index] = EffectManager_CreateEffect(g_effectManager, RaceResource_GetCommonEffectHandle(self->resource, 2));
            break;
        case 2:
            {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 6);
                self->tireEffects[index] = EffectManager_CreateEffect(g_effectManager, handle);
            }
            Effect_SetLoop(self->tireEffects[index], 1);
            if (self->soundSkid == 0 && self->raceManager->soundEnabled && self->isHuman && self->soundEnabled) {
                SoundManager_Play3D(gSoundManager, 0x41F, &self->pos, &self->soundSkid, 0, 0, 0, lbl_803B2FA8, 1.0f);
                if (self->inTunnel) {
                    SoundManager_SetFxSend(gSoundManager, &self->soundSkid, 1);
                } else {
                    SoundManager_SetFxSend(gSoundManager, &self->soundSkid, 0);
                }
            }
            break;
        case 3:
            {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 6);
                self->tireEffects[index] = EffectManager_CreateEffect(g_effectManager, handle);
            }
            Effect_SetLoop(self->tireEffects[index], 1);
            if (self->sound55C == 0 && self->raceManager->soundEnabled && self->isHuman && self->soundEnabled) {
                SoundManager_Play3D(gSoundManager, 0x41D, &self->pos, &self->sound55C, 0, 0, 0, lbl_803B2FA8, 1.0f);
                if (self->inTunnel) {
                    SoundManager_SetFxSend(gSoundManager, &self->sound55C, 1);
                } else {
                    SoundManager_SetFxSend(gSoundManager, &self->sound55C, 0);
                }
            }
            break;
        }
    }
}
