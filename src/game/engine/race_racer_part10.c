/* game/engine/race_racer_part10.c  0x8002B52C-0x8002B7FC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void AnmBlend_SetWeight(void *blend, s32 index, f32 weight);
void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void Model_SetAnim(Model *model, void *obj);
void Motion_Restart(void *motion);
void *RaceResource_GetEffectListEntry(void *resource, s32 index);
void RacerDuel_EndAllEffects(RacerDuel *self, s32 arg1);
void RacerEffect_SetInfo(void *effect, void *info);
void RacerEffect_Start(void *effect);
void RacerEffect_Stop(void *effect);
void Racer_ReattachAnims(Racer *self);
void Racer_SetFinishState(Racer *self, s16 arg1);
void Racer_SetIntroPose(Racer *self, s32 enable, s32 lost);
void Racer_StartModelEffect(Racer *self);
void Racer_StopModelEffect(Racer *self);

/* 8002B52C size 0x124 guess: blends result motion CC or D4 | live: ran only where expected */
/* Switches the rider to a pose for the introduction before the race, or back to normal. lost = 1 chooses the
 * motion "Start" (resultMotionB), 0 the motion "Remote" (resultMotionA). */
void Racer_SetIntroPose(Racer *self, s32 enable, s32 lost) {
    s32 i;

    if (enable) {
        if (lost) {
            /* Below 0 means that this rider has no such motion. */
            if (self->resultMotionB >= 0) {
                /* Fade out the four riding motions and show only the pose. */
                for (i = 0; i < 4; i++) {
                    AnmBlend_SetWeight(self->motionBlend, i, 0.0f);
                }
                AnmBlend_SetWeight(self->motionBlend, self->resultMotionB, 1.0f);
                Motion_Restart(self->motion9C);
                /* Flag 0x100000 = the pose is shown. */
                self->flags |= 0x100000;
            }
        } else {
            if (self->resultMotionA >= 0) {
                for (i = 0; i < 4; i++) {
                    AnmBlend_SetWeight(self->motionBlend, i, 0.0f);
                }
                AnmBlend_SetWeight(self->motionBlend, self->resultMotionA, 1.0f);
                Motion_Restart(*(void **)&self->unk88[0x10]);
                self->flags |= 0x100000;
            }
        }
    } else {
        if (self->resultMotionB >= 0) {
            /* Back to normal: take the weight of both poses away. */
            AnmBlend_SetWeight(self->motionBlend, self->resultMotionB, 0.0f);
        }
        if (self->resultMotionA >= 0) {
            AnmBlend_SetWeight(self->motionBlend, self->resultMotionA, 0.0f);
        }
        self->flags &= ~0x100000;
    }
}

/* 8002B650 size 0x54 proven: 5A8, ends duel effects */
void Racer_SetFinishState(Racer *self, s16 arg1) {
    self->finishState = arg1;
    RacerDuel_EndAllEffects(self->duel, (s32) arg1);
    self->invincibleTimer = 0;
    if ((s16) self->finishState != 4) {
        self->flags &= 0xFFFFFBFF;
    }
}

/* 8002B6A4 size 0x80 tested: starts the object 57C created in the constructor | live: green rings around the bike start / are gone at once */
/* Starts the model effect number 10 of the race resources on the racer and moves the animation at +0x70 to
 * frame 1. */
void Racer_StartModelEffect(Racer *self) {
    void *info = RaceResource_GetEffectListEntry(self->resource, 10);
    void *anm;

    if (info != NULL) {
        RacerEffect_Stop(self->modelEffect);
        RacerEffect_SetInfo(self->modelEffect, info);
        RacerEffect_Start(self->modelEffect);
        self->modelEffectOn = 1;
    }
    anm = *(void **)self->unk70;
    if (anm != NULL) {
        Anm_SetFrame(anm, 1.0f);
    }
}

/* 8002B724 size 0x38 tested: stops the object 57C | live: green rings around the bike start / are gone at once */
#define RacerEffect_Stop ((void (*)(void *arg0))RacerEffect_Stop)
void Racer_StopModelEffect(Racer *self) {
    RacerEffect_Stop(self->modelEffect);
    self->modelEffectOn = 0;
}
#undef RacerEffect_Stop

/* 8002B75C size 0xA0 guess: binds animations 68 and C0 to the bike and rider models again | live: ran only where expected */
/* Puts the animations back on the models and starts them from the beginning. */
void Racer_ReattachAnims(Racer *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->anims68[i] != NULL) {
            Model_SetAnim(self->models40[i], Anm_GetObj(self->anims68[i]));
            Anm_Restart(self->anims68[i]);
        }
        if (self->anims[i] != NULL) {
            Model_SetAnim(self->models80[i], Anm_GetObj(self->anims[i]));
            Anm_Restart(self->anims[i]);
        }
    }
    /* +0x474 = 1 makes the bike colour be mixed in and not set directly. */
    self->unk474 = 1;
}
