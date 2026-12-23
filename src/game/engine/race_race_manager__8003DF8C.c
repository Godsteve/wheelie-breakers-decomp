/* game/engine/race_race_manager__8003DF8C.c: RaceManager_Update. Belongs to game/engine/race_race_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8003DF8C size 0xD48 proven: 16 state jump table on C8, runs 2F8 steps */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
typedef struct ErrorTask ErrorTask;
typedef struct System {
    u8 unk0;
    u8 paused;
} System;
typedef struct SceneManagerView {
    u8 unk0[0x33];
    u8 updateScenes;
} SceneManagerView;
typedef struct RaceHudView {
    u8 unk0[0x44];
    void *notice[4]; /* 0x44 RaceNoticeHud */
    u8 unk54[0x28];
    void *time;      /* 0x7C RaceTimeHud */
    u8 unk80[0x14];
    void *result;    /* 0x94 RaceResultHud */
    u8 unk98[0x4];
    s32 resultMode;  /* 0x9C draws only the result part */
} RaceHudView;
typedef struct VoiceView {
    u8 unk0[0x1F4];
    s32 random[2]; /* 0x1F4 0 to 99 */
} VoiceView;
typedef struct SaveSlotView {
    u8 unk0[0x920];
    s16 cupPoints[4][8]; /* 0x920 [cup][racer] */
} SaveSlotView;
typedef struct RacerSetupView {
    s32 pad;         /* 0x40 of RaceSetup */
    u8 unk4[0x4];
    s32 type;
    u8 unkC[0xC];
    s32 nameId;      /* 0x58 of RaceSetup */
    u8 unk1C[0x18];
} RacerSetupView; /* size 0x34 */
typedef struct RaceSetupView {
    u8 unk0[0x18];
    s32 bgm;                  /* 0x18 */
    u8 unk1C[0x24];
    RacerSetupView racers[8]; /* 0x40 */
} RaceSetupView;
/* fields of RaceManager that the shared header does not name yet */
typedef struct UpdateView {
    u8 unk0[0xE4];
    s32 timer;           /* 0xE4 */
    s32 finishTimer;     /* 0xE8 */
    u8 unkEC[0xC];
    s32 unkF8;
    u8 unkFC[0x18];
    u8 camerasEnabled;   /* 0x114 */
    u8 unk115[0x7];
    s32 places[8];       /* 0x11C */
    u8 unk13C[0xC];
    s32 newRecord;       /* 0x148 */
    u8 unk14C[0x192];
    u8 darkenActive[4];  /* 0x2DE */
    u8 darkenKind[4];    /* 0x2E2 */
    s32 darkenTimer[4];  /* 0x2E8 */
    s32 stepsPerFrame;   /* 0x2F8 */
    s16 points[8];       /* 0x2FC */
    u8 unk30C[0xE];
    u8 unk31A;
    u8 unk31B[0xF1];
    s32 voiceVariant;    /* 0x40C */
    u8 unk410;
    bool updateOddHalf;    /* 0x411 */
} UpdateView;
#define VIEW(self) ((UpdateView *)(self))
#define HUD(self) ((RaceHudView *)(self)->hud)
#define SETUP(self) ((RaceSetupView *)(self)->setup)

extern const f32 lbl_803B2FA8; /* default volume 1.0 */
extern const s32 s_countdownFrames[4];
extern const s32 sRankingPoints[8];
extern CLwGraphics *g_graphics;
extern System *g_system;
extern ErrorTask *gPadErrTask;
extern void *g_sceneManager;
extern void *gSoundManager;
extern void *gGameData;
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneLayer_SetViewport(void *layer, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetScissor(void *layer, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetAspect(void *layer, f32 aspect);
void SceneLayer_SetFovy(void *layer, f32 fovy);
s32 SoundManager_GetStatus(void *manager, s32 *handle);
void SoundManager_Prepare(void *manager, s32 sound, s32 *handle, s32 a, s32 b);
void SoundManager_StartPrepared(void *manager, s32 *handle, f32 volume, f32 pitch);
void SoundManager_Play(void *manager, s32 sound, s32 *handle, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_SetEngineListenerPos(void *manager, s32 listener, const Vec3f *pos);
void SoundManager_ClearSoundAreas(void *manager);
void SoundManager_SetSoundAreaListenerCount(void *manager, s32 count);
void SoundManager_ClearLoopSounds(void *manager);
void SoundManager_ResetEngineSounds(void *manager);
void SoundManager_SetListenerCount(void *manager, s32 count);
void SoundManager_StopAll(void *manager);
void SoundManager_Update(void *manager);
void SoundManager_ResumeAll(void *manager, s32 category);
s32 RaceVoice_IsPreparedLineReady(void *voice);
s32 RaceVoice_IsFrontVoicePlaying(void *voice);
void RaceVoice_StartPreparedLine(void *voice);
void RaceVoice_RequestNavi(void *voice, s32 kind, s32 naviNo, s32 variant);
void RaceVoice_Update(void *voice);
void ReplayRecorder_Reset(void *recorder);
void ReplayRecorder_MarkEnd(void *recorder);
void Racer_Reset(Racer *racer);
void Racer_Lock(Racer *racer);
void Racer_Unlock(Racer *racer);
void Racer_StartEngineSound(Racer *racer);
void Racer_SetFlags(Racer *racer, u32 flags);
u32 Racer_GetFlags(Racer *racer);
void Racer_DrawCard(Racer *racer, s32 normalDraw, s32 instant, s32 useBonus);
void RaceNoticeHud_SetState(void *hud, s32 state);
s32 RaceNoticeHud_IsAnimEnd(void *hud, s32 notice);
void RaceTimeHud_SetState(void *hud, s32 state);
void RaceResultHud_SetEntry(void *hud, s32 row, s32 characterId, s32 rank, s32 kind, s32 mark, s32 playerIcon, s32 unk7, f32 time, f32 points, f32 total);
void RaceResultHud_SetEntryName(void *hud, s32 row, s32 nameId);
void RaceResultHud_Open(void *hud);
void RaceCamera_SetReplayAutoZoom(RaceCamera *camera, s32 limit);
void Stage_RegisterSoundAreas(void *stage);
s32 Random_Get(void);
SaveSlotView *GameData_GetActiveSlot(void *gameData);
s32 GameData_GetGrandPrix(void *gameData);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
s32 RaceRanking_GetPlace(void *ranking, s32 racerNo);
u32 RaceRanking_GetFinishTime(void *ranking, s32 racerNo);
void CPadErrTask_SetNeedConnect(ErrorTask *task, s32 pad, s32 needed);
void RaceManager_UpdateStageIntro(RaceManager *self);
void RaceManager_UpdateVsIntro(RaceManager *self);
void RaceManager_UpdateStartCamera(RaceManager *self);
void RaceManager_UpdateActors(RaceManager *self);
s32 RaceManager_UpdateRace(RaceManager *self, s32 repeated);
void RaceManager_UpdateResultMenu(RaceManager *self);
void RaceManager_UpdateTutorialMessage(RaceManager *self);
void RaceManager_UpdateTutorialClear(RaceManager *self);
void RaceManager_UpdateFadeOut(RaceManager *self);
void RaceManager_CalcBattlePoints(RaceManager *self);
void RaceManager_Finalize(RaceManager *self);
void RaceManager_StepFade(RaceManager *self);
void RaceManager_CheckPause(RaceManager *self, s32 checkButtons, s32 checkErrors);

static inline void StartFade(RaceManager *self, s32 type, s32 length) {
    void *sceneManager;

    self->fadeOut = 1;
    self->fadeState = type;
    self->fadeFrames = length;
    self->fadeCounter = 0;
    if (self->fadeState == 0) {
        self->fadeAlpha = 0;
    } else {
        self->fadeAlpha = 255;
    }
    sceneManager = g_sceneManager;
    SceneManager_SetFadeEnabled(sceneManager, 1);
    SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->fadeAlpha);
}

static inline void *GetResultHud(RaceManager *self) {
    return HUD(self)->result;
}

static inline void StartDarken(RaceManager *self, s32 view, s32 kind, s32 frames) {
    if (view < self->viewCount && !VIEW(self)->darkenActive[(u32)view]) {
        VIEW(self)->darkenActive[(u32)view] = 1;
        VIEW(self)->darkenTimer[view] = frames;
        VIEW(self)->darkenKind[(u32)view] = kind;
    }
}

static inline void UpdateListeners(RaceManager *self) {
    s32 i;

    for (i = 0; i < self->viewCount; i++) {
        Vec3f pos = self->cameras[i]->target->pos;

        SoundManager_SetEngineListenerPos(gSoundManager, i, &pos);
    }
}

/* one frame of the race: 1 to 3 steps of the state machine; returns 0 when the race is over */
s32 RaceManager_Update(RaceManager *self) {
    s32 running = 1;
    s32 checkPause;
    s32 repeated;
    s32 step;

    if (self->paused) {
        if (self->state == 7) {
            g_system->paused = 1;
        } else {
            self->paused = 0;
            ((SceneManagerView *)g_sceneManager)->updateScenes = 1;
        }
    }
    if (self->fadeCleared) {
        self->fadeCleared = 0;
        self->fadeOut = 0;
    }
    checkPause = 0;
    repeated = 0;
    for (step = 0; step < self->stepsPerFrame; step++) {
        switch (self->state) {
        case 1:
            RaceManager_UpdateStageIntro(self);
            break;
        case 2:
            RaceManager_UpdateVsIntro(self);
            break;
        case 3:
            RaceManager_UpdateStartCamera(self);
            break;
        case 4:
            RaceManager_UpdateActors(self);
            if (self->fadeState == 0) {
                s32 ready = 1;
                s32 status = SoundManager_GetStatus(gSoundManager, &self->bgmHandle);

                if (status != 2) {
                    ready = 0;
                    if (status == 0) {
                        SoundManager_Prepare(gSoundManager, SETUP(self)->bgm, &self->bgmHandle, 0, 0);
                    }
                }
                if (!RaceVoice_IsPreparedLineReady(self->telop)) {
                    ready = 0;
                }
                if (RaceVoice_IsFrontVoicePlaying(self->telop)) {
                    ready = 0;
                }
                if (ready && step == self->stepsPerFrame - 1) {
                    s32 i;

                    StartFade(self, 1, 30);
                    ReplayRecorder_Reset(self->object40);
                    for (i = 0; i < self->racerCount; i++) {
                        Racer_Reset(self->racers[i]);
                        Racer_Lock(self->racers[i]);
                        Racer_StartEngineSound(self->racers[i]);
                        if (self->setup->mode == 1) {
                            Racer_SetFlags(self->racers[i], 8);
                        }
                    }
                }
            } else if (!self->fadeOut) {
                s32 i;

                self->state = 5;
                self->countdown = 220;
                for (i = 0; i < 4; i++) {
                    if (HUD(self)->notice[i] != NULL) {
                        RaceNoticeHud_SetState(HUD(self)->notice[i], 0);
                        self->hudStarted = 1;
                    }
                }
            }
            break;
        case 5: {
                s32 i;

                RaceManager_UpdateActors(self);
                UpdateListeners(self);
                if (self->unkFC) {
                    checkPause = 1;
                }
                self->countdown--;
                for (i = 0; i < 4; i++) {
                    if (self->countdown == s_countdownFrames[i]) {
                        if (i == 3) {
                            SoundManager_Play(gSoundManager, 0x4EA, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        } else {
                            SoundManager_Play(gSoundManager, 0x4E9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                    }
                }
                if (self->countdown == 180) {
                    RaceVoice_StartPreparedLine(self->telop);
                } else if (self->countdown <= 0) {
                    s32 j;

                    self->state = 6;
                    for (i = 0; i < self->racerCount; i++) {
                        Racer_Unlock(self->racers[i]);
                        for (j = 0; j < 5; j++) {
                            Racer_DrawCard(self->racers[i], 0, 1, 0);
                        }
                    }
                    if (self->bgmHandle != 0) {
                        SoundManager_StartPrepared(gSoundManager, &self->bgmHandle, lbl_803B2FA8, 1.0f);
                    }
                    SoundManager_ClearSoundAreas(gSoundManager);
                    SoundManager_SetSoundAreaListenerCount(gSoundManager, self->viewCount);
                    Stage_RegisterSoundAreas(self->stage);
                    ((VoiceView *)self->telop)->random[0] = Random_Get() % 100;
                    ((VoiceView *)self->telop)->random[1] = Random_Get() % 100;
                    VIEW(self)->voiceVariant = Random_Get() % 100;
                    self->countdown = 0;
                    VIEW(self)->updateOddHalf = 1;
                    if (self->unkFC) {
                        RaceCamera_SetReplayAutoZoom(self->cameras[0], 1);
                    }
                }
                break;
            }
        case 6: {
                s32 playBgm;

                running = RaceManager_UpdateRace(self, repeated);
                UpdateListeners(self);
                checkPause = 1;
                playBgm = 0;
                if (self->bgmHandle == 0) {
                    playBgm = 1;
                } else {
                    s32 status = SoundManager_GetStatus(gSoundManager, &self->bgmHandle);

                    if (status == 0) {
                        playBgm = 1;
                    } else if (status == 1) {
                        SoundManager_StartPrepared(gSoundManager, &self->bgmHandle, lbl_803B2FA8, 1.0f);
                    } else if (status == 2) {
                        SoundManager_StartPrepared(gSoundManager, &self->bgmHandle, lbl_803B2FA8, 1.0f);
                    }
                }
                if (playBgm) {
                    SoundManager_Play(gSoundManager, SETUP(self)->bgm, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
                }
                if (self->hudStarted && RaceNoticeHud_IsAnimEnd(HUD(self)->notice[0], 0)) {
                    self->hudStarted = 0;
                }
                self->countdown++;
                if (self->countdown == 120 && self->setup->raceMode != 4) {
                    RaceVoice_RequestNavi(self->telop, 2, self->racerCount, -1);
                }
                break;
            }
        case 7:
            g_system->paused = 1;
            break;
        case 8:
            RaceManager_UpdateRace(self, repeated);
            UpdateListeners(self);
            VIEW(self)->finishTimer--;
            if (!self->unkFC) {
                if (VIEW(self)->finishTimer <= 0) {
                    void *resultHud;
                    SaveSlotView *slot;
                    s32 cup;

                    self->state = 9;
                    resultHud = GetResultHud(self);
                    slot = GameData_GetActiveSlot(gGameData);
                    cup = GameData_GetGrandPrix(gGameData);
                    if (self->setup->mode == 0) {
                        s32 i;

                        for (i = 0; i < self->racerCount; i++) {
                            s32 racerNo = RaceRanking_GetRacerAtPlace(self->ranking, i);
                            u32 time = RaceRanking_GetFinishTime(self->ranking, racerNo);
                            s32 characterId = self->setup->racers[racerNo].characterId;
                            f32 points = sRankingPoints[i];
                            f32 total = slot->cupPoints[cup][racerNo];
                            s32 mark = 0;
                            s32 playerIcon = racerNo;
                            s32 retired;

                            VIEW(self)->points[racerNo] = points;
                            if (racerNo >= self->humanCount) {
                                playerIcon = 4;
                            }
                            retired = 0;
                            if (self->racers[racerNo]->unk579[0]) {
                                retired = 1;
                            }
                            if (self->setup->raceMode == 0) {
                                if (i == 0) {
                                    mark = 1;
                                } else if (i != 0) {
                                    mark = 2;
                                }
                            }
                            RaceResultHud_SetEntry(resultHud, i, characterId, i, mark, playerIcon, retired, 0, time, points, total);
                            RaceResultHud_SetEntryName(resultHud, i, SETUP(self)->racers[racerNo].nameId);
                        }
                    } else if (self->setup->mode == 1) {
                        s32 i;

                        for (i = 0; i < self->racerCount; i++) {
                            s32 racerNo = RaceRanking_GetRacerAtPlace(self->ranking, i);
                            u32 time = RaceRanking_GetFinishTime(self->ranking, racerNo);
                            s32 characterId = self->setup->racers[racerNo].characterId;
                            s32 mark = 0;
                            f32 total;
                            f32 points;
                            s32 playerIcon;
                            s32 retired;

                            if (Racer_GetFlags(self->racers[racerNo]) & 0x400) {
                                mark = 3;
                            }
                            points = sRankingPoints[i];
                            total = slot->cupPoints[cup][racerNo];
                            VIEW(self)->points[racerNo] = points;
                            playerIcon = racerNo;
                            if (racerNo >= self->humanCount) {
                                playerIcon = 4;
                            }
                            retired = 0;
                            if (self->racers[racerNo]->unk579[0]) {
                                retired = 1;
                            }
                            RaceResultHud_SetEntry(resultHud, i, characterId, i, mark, playerIcon, retired, 0, time, points, total);
                            RaceResultHud_SetEntryName(resultHud, i, SETUP(self)->racers[racerNo].nameId);
                        }
                    }
                    if (!self->unkFC) {
                        s32 i;

                        for (i = 0; i < self->racerCount; i++) {
                            VIEW(self)->places[i] = RaceRanking_GetPlace(self->ranking, i);
                        }
                    }
                    RaceResultHud_Open(resultHud);
                    VIEW(self)->unkF8 = 0;
                    HUD(self)->resultMode = 1;
                    if (!self->unkFC) {
                        ReplayRecorder_MarkEnd(self->object40);
                    }
                    if (self->humanCount == 1) {
                        RaceManager_CalcBattlePoints(self);
                    }
                    if (!self->unkFC) {
                        s32 i;
                        for (i = 0; i < self->viewCount; i++) {
                            StartDarken(self, i, 0, 120);
                        }
                    }
                } else if (VIEW(self)->finishTimer == 6) {
                    s32 i;

                    for (i = 0; i < self->humanCount; i++) {
                        void *notice = HUD(self)->notice[i];

                        if (notice != NULL) {
                            switch (self->racers[i]->finishState) {
                            case 1:
                                RaceNoticeHud_SetState(notice, 3);
                                break;
                            case 2:
                                RaceNoticeHud_SetState(notice, 8);
                                break;
                            case 3:
                                RaceNoticeHud_SetState(notice, 10);
                                break;
                            case 4:
                                RaceNoticeHud_SetState(notice, 18);
                                break;
                            }
                        }
                    }
                    if (VIEW(self)->newRecord) {
                        RaceTimeHud_SetState(HUD(self)->time, 3);
                    }
                }
            }
            break;
        case 9:
            RaceManager_UpdateRace(self, repeated);
            RaceManager_UpdateResultMenu(self);
            break;
        case 15: {
                s32 width;
                s32 height;
                void *layer;
                void *layer2;
                f32 aspect = 4.0f / 3.0f;
                s32 i;

                if (g_graphics->widescreen) {
                    aspect = 16.0f / 9.0f;
                }
                width = g_graphics->width;
                height = g_graphics->height;
                layer = SceneManager_GetLayer(g_sceneManager, 10);
                layer2 = SceneManager_GetLayer(g_sceneManager, 20);
                SceneLayer_SetViewport(layer, 0, 0, width, height);
                SceneLayer_SetScissor(layer, 0, 0, width, height);
                SceneLayer_SetViewport(layer2, 0, 0, width, height);
                SceneLayer_SetScissor(layer2, 0, 0, width, height);
                SceneLayer_SetAspect(layer, aspect);
                SceneLayer_SetAspect(layer2, aspect);
                SceneLayer_SetFovy(layer, 50.0f);
                SceneLayer_SetFovy(layer2, 50.0f);
                SoundManager_ClearLoopSounds(gSoundManager);
                SoundManager_ClearSoundAreas(gSoundManager);
                SoundManager_ResetEngineSounds(gSoundManager);
                SoundManager_SetListenerCount(gSoundManager, 1);
                SoundManager_StopAll(gSoundManager);
                if (gPadErrTask != NULL) {
                    for (i = 0; i < self->humanCount; i++) {
                        CPadErrTask_SetNeedConnect(gPadErrTask, SETUP(self)->racers[i].pad, 1);
                    }
                }
                RaceManager_Finalize(self);
                running = 0;
                break;
            }
        case 10:
            RaceManager_UpdateTutorialMessage(self);
            break;
        case 11:
            RaceManager_UpdateTutorialClear(self);
            break;
        case 14:
            RaceManager_UpdateFadeOut(self);
            break;
        }
        repeated = 1;
        if (!running) {
            break;
        }
        RaceVoice_Update(self->telop);
        SoundManager_Update(gSoundManager);
        RaceManager_StepFade(self);
        VIEW(self)->updateOddHalf = !VIEW(self)->updateOddHalf;
    }
    VIEW(self)->camerasEnabled = 1;
    if (self->state != 7 && self->pausedSound) {
        SoundManager_ResumeAll(gSoundManager, 0);
        self->pausedSound = 0;
    }
    if (checkPause) {
        RaceManager_CheckPause(self, 1, 0);
    }
    self->unk31A[0] = 0;
    return running;
}
}
#pragma cplusplus reset
