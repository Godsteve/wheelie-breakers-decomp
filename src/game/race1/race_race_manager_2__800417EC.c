/* game/race1/race_race_manager_2__800417EC.c: RaceManager_UpdateRace. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800417EC size 0xAA4 tested: state 6 handler of the main race state table | live: off (ret 1): race stands still in state 6 */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

/* the parts of the race classes used here */
typedef struct UpdateRacer {
    u8 unk0[0x30];
    u8 isHuman; /* 0x30 */
    u8 unk31[0x3FB];
    VEC3 pos; /* 0x42C */
    u8 unk438[0x130];
    u8 playsVoice; /* 0x568 */
    u8 unk569[0x3F];
    s16 finishState; /* 0x5A8 */
} UpdateRacer;
typedef struct UpdateDuel {
    u8 unk0[0x86];
    s16 handCount; /* 0x86 */
    u8 unk88[0x42];
    s16 setCardCount; /* 0xCA */
} UpdateDuel;
typedef struct UpdateCamera {
    u8 unk0[0x1C];
    s32 mode; /* 0x1C */
    u8 unk20[0x4];
    u8 lookBack; /* 0x24 */
} UpdateCamera;
typedef struct UpdateHud {
    u8 unk0[0x88];
    void *racerStatus; /* 0x88 RacerStatusHud */
    void *map; /* 0x8C CRaceMapHud */
} UpdateHud;
typedef struct UpdateVoice {
    u8 unk0[0x1E8];
    u8 unk1E8; /* 0x1E8 */
} UpdateVoice;
typedef struct UpdateShot {
    u8 unk0[0x140];
} UpdateShot;
typedef struct UpdateFont {
    u8 unk0[0x43808];
    u8 visible; /* 0x43808 */
} UpdateFont;
typedef struct UpdateRace {
    RaceSetup *setup; /* 0x0 */
    void *res; /* 0x4 */
    UpdateRacer *racers[8]; /* 0x8 */
    void *stage; /* 0x28 */
    void *ranking; /* 0x2C */
    UpdateCamera *cameras[4]; /* 0x30 */
    void *recorder; /* 0x40 */
    UpdateShot *shots; /* 0x44 */
    UpdateVoice *voice; /* 0x48 */
    void *collision; /* 0x4C */
    UpdateHud *hud; /* 0x50 */
    void *aiDifficulty; /* 0x54 */
    u8 unk58[0x70];
    s32 state; /* 0xC8 */
    u8 unkCC[0x10];
    s32 racerCount; /* 0xDC */
    s32 cameraCount; /* 0xE0 */
    s32 timer; /* 0xE4 */
    s32 finishTimer; /* 0xE8 */
    s32 humanCount; /* 0xEC */
    u8 unkF0[0xC];
    u8 replayMode; /* 0xFC */
    u8 unkFD[0xF];
    u32 flags; /* 0x10C 1 first racer in the last lap */
    u8 unk110[0x8];
    void *bgmHandle; /* 0x118 */
    u8 unk11C[0x20];
    s32 alarmTimer; /* 0x13C */
    u8 unk140[0x1CC];
    u8 timeUpActive; /* 0x30C */
    u8 unk30D[0x3];
    s32 timeUpTimer; /* 0x310 */
    u8 unk314[0xEC];
    u8 hideHud; /* 0x400 while the only player looks back */
    u8 hudHidden; /* 0x401 */
    u8 unk402[0x2];
    s32 replayCameraTarget; /* 0x404 */
    u8 unk408[0x8];
    u8 alternateUpdate; /* 0x410 */
    u8 updateEven; /* 0x411 */
    u8 unk412[0x6];
    u8 voiceEnabled; /* 0x418 */
} UpdateRace;

extern "C" {
extern UpdateFont *gFontMgr;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
s32 Racer_IsRetired(void *racer);
s32 Racer_IsRetiring(void *racer);
void RaceCamera_SetTarget(void *camera, void *racer);
void Shot_Update(void *shot);
s32 Racer_CanBeTargeted(void *racer);
s32 Shot_CheckHit(void *shot, void *racer);
void RaceCollision_Clear(void *collision);
void RaceAIData_ClearFlag8_B(void *self);
void Racer_Update(void *racer, void *collision, s32 a, s32 b);
void Racer_PlayPendingCard(void *racer, s32 slot);
void Racer_UpdateDuel(void *racer);
void RaceCollision_Resolve(void *collision);
void Stage_UpdatePoints(void *stage);
void RaceRanking_Update(void *ranking);
void RaceHud_Update(void *hud);
u32 Racer_GetFlags(void *racer);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneLayer_SetFlags(void *layer, u32 flags);
void SceneLayer_ClearFlags(void *layer, u32 flags);
void RaceCamera_SetLookBack(void *camera, s32 back, s32 a);
s32 fn_8002A410(void *racer);
void RaceCamera_SetBehindTurnsFast(void *camera, s32 a);
void RaceCamera_Update(void *camera);
s32 ReplayRecorder_Advance(void *recorder);
s32 ReplayRecorder_IsAtEnd(void *recorder);
s16 Racer_GetLifePoints(void *racer);
s32 Racer_GetRank(void *racer);
s16 Racer_GetFieldMonster(void *racer);
s16 Racer_GetLap(void *racer);
void *Racer_GetDuel(void *racer);
void RacerStatusHud_SetLife(void *hud, s32 racer, s32 value);
void RacerStatusHud_SetRank(void *hud, s32 racer, s16 rank);
void RacerStatusHud_SetFieldMonster(void *hud, s32 racer, s32 value);
void RacerStatusHud_SetSetCardCount(void *hud, s32 racer, s32 count);
void RacerStatusHud_SetHandCount(void *hud, s32 racer, s32 count);
void RacerStatusHud_SetResultLabel(void *hud, s32 racer, s32 value);
void CRaceMapHud_SetIconPos(void *hud, s32 icon, const VEC3 *pos);
/* really sets the digit of an icon, here the lap */
void CRaceMapHud_SetLap(void *hud, s32 icon, s32 number);
void RaceManager_FlushHudStatus(void *self);
s32 RaceVoice_IsNaviPlaying(void *voice);
void RaceVoice_RequestNavi(void *voice, s32 kind, s32 naviNo, s32 variant);
void RaceManager_BeginReplayFade(void *self, s32 frames);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, void **handle, s32 fadeFrames);
void SoundManager_SetListener(void *self, s32 listener, const VEC3 *pos, const VEC3 *direction, const VEC3 *up);
void SoundManager_SetSoundAreaListenerPos(void *self, s32 listener, const VEC3 *pos);
void RaceManager_CheckNearGoal(void *self);
VEC3 RaceCamera_GetPos(void *camera);
VEC3 RaceCamera_GetDirection(void *camera);
VEC3 RaceCamera_GetUp(void *camera);
void Racer_SetFinishState(void *racer, s16 state);
void Racer_StartRetireTimer(void *racer, s32 frames);
void RaceRanking_SetDecidedFlag400(void *ranking, s32 racer);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
void Racer_SetAutoDrive(void *racer, s32 enabled);
void Racer_SetFlags(void *racer, u32 flags);
void Racer_StopSounds(void *racer);
void RaceCamera_RequestMode(void *camera, s32 mode);
s32 RacerDuel_IsPerfect(void *duel);
void RaceManager_HideRacerHud(void *self, s32 racer);
void RaceManager_UpdateCommentary(void *self);

static inline void *GetRacerStatusHud(UpdateHud *hud) { return hud->racerStatus; }
static inline void *GetMapHud(UpdateHud *hud) { return hud->map; }
static inline s32 GetFinishState(UpdateRacer *racer) { return racer->finishState; }

/* hides or shows the race displays when hideHud has changed */
static inline void UpdateHudHidden(UpdateRace *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    if (self->hideHud) {
        if (!self->hudHidden) {
            SceneLayer_SetFlags(layer, 0x20);
            gFontMgr->visible = 0;
            self->hudHidden = 1;
        }
    } else if (self->hudHidden) {
        SceneLayer_ClearFlags(layer, 0x20);
        gFontMgr->visible = 1;
        self->hudHidden = 0;
    }
}

/* one frame of the race itself */
s32 RaceManager_UpdateRace(UpdateRace *self, s32 paused) {
    VEC3 lastPos;

    if (self->replayMode && !Pad_IsTrigAny(g_padManager, 0x800) && !paused && Pad_IsTrigAny(g_padManager, 0x100)) {
        /* the replay camera goes to the next racer still in the race */
        s32 first = self->replayCameraTarget;

        do {
            self->replayCameraTarget++;
            if (self->racerCount <= self->replayCameraTarget) {
                self->replayCameraTarget = 0;
            }
        } while (self->replayCameraTarget != first && Racer_IsRetired(self->racers[self->replayCameraTarget]));
        RaceCamera_SetTarget(self->cameras[0], self->racers[self->replayCameraTarget]);
    }
    for (s32 i = 0; i < 50; i++) {
        Shot_Update(&self->shots[i]);
        for (s32 j = 0; j < self->racerCount; j++) {
            if (Racer_CanBeTargeted(self->racers[j]) && Shot_CheckHit(&self->shots[i], self->racers[j])) {
                break;
            }
        }
    }
    RaceCollision_Clear(self->collision);
    RaceAIData_ClearFlag8_B(self->aiDifficulty);
    for (s32 i = 0; i < self->racerCount; i++) {
        s32 active = 1;

        if (self->alternateUpdate) {
            if (self->updateEven) {
                if (i % 2 != 0) {
                    active = 0;
                }
            } else {
                if (i % 2 == 0) {
                    active = 0;
                }
            }
        }
        Racer_Update(self->racers[i], self->collision, paused, active);
    }
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < self->racerCount; j++) {
            Racer_PlayPendingCard(self->racers[j], i);
        }
    }
    for (s32 i = 0; i < self->racerCount; i++) {
        Racer_UpdateDuel(self->racers[i]);
    }
    RaceCollision_Resolve(self->collision);
    Stage_UpdatePoints(self->stage);
    RaceRanking_Update(self->ranking);
    if (!paused) {
        RaceHud_Update(self->hud);
    }
    for (s32 i = 0; i < self->cameraCount; i++) {
        s32 lookBack = 0;
        s32 b = 0;

        if (Racer_GetFlags(self->racers[i]) & 0x1000) {
            lookBack = 1;
        }
        if (Racer_GetFlags(self->racers[i]) & 0x20000) {
            b = 1;
        }
        if (self->cameraCount == 1) {
            if (self->cameras[i]->mode != 3 && self->state == 6) {
                if (lookBack) {
                    self->hideHud = 1;
                } else {
                    self->hideHud = 0;
                }
            } else {
                self->hideHud = 0;
            }
            UpdateHudHidden(self);
        }
        RaceCamera_SetLookBack(self->cameras[i], lookBack, b);
        s32 c = 0;

        if (fn_8002A410(self->racers[i])) {
            c = 1;
        }
        RaceCamera_SetBehindTurnsFast(self->cameras[i], c);
        RaceCamera_Update(self->cameras[i]);
    }
    ReplayRecorder_Advance(self->recorder);
    {
        void *hud = GetRacerStatusHud(self->hud);

        for (s32 i = 0; i < self->racerCount; i++) {
            RacerStatusHud_SetLife(hud, i, Racer_GetLifePoints(self->racers[i]));
            RacerStatusHud_SetRank(hud, i, Racer_GetRank(self->racers[i]));
            RacerStatusHud_SetFieldMonster(hud, i, Racer_GetFieldMonster(self->racers[i]));
            UpdateDuel *duel = (UpdateDuel *)Racer_GetDuel(self->racers[i]);

            RacerStatusHud_SetSetCardCount(hud, i, duel->setCardCount);
            RacerStatusHud_SetHandCount(hud, i, duel->handCount);
            u32 flags = Racer_GetFlags(self->racers[i]);

            if (self->setup->mode == 0) {
                if ((flags & 2) && !(flags & 0x2000000)) {
                    RacerStatusHud_SetResultLabel(hud, i, 1);
                }
            } else if (self->setup->mode == 1) {
                if (flags & 0x400) {
                    RacerStatusHud_SetResultLabel(hud, i, 0);
                } else if ((flags & 2) && !(flags & 0x2000000)) {
                    RacerStatusHud_SetResultLabel(hud, i, 1);
                }
            }
        }
    }
    RaceManager_FlushHudStatus(self);
    {
        void *map = GetMapHud(self->hud);

        for (s32 i = 0; i < self->racerCount; i++) {
            VEC3 pos = self->racers[i]->pos;

            if (!(Racer_GetFlags(self->racers[i]) & 0x10000000)) {
                CRaceMapHud_SetIconPos(map, i, &pos);
                lastPos = pos;
            } else {
                CRaceMapHud_SetIconPos(map, i, &lastPos);
            }
            if (i < self->humanCount) {
                s32 lap = Racer_GetLap(self->racers[i]) + 1;

                if (lap <= 0) {
                    lap = 1;
                }
                CRaceMapHud_SetLap(map, i, lap);
            }
        }
    }
    if (self->replayMode) {
        u8 isHuman = self->racers[self->replayCameraTarget]->isHuman;

        if (Racer_IsRetiring(self->racers[self->replayCameraTarget]) && ((isHuman && self->state == 6) || !isHuman)) {
            s32 first = self->replayCameraTarget;

            do {
                self->replayCameraTarget++;
                if (self->racerCount <= self->replayCameraTarget) {
                    self->replayCameraTarget = 0;
                }
            } while (self->replayCameraTarget != first && Racer_IsRetiring(self->racers[self->replayCameraTarget]));
            RaceCamera_SetTarget(self->cameras[0], self->racers[self->replayCameraTarget]);
        }
        if (ReplayRecorder_IsAtEnd(self->recorder) && !RaceVoice_IsNaviPlaying(self->voice)) {
            RaceManager_BeginReplayFade(self, 90);
        }
    }
    if (self->alarmTimer > 0 && !self->replayMode) {
        self->alarmTimer--;
        if (self->alarmTimer == 10 || self->alarmTimer <= 0) {
            SoundManager_Play(gSoundManager, 0x4F4, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
    }
    RaceManager_CheckNearGoal(self);
    for (s32 i = 0; i < self->cameraCount; i++) {
        VEC3 pos = RaceCamera_GetPos(self->cameras[i]);
        VEC3 direction = RaceCamera_GetDirection(self->cameras[i]);
        VEC3 up = RaceCamera_GetUp(self->cameras[i]);

        if (self->cameras[i]->lookBack) {
            direction *= -1.0f;
        }
        SoundManager_SetListener(gSoundManager, i, &pos, &direction, &up);
        SoundManager_SetSoundAreaListenerPos(gSoundManager, i, &pos);
    }
    if (!(self->flags & 1)) {
        for (s32 i = 0; i < self->humanCount; i++) {
            if (Racer_GetFlags(self->racers[i]) & 0x1000000) {
                self->flags |= 1;
                if (!(Racer_GetFlags(self->racers[i]) & 2)) {
                    s32 behind = 0;

                    if (Racer_GetRank(self->racers[i]) > 0) {
                        behind = 1;
                    }
                    if (self->voiceEnabled && self->racers[i]->playsVoice) {
                        RaceVoice_RequestNavi(self->voice, 3, behind, -1);
                    }
                }
            }
        }
    }
    if (self->timeUpActive) {
        self->timeUpTimer--;
        if (self->timeUpTimer == 600) {
            RaceVoice_RequestNavi(self->voice, 16, 4, -1);
        } else if (self->timeUpTimer <= 0) {
            s32 loser = 0;

            /* time is up: whoever is still driving is out (state 5); outside mode 0 the racer in first place gets state 2 instead */
            for (s32 i = 0; i < self->racerCount; i++) {
                s32 finishState = GetFinishState(self->racers[i]);
                s32 rank = Racer_GetRank(self->racers[i]);

                if (finishState == 0) {
                    if (self->setup->mode == 0 || rank != 0) {
                        Racer_SetFinishState(self->racers[i], 5);
                        Racer_StartRetireTimer(self->racers[i], 0);
                        RaceRanking_SetDecidedFlag400(self->ranking, i);
                    } else {
                        Racer_SetFinishState(self->racers[i], 2);
                        Racer_StartRetireTimer(self->racers[i], 0);
                    }
                    Racer_SetAutoDrive(self->racers[i], 1);
                    Racer_SetFlags(self->racers[i], 0x2000008);
                    Racer_StopSounds(self->racers[i]);
                    loser = i;
                }
            }
            self->state = 8;
            self->finishTimer = 180;
            if (loser < self->cameraCount && !self->replayMode) {
                RaceCamera_RequestMode(self->cameras[loser], 4);
            }
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 10);
            if (self->racers[RaceRanking_GetRacerAtPlace(self->ranking, 0)]->isHuman) {
                SoundManager_Play(gSoundManager, 24, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
            } else {
                SoundManager_Play(gSoundManager, 25, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
            }
            /* the results of these two are not used */
            Racer_GetRank(self->racers[loser]);
            RacerDuel_IsPerfect(Racer_GetDuel(self->racers[loser]));
            RaceVoice_RequestNavi(self->voice, 4, 4, -1);
            self->timeUpActive = 0;
            for (s32 i = 0; i < self->humanCount; i++) {
                RaceManager_HideRacerHud(self, i);
            }
            for (s32 i = 0; i < self->racerCount; i++) {
                /* always the same racer */
                Racer_StopSounds(self->racers[loser]);
            }
            self->voiceEnabled = 0;
            self->voice->unk1E8 = 1;
            self->hideHud = 0;
            UpdateHudHidden(self);
        }
    }
    RaceManager_UpdateCommentary(self);
    return 1;
}
}
#pragma cplusplus reset
