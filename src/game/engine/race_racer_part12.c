/* game/engine/race_racer_part12.c  0x800310CC-0x80031240. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 800310CC size 0x174 proven: retire state machine 5BC with timer 5C0 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *gSoundManager;
void RacerDuel_ClearMonster(RacerDuel *duel);
void ModelGroup_ClearOutlineIds(void *group);
void RaceManager_StartScreenDarken(RaceManager *manager, s32 racerIndex, s32 kind);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
void *Effect_dtor(Effect *effect, s16 inCharge);

static inline void Racer_StopTireEffect(Racer *self, s16 slot, s32 type) {
    if (self->tireEffectType[slot] == type && self->tireEffectTime[slot] > 30) {
        if (self->tireEffectType[slot] == 2) {
            SoundManager_Stop(gSoundManager, &self->soundSkid, 5);
            self->soundSkid = 0;
        } else if (self->tireEffectType[slot] == 3) {
            SoundManager_Stop(gSoundManager, &self->sound55C, 5);
            self->sound55C = 0;
        }
        if (self->tireEffects[slot] != NULL) {
            Effect_dtor(self->tireEffects[slot], 1);
            self->tireEffects[slot] = NULL;
        }
        self->tireEffectType[slot] = 0;
    }
}

/* Runs the steps of retiring: 1 = wait until the timer runs out, 2 = fade out in 180 frames, 3 = gone. */
void Racer_UpdateRetire(Racer *self) {
    s32 i;

    switch (self->retireState) {
    case 0:
        break;
    case 1:
        if (--self->retireTimer < 0) {
            self->retireState = 2;
            /* Waiting is over: remove the monster and the outlines, darken the screen and end the tyre effects. */
            self->flags |= 0x200;
            RacerDuel_ClearMonster(self->duel);
            self->retireTimer = 180;
            ModelGroup_ClearOutlineIds(self->effect38);
            ModelGroup_ClearOutlineIds(self->effect74);
            RaceManager_StartScreenDarken(self->raceManager, self->index, 0);
            for (i = 0; i < 3; i++) {
                if (self->tireEffectType[i] != 0) {
                    Racer_StopTireEffect(self, i, self->tireEffectType[i]);
                }
            }
        }
        break;
    case 2:
        if (--self->retireTimer < 0) {
            self->retireState = 3;
            /* Flag 0x10000000 = the racer is not drawn any more. */
            self->flags |= 0x10000000;
        }
        break;
    case 3:
        break;
    }
}
#pragma pop
