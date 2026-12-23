/* game/engine/race_racer_part11.c  0x8002B8D8-0x8002BB70. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRacePlayerCtrl_LockLookBack(void *arg0);
s32 Racer_GetRankAtLap(Racer *self);
s32 Racer_GetTimer520(Racer *self);
s32 Racer_GetTimer5A4(Racer *self);
s32 Racer_IsRetired(Racer *self);
s32 Racer_IsRetiring(Racer *self);
void Racer_LockLookBack(void *arg0);
void Racer_OnLifeZero(Racer *self);
void Racer_ResetTimer5A4(Racer *self);
void Racer_StartRetireTimer(Racer *self, s32 arg1);
void Racer_StartTimer520(Racer *self);
void Racer_StopSounds(Racer *self);
void Racer_StopTimer520(Racer *self);
void SoundManager_SetEngineListenerActive(s32 arg0, s32 arg1, s8 arg2);
void SoundManager_SetSoundAreaListenerEnable(s32 arg0, s32 arg1, s8 arg2);
u8 *SoundManager_Stop(void *arg0, u32 *arg1, s32 arg2);
s32 fn_8002BAC4(void);
extern void *gSoundManager;

/* 8002B8D8 size 0x18C proven: stops all sound handles */
void Racer_StopSounds(Racer *self) {
    void *temp_r29;

    self->soundEnabled = 0;
    temp_r29 = gSoundManager;
    if ((s32) self->sound528 != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound528, 0xA);
        self->sound528 = 0;
    }
    if ((s32) self->sound544 != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound544, 0xA);
        self->sound544 = 0;
    }
    if ((s32) self->soundBoost != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->soundBoost, 0xA);
        self->soundBoost = 0;
    }
    if ((s32) self->sound54C != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound54C, 0xA);
        self->sound54C = 0;
    }
    if ((s32) self->sound550 != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound550, 0xA);
        self->sound550 = 0;
    }
    if ((s32) self->soundSkid != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->soundSkid, 0xA);
        self->soundSkid = 0;
    }
    if ((s32) self->sound558 != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound558, 0xA);
        self->sound558 = 0;
    }
    if ((s32) self->sound55C != 0) {
        SoundManager_Stop(temp_r29, (u32 *) &self->sound55C, 0xA);
        self->sound55C = 0;
    }
    if ((s32) self->isHuman != 0) {
        SoundManager_SetEngineListenerActive((s32) gSoundManager, self->index, 0);
        SoundManager_SetSoundAreaListenerEnable((s32) gSoundManager, self->index, 0);
    }
}

/* 8002BA64 size 0x34 tested: retire state 1 with timer 0x708 | live: at the goal and by call: state 1, 1800 frames, then fading */
void Racer_StartRetireTimer(Racer *self, s32 arg1) {
    if ((s32) self->retireState == 0) {
        self->retireState = 1;
        if (arg1 != 0) {
            self->retireTimer = 0x1A4;
            return;
        }
        self->retireTimer = 0x708;
    }
}

/* 8002BA98 size 0x18 tested: retire state > 1 | live: IsRetiring 1 while fading and gone, IsRetired 1 only when gone (pictures) */
/* Returns 1 when the racer is retiring or has retired (retire state 2 or more). */
s32 Racer_IsRetiring(Racer *self) {
    return (u32)self->retireState > 1;
}

/* 8002BAB0 size 0x14 tested: retire state == 3 | live: IsRetiring 1 while fading and gone, IsRetired 1 only when gone (pictures) */
s32 Racer_IsRetired(Racer *self) {
    return (self->retireState - 3) == 0;
}

/* 8002BAC4 size 0x8 none:  | live: ran only where expected */
s32 fn_8002BAC4(void) {
    return 1;
}

/* 8002BACC size 0x18 tested: live test: It needs a name, but 'LockAccel' is wrong because it only calls 80048804, which locks the look-back button (see there). Its caller, the resume from pause, uses it for a player who is holdin */
void Racer_LockLookBack(void *arg0) {
    if ((s32) M2C_FIELD(arg0, u8 *, 0x30) != 0) {
        CRacePlayerCtrl_LockLookBack(M2C_FIELD(arg0, void **, 0));
    }
}

/* 8002BAE4 size 0x50 proven: called from AddLifePoints at zero, sets timers 0x78/0xB4 and 0xF0 */
void Racer_OnLifeZero(Racer *self) {
    if ((s16) self->finishState == 0) {
        if ((s32) self->raceManager->humanCount > 2) {
            self->invincibleTimer = 0x78;
        } else {
            self->invincibleTimer = 0xB4;
        }
        if ((s32) self->retireState == 0) {
            self->retireState = 1;
            self->retireTimer = 0xF0;
        }
    }
}

/* 8002BB34 size 0xC tested: clears 5A4 on each card or attack | live: counts up every frame, 2 after the reset */
void Racer_ResetTimer5A4(Racer *self) {
    self->timer5A4 = 0;
}

/* 8002BB40 size 0x8 tested: field 5A4, read by the AI | live: counts up every frame, 2 after the reset */
s32 Racer_GetTimer5A4(Racer *self) {
    return self->timer5A4;
}

/* 8002BB48 size 0x8 tested: field 520, read by the AI | live: -1; after Start counts 32, 62; after Stop -1 */
s32 Racer_GetTimer520(Racer *self) {
    return self->timer520;
}

/* 8002BB50 size 0x8 tested: field 524, rank stored in SetLap | live: differs from the present rank for four racers, equals it right after Racer_SetLap */
s32 Racer_GetRankAtLap(Racer *self) {
    return self->rankAtLap;
}

/* 8002BB58 size 0xC tested: sets 0 | live: -1; after Start counts 32, 62; after Stop -1 */
void Racer_StartTimer520(Racer *self) {
    self->timer520 = 0;
}

/* 8002BB64 size 0xC tested: sets -1 | live: -1; after Start counts 32, 62; after Stop -1 */
void Racer_StopTimer520(Racer *self) {
    self->timer520 = -1;
}
