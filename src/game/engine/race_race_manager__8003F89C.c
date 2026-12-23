/* game/engine/race_race_manager__8003F89C.c: RaceManager_OnRacerFinish. Belongs to game/engine/race_race_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8003F89C size 0x1444 tested: called by Ranking when a racer passes the last lap, fills results | live: at the goal: finish state, GOAL!, results */
#include "wb/engine.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct FontMgr {
    u8 unk0[0x43808];
    u8 visible;
} FontMgr;
typedef struct RankingView {
    u8 unk0[0x1D4];
    s32 retiredCount; /* 0x1D4 */
} RankingView;
typedef struct VoiceView {
    u8 unk0[0x1E8];
    u8 raceOver; /* 0x1E8 */
} VoiceView;
typedef struct MessageHudView {
    u8 unk0[0xCC];
    s32 unkCC;
} MessageHudView;
typedef struct RaceHudView {
    u8 unk0[0x7C];
    void *time;             /* 0x7C RaceTimeHud */
    u8 unk80[0x8];
    void *racerStatus;      /* 0x88 RacerStatusHud */
    MessageHudView *part8C; /* 0x8C */
} RaceHudView;
typedef struct SaveSlotView {
    u8 unk0[0x8DC];
    s32 bestTime[1]; /* 0x8DC one per stage, 0 = none */
} SaveSlotView;
/* fields of RaceManager that the shared header does not name yet */
typedef struct FinishView {
    u8 unk0[0xE8];
    s32 finishTimer;     /* 0xE8 */
    s32 humanCount;      /* 0xEC */
    s32 finishedHumans;  /* 0xF0 */
    u8 unkF4[0x4C];
    u32 raceTime;        /* 0x140 */
    u8 unk144[0x4];
    s32 newRecord;       /* 0x148 */
    u8 unk14C[0x1C0];
    u8 lastRacerActive;  /* 0x30C countdown for the last racer runs */
    s32 lastRacerTimer;  /* 0x310 */
    u8 unk314[0xEC];
    u8 hideText;         /* 0x400 wanted */
    u8 textHidden;       /* 0x401 in effect */
    u8 unk402[0xA];
    s32 voiceVariant;    /* 0x40C */
} FinishView;
#define VIEW(self) ((FinishView *)(self))
#define HUD(self) ((RaceHudView *)(self)->hud)
#define RANKING(self) ((RankingView *)(self)->ranking)

/* navigator lines */
#define NAVI_GOAL 4
#define NAVI_WIN_BY_RETIRE 5
#define NAVI_RIVAL 6
#define NAVI_TIME_ATTACK 15
#define NAVI_HURRY 16

extern FontMgr *gFontMgr;
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
extern void *gGameData;
extern void *gSoundManager;
extern void *g_sceneManager;
f32 RaceRanking_GetTotalDistance(void *ranking, s32 racerNo);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
s32 RaceRanking_GetPlace(void *ranking, s32 racerNo);
void RaceRanking_SetDecidedFlag400(void *ranking, s32 racerNo);
void RaceRanking_AddRetired(void *ranking, s32 count, s32 racerNo);
void RaceVoice_RequestNavi(void *voice, s32 kind, s32 naviNo, s32 variant);
void Racer_StartRetireTimer(Racer *racer, s32 frames);
s32 Racer_GetRank(Racer *racer);
RacerDuel *Racer_GetDuel(Racer *racer);
s16 Racer_GetLifePoints(Racer *racer);
u32 Racer_GetFlags(Racer *racer);
void Racer_SetFinishState(Racer *racer, s16 state);
void Racer_SetAutoDrive(Racer *racer, s32 on);
void Racer_SetFlags(Racer *racer, u32 flags);
void Racer_StopSounds(Racer *racer);
s32 RacerDuel_IsPerfect(RacerDuel *duel);
void RacerDuel_ClearMonster(RacerDuel *duel);
void RaceCamera_RequestMode(RaceCamera *camera, s32 mode);
void RaceManager_SetupResultRanking(RaceManager *self);
void RaceManager_HideRacerHud(RaceManager *self, s32 racerNo);
SaveSlotView *GameData_GetActiveSlot(void *gameData);
void SoundManager_Stop(void *manager, s32 *handle, s32 frames);
void SoundManager_Play(void *manager, s32 sound, s32 *handle, s32 a, s32 b, f32 volume, f32 pitch);
void RaceTimeHud_SetState(void *hud, s32 state);
void RacerStatusHud_SetVisible(void *hud, s32 racerNo, s32 value);
void *SceneManager_GetLayer(void *manager, s32 layer);
void SceneLayer_SetFlags(void *layer, u32 flags);
void SceneLayer_ClearFlags(void *layer, u32 flags);

static inline void ApplyTextLayer(RaceManager *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);

    if (VIEW(self)->hideText) {
        if (!VIEW(self)->textHidden) {
            SceneLayer_SetFlags(layer, 0x20);
            gFontMgr->visible = 0;
            VIEW(self)->textHidden = 1;
        }
    } else if (VIEW(self)->textHidden) {
        SceneLayer_ClearFlags(layer, 0x20);
        gFontMgr->visible = 1;
        VIEW(self)->textHidden = 0;
    }
}

/* a racer reached the goal, or retired */
void RaceManager_OnRacerFinish(RaceManager *self, s32 racerNo, s32 retired) {
    s32 raceOver = 0;
    Racer **racer;
    s32 kind;
    s32 naviNo;
    s32 delay;

    if (self->setup->raceMode == 0) {
        if (self->state == 6) {
            f32 distance = RaceRanking_GetTotalDistance(self->ranking, 0);
            f32 rivalDistance = RaceRanking_GetTotalDistance(self->ranking, 1);

            if (racerNo == 0) {
                s32 rank;
                s32 perfect;
                f32 lead;

                Racer_StartRetireTimer(self->racers[racerNo], 0);
                rank = Racer_GetRank(self->racers[0]);
                perfect = RacerDuel_IsPerfect(Racer_GetDuel(self->racers[0]));
                lead = distance - rivalDistance;
                naviNo = self->setup->racers[0].characterId;
                if (naviNo > 0 && naviNo < 13 && lead >= 600.0f) {
                    kind = NAVI_RIVAL;
                } else {
                    kind = NAVI_GOAL;
                    if (rank == 0) {
                        Racer_SetFinishState(self->racers[0], 2);
                        if (perfect) {
                            naviNo = 0;
                        } else {
                            naviNo = 1;
                        }
                    } else {
                        Racer_SetFinishState(self->racers[0], 2);
                        if (lead < 500.0f) {
                            naviNo = 2;
                        } else {
                            naviNo = 4;
                        }
                    }
                }
                VIEW(self)->lastRacerActive = 0;
                RaceVoice_RequestNavi(self->telop, kind, naviNo, VIEW(self)->voiceVariant % 2);
                raceOver = 1;
                Racer_StartRetireTimer(self->racers[1], 0);
                Racer_SetAutoDrive(self->racers[1], 1);
                Racer_SetFlags(self->racers[1], 8);
                Racer_SetFinishState(self->racers[1], 3);
                Racer_StopSounds(self->racers[1]);
                RaceRanking_AddRetired(self->ranking, 1, 1);
                if (!self->unkFC) {
                    RaceCamera_RequestMode(self->cameras[0], 4);
                }
            } else {
                s32 characterId;

                Racer_GetRank(self->racers[racerNo]);
                RacerDuel_IsPerfect(Racer_GetDuel(self->racers[racerNo]));
                delay = -1;
                naviNo = 4;
                kind = NAVI_GOAL;
                characterId = self->setup->racers[1].characterId;
                if (characterId > 0 && characterId < 13) {
                    naviNo = characterId;
                    kind = NAVI_RIVAL;
                    delay = 2;
                }
                RaceVoice_RequestNavi(self->telop, kind, naviNo, delay);
                VIEW(self)->lastRacerActive = 0;
                raceOver = 1;
                Racer_StartRetireTimer(self->racers[0], 0);
                Racer_SetFlags(self->racers[0], 0x02000008);
                Racer_SetAutoDrive(self->racers[0], 1);
                Racer_SetFinishState(self->racers[0], 3);
                Racer_StopSounds(self->racers[0]);
                RaceRanking_AddRetired(self->ranking, 1, 0);
                if (!self->unkFC) {
                    RaceCamera_RequestMode(self->cameras[0], 4);
                }
                Racer_StartRetireTimer(self->racers[1], 0);
                Racer_SetAutoDrive(self->racers[1], 1);
                Racer_SetFinishState(self->racers[1], 2);
                Racer_StopSounds(self->racers[1]);
            }
        }
    } else if (self->setup->raceMode == 1) {
        if (self->setup->mode == 0) {
            if (self->state == 6) {
                self->finishCount++;
                Racer_SetFinishState(self->racers[racerNo], 1);
                Racer_StartRetireTimer(self->racers[racerNo], 0);
                if (racerNo == 0) {
                    s32 rank;
                    s32 perfect;
                    f32 distance;
                    f32 lead;

                    raceOver = 1;
                    rank = Racer_GetRank(self->racers[0]);
                    perfect = RacerDuel_IsPerfect(Racer_GetDuel(self->racers[0]));
                    distance = RaceRanking_GetTotalDistance(self->ranking, 0);
                    lead = distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1));
                    if (rank == 0 && (naviNo = self->setup->racers[0].characterId) > 0 && naviNo < 13 && lead >= 600.0f) {
                        kind = NAVI_RIVAL;
                        delay = 0;
                    } else {
                        kind = NAVI_GOAL;
                        if (rank == 0) {
                            if (perfect) {
                                naviNo = 0;
                            } else {
                                naviNo = 1;
                            }
                        } else {
                            naviNo = 4;
                            if (rank == 1) {
                                naviNo = 2;
                            }
                        }
                        delay = VIEW(self)->voiceVariant % 2;
                    }
                    VIEW(self)->lastRacerActive = 0;
                    RaceVoice_RequestNavi(self->telop, kind, naviNo, delay);
                    if (!self->unkFC) {
                        RaceCamera_RequestMode(self->cameras[0], 4);
                    }
                } else {
                    if (Racer_GetRank(self->racers[racerNo]) == 0) {
                        f32 distance = RaceRanking_GetTotalDistance(self->ranking, racerNo);

                        if (distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1)) > 600.0f) {
                            RaceVoice_RequestNavi(self->telop, NAVI_RIVAL, self->setup->racers[racerNo].characterId, 3);
                        }
                    }
                    if (self->finishCount == 7) {
                        VIEW(self)->lastRacerActive = 1;
                        VIEW(self)->lastRacerTimer = 1800;
                        if (Racer_GetLifePoints(self->racers[0]) > 0) {
                            RaceVoice_RequestNavi(self->telop, NAVI_HURRY, 4, -1);
                        }
                    }
                }
            } else if (self->state == 8 || self->state == 9) {
                Racer_SetFinishState(self->racers[racerNo], 1);
                Racer_StartRetireTimer(self->racers[racerNo], 0);
                RaceManager_SetupResultRanking(self);
            }
        } else {
            if (self->state == 6) {
                self->finishCount++;
                if (retired) {
                    Racer_SetFinishState(self->racers[racerNo], 4);
                    RacerDuel_ClearMonster(Racer_GetDuel(self->racers[racerNo]));
                    Racer_StartRetireTimer(self->racers[racerNo], 0);
                    if (racerNo == 0) {
                        VIEW(self)->lastRacerActive = 0;
                        raceOver = 1;
                        RaceVoice_RequestNavi(self->telop, NAVI_GOAL, 4, -1);
                        if (!self->unkFC) {
                            RaceCamera_RequestMode(self->cameras[0], 4);
                        }
                        if (RANKING(self)->retiredCount == self->racerCount - 1) {
                            s32 winner = RaceRanking_GetRacerAtPlace(self->ranking, 0);

                            Racer_SetFinishState(self->racers[winner], 2);
                            Racer_StartRetireTimer(self->racers[winner], 0);
                            Racer_SetAutoDrive(self->racers[winner], 1);
                            Racer_StopSounds(self->racers[winner]);
                            RaceRanking_GetPlace(self->ranking, winner);
                            RaceRanking_SetDecidedFlag400(self->ranking, winner);
                        }
                    }
                } else {
                    Racer_SetFinishState(self->racers[racerNo], 1);
                    Racer_StartRetireTimer(self->racers[racerNo], 0);
                    if (racerNo == 0) {
                        s32 rank;
                        s32 perfect;
                        f32 distance;
                        f32 lead;

                        raceOver = 1;
                        rank = Racer_GetRank(self->racers[0]);
                        perfect = RacerDuel_IsPerfect(Racer_GetDuel(self->racers[0]));
                        distance = RaceRanking_GetTotalDistance(self->ranking, 0);
                        lead = distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1));
                        if (rank == 0 && (naviNo = self->setup->racers[0].characterId) > 0 && naviNo < 13 && lead >= 600.0f) {
                            kind = NAVI_RIVAL;
                            delay = 0;
                        } else {
                            kind = NAVI_GOAL;
                            if (rank == 0) {
                                if (perfect) {
                                    naviNo = 0;
                                } else {
                                    naviNo = 1;
                                }
                            } else {
                                naviNo = 4;
                                if (rank == 1) {
                                    naviNo = 2;
                                }
                            }
                            delay = VIEW(self)->voiceVariant % 2;
                        }
                        VIEW(self)->lastRacerActive = 0;
                        RaceVoice_RequestNavi(self->telop, kind, naviNo, delay);
                        if (!self->unkFC) {
                            RaceCamera_RequestMode(self->cameras[0], 4);
                        }
                    } else if (Racer_GetRank(self->racers[racerNo]) == 0) {
                        f32 distance = RaceRanking_GetTotalDistance(self->ranking, racerNo);

                        if (distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1)) > 600.0f) {
                            RaceVoice_RequestNavi(self->telop, NAVI_RIVAL, self->setup->racers[racerNo].characterId, 3);
                        }
                    }
                }
                if (racerNo != 0 && self->finishCount == 7) {
                    if (RANKING(self)->retiredCount == self->racerCount - 1 && !(Racer_GetFlags(self->racers[0]) & 0x400)) {
                        s32 place;

                        Racer_SetFinishState(self->racers[0], 2);
                        Racer_SetAutoDrive(self->racers[0], 1);
                        Racer_StartRetireTimer(self->racers[0], 0);
                        Racer_StopSounds(self->racers[0]);
                        place = RaceRanking_GetPlace(self->ranking, 0);
                        RaceRanking_SetDecidedFlag400(self->ranking, 0);
                        RaceManager_HideRacerHud(self, 0);
                        raceOver = 1;
                        if (!self->unkFC) {
                            RaceCamera_RequestMode(self->cameras[0], 4);
                        }
                        RacerDuel_IsPerfect(Racer_GetDuel(self->racers[0]));
                        if (place == 0 && (naviNo = self->setup->racers[0].characterId) > 0 && naviNo < 13) {
                            kind = NAVI_RIVAL;
                            delay = 0;
                        } else {
                            kind = NAVI_WIN_BY_RETIRE;
                            if (place == 0) {
                                naviNo = 0;
                            } else {
                                naviNo = 4;
                                if (place == 1) {
                                    naviNo = 2;
                                }
                            }
                            delay = 1;
                        }
                        VIEW(self)->lastRacerActive = 0;
                        RaceVoice_RequestNavi(self->telop, kind, naviNo, delay);
                    } else {
                        VIEW(self)->lastRacerActive = 1;
                        VIEW(self)->lastRacerTimer = 1800;
                        if (Racer_GetLifePoints(self->racers[0]) > 0) {
                            RaceVoice_RequestNavi(self->telop, NAVI_HURRY, 4, -1);
                        }
                    }
                }
            } else if (self->state == 8 || self->state == 9) {
                Racer **racer;

                if (retired) {
                    racer = &self->racers[racerNo];
                    Racer_SetFinishState(*racer, 4);
                    RacerDuel_ClearMonster(Racer_GetDuel(*racer));
                } else {
                    racer = &self->racers[racerNo];
                    Racer_SetFinishState(*racer, 1);
                }
                Racer_StartRetireTimer(*racer, 0);
                RaceManager_SetupResultRanking(self);
            }
        }
    } else if (self->setup->raceMode == 2) {
        if (self->setup->mode == 0) {
            if (self->state == 6) {
                self->finishCount++;
                Racer_SetFinishState(self->racers[racerNo], 1);
                Racer_StartRetireTimer(self->racers[racerNo], 0);
                if (racerNo < self->humanCount) {
                    s32 rank = Racer_GetRank(self->racers[racerNo]);
                    s32 perfect = RacerDuel_IsPerfect(Racer_GetDuel(self->racers[racerNo]));
                    f32 distance = RaceRanking_GetTotalDistance(self->ranking, racerNo);
                    f32 lead = distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1));

                    if (rank == 0 && (naviNo = self->setup->racers[racerNo].characterId) > 0 && naviNo < 13 && lead >= 600.0f) {
                        kind = NAVI_RIVAL;
                    } else {
                        kind = NAVI_GOAL;
                        if (rank == 0) {
                            if (perfect) {
                                naviNo = 0;
                            } else {
                                naviNo = 1;
                            }
                        } else {
                            naviNo = 4;
                            if (rank == 1) {
                                naviNo = 2;
                            }
                        }
                    }
                    RaceVoice_RequestNavi(self->telop, kind, naviNo, VIEW(self)->voiceVariant % 2);
                    VIEW(self)->lastRacerActive = 0;
                    if (!self->unkFC) {
                        RaceCamera_RequestMode(self->cameras[racerNo], 4);
                    }
                } else if (Racer_GetRank(self->racers[racerNo]) == 0) {
                    f32 distance = RaceRanking_GetTotalDistance(self->ranking, racerNo);

                    if (distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1)) > 600.0f) {
                        RaceVoice_RequestNavi(self->telop, NAVI_RIVAL, self->setup->racers[racerNo].characterId, 3);
                    }
                }
                if (self->setup->racers[racerNo].type == 0) {
                    VIEW(self)->finishedHumans++;
                    if (self->humanCount == VIEW(self)->finishedHumans) {
                        raceOver = 1;
                        VIEW(self)->lastRacerActive = 0;
                    }
                }
                if (!raceOver && self->finishCount == self->racerCount - 1) {
                    s32 active;
                    s32 i;

                    VIEW(self)->lastRacerActive = 1;
                    VIEW(self)->lastRacerTimer = 1800;
                    active = -1;
                    for (i = 0; i < self->humanCount; i++) {
                        if (self->racers[i]->finishState == 0) {
                            active = i;
                            break;
                        }
                    }
                    if (active >= 0 && Racer_GetLifePoints(self->racers[active]) > 0) {
                        RaceVoice_RequestNavi(self->telop, NAVI_HURRY, 4, -1);
                    }
                }
            } else if (self->state == 8 || self->state == 9) {
                Racer_SetFinishState(self->racers[racerNo], 1);
                Racer_StartRetireTimer(self->racers[racerNo], 0);
                RaceManager_SetupResultRanking(self);
            }
        } else {
            if (self->state == 6) {
                self->finishCount++;
                if (retired) {
                    Racer_SetFinishState(self->racers[racerNo], 4);
                    RacerDuel_ClearMonster(Racer_GetDuel(self->racers[racerNo]));
                    Racer_StartRetireTimer(self->racers[racerNo], 0);
                    if (racerNo < self->humanCount) {
                        Racer_GetRank(self->racers[racerNo]);
                        RacerDuel_IsPerfect(Racer_GetDuel(self->racers[racerNo]));
                        RaceRanking_GetTotalDistance(self->ranking, 0);
                        RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1));
                        RaceVoice_RequestNavi(self->telop, NAVI_GOAL, 4, -1);
                        if (!self->unkFC) {
                            RaceCamera_RequestMode(self->cameras[racerNo], 4);
                        }
                        VIEW(self)->lastRacerActive = 0;
                        VIEW(self)->finishedHumans++;
                        if (self->humanCount == VIEW(self)->finishedHumans) {
                            raceOver = 1;
                            if (RANKING(self)->retiredCount == self->racerCount - 1) {
                                s32 winner = RaceRanking_GetRacerAtPlace(self->ranking, 0);

                                Racer_SetFinishState(self->racers[winner], 2);
                                Racer_StartRetireTimer(self->racers[winner], 0);
                                Racer_SetAutoDrive(self->racers[winner], 1);
                                Racer_StopSounds(self->racers[winner]);
                                RaceRanking_GetPlace(self->ranking, winner);
                                RaceRanking_SetDecidedFlag400(self->ranking, winner);
                            }
                        }
                    }
                    if (!raceOver && self->finishCount == self->racerCount - 1) {
                        s32 retiredCount = RANKING(self)->retiredCount;
                        s32 winner = RaceRanking_GetRacerAtPlace(self->ranking, 0);

                        if (retiredCount == self->racerCount - 1 && !(Racer_GetFlags(self->racers[winner]) & 0x400)) {
                            s32 place;

                            Racer_SetFinishState(self->racers[winner], 2);
                            Racer_StartRetireTimer(self->racers[winner], 0);
                            Racer_SetAutoDrive(self->racers[winner], 1);
                            Racer_StopSounds(self->racers[winner]);
                            place = RaceRanking_GetPlace(self->ranking, winner);
                            RaceRanking_SetDecidedFlag400(self->ranking, winner);
                            RaceManager_HideRacerHud(self, winner);
                            raceOver = 1;
                            if (winner < self->humanCount && !self->unkFC) {
                                RaceCamera_RequestMode(self->cameras[winner], 4);
                            }
                            RacerDuel_IsPerfect(Racer_GetDuel(self->racers[winner]));
                            if (place == 0 && (naviNo = self->setup->racers[winner].characterId) > 0 && naviNo < 13) {
                                kind = NAVI_RIVAL;
                            } else {
                                kind = NAVI_WIN_BY_RETIRE;
                                if (place == 0) {
                                    naviNo = 0;
                                } else {
                                    naviNo = 4;
                                    if (place == 1) {
                                        naviNo = 2;
                                    }
                                }
                            }
                            VIEW(self)->lastRacerActive = 0;
                            RaceVoice_RequestNavi(self->telop, kind, naviNo, 1);
                        } else {
                            s32 active;
                            s32 i;

                            VIEW(self)->lastRacerActive = 1;
                            VIEW(self)->lastRacerTimer = 1800;
                            active = -1;
                            for (i = 0; i < self->humanCount; i++) {
                                if (self->racers[i]->finishState == 0) {
                                    active = i;
                                    break;
                                }
                            }
                            if (active >= 0 && Racer_GetLifePoints(self->racers[active]) > 0) {
                                RaceVoice_RequestNavi(self->telop, NAVI_HURRY, 4, -1);
                            }
                        }
                    }
                } else {
                    Racer_SetFinishState(self->racers[racerNo], 1);
                    Racer_StartRetireTimer(self->racers[racerNo], 0);
                    if (racerNo < self->humanCount) {
                        s32 rank = Racer_GetRank(self->racers[racerNo]);
                        s32 perfect = RacerDuel_IsPerfect(Racer_GetDuel(self->racers[racerNo]));

                        if (rank == 0) {
                            if (perfect) {
                                naviNo = 0;
                            } else {
                                naviNo = 1;
                            }
                        } else {
                            naviNo = 4;
                            if (rank == 1) {
                                naviNo = 2;
                            }
                        }
                        RaceVoice_RequestNavi(self->telop, NAVI_GOAL, naviNo, VIEW(self)->voiceVariant % 2);
                        if (!self->unkFC) {
                            RaceCamera_RequestMode(self->cameras[racerNo], 4);
                        }
                        VIEW(self)->lastRacerActive = 0;
                        VIEW(self)->finishedHumans++;
                        if (self->humanCount == VIEW(self)->finishedHumans) {
                            raceOver = 1;
                        }
                    } else if (Racer_GetRank(self->racers[racerNo]) == 0) {
                        f32 distance = RaceRanking_GetTotalDistance(self->ranking, racerNo);

                        if (distance - RaceRanking_GetTotalDistance(self->ranking, RaceRanking_GetRacerAtPlace(self->ranking, 1)) > 600.0f) {
                            RaceVoice_RequestNavi(self->telop, NAVI_RIVAL, self->setup->racers[racerNo].characterId, 3);
                        }
                    }
                    if (!raceOver && self->finishCount == self->racerCount - 1) {
                        s32 active;
                        s32 i;

                        VIEW(self)->lastRacerActive = 1;
                        VIEW(self)->lastRacerTimer = 1800;
                        active = -1;
                        for (i = 0; i < self->humanCount; i++) {
                            if (self->racers[i]->finishState == 0) {
                                active = i;
                                break;
                            }
                        }
                        if (active >= 0 && Racer_GetLifePoints(self->racers[active]) > 0) {
                            RaceVoice_RequestNavi(self->telop, NAVI_HURRY, 4, -1);
                        }
                    }
                }
            } else if (self->state == 8 || self->state == 9) {

                if (retired) {
                    racer = &self->racers[racerNo];
                    Racer_SetFinishState(*racer, 4);
                    RacerDuel_ClearMonster(Racer_GetDuel(*racer));
                } else {
                    racer = &self->racers[racerNo];
                    Racer_SetFinishState(*racer, 1);
                }
                Racer_StartRetireTimer(*racer, 0);
                RaceManager_SetupResultRanking(self);
            }
        }
    } else if (self->setup->raceMode == 3) {
    } else if (self->setup->raceMode == 4) {
        s32 *bestTime;

        Racer_SetFinishState(self->racers[racerNo], 1);
        self->state = 8;
        VIEW(self)->finishTimer = 180;
        bestTime = &GameData_GetActiveSlot(gGameData)->bestTime[self->setup->stageId];
        if (*bestTime == 0 || VIEW(self)->raceTime < *bestTime) {
            *bestTime = VIEW(self)->raceTime;
        }
        SoundManager_Stop(gSoundManager, &self->bgmHandle, 10);
        SoundManager_Play(gSoundManager, 24, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
        naviNo = 0;
        if (VIEW(self)->newRecord) {
            RaceTimeHud_SetState(HUD(self)->time, 2);
            naviNo = 1;
        }
        RaceVoice_RequestNavi(self->telop, NAVI_TIME_ATTACK, naviNo, -1);
        if (!self->unkFC) {
            RaceCamera_RequestMode(self->cameras[0], 0);
        }
    }
    if (raceOver) {
        self->state = 8;
        VIEW(self)->finishTimer = 180;
        VIEW(self)->hideText = 0;
        ApplyTextLayer(self);
        SoundManager_Stop(gSoundManager, &self->bgmHandle, 10);
        if (self->racers[RaceRanking_GetRacerAtPlace(self->ranking, 0)]->isHuman) {
            SoundManager_Play(gSoundManager, 24, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
        } else {
            SoundManager_Play(gSoundManager, 25, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
        }
        {
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                Racer_StopSounds(self->racers[racerNo]);
            }
        }
        self->soundEnabled = 0;
        ((VoiceView *)self->telop)->raceOver = 1;
        {
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                RacerStatusHud_SetVisible(HUD(self)->racerStatus, i, 0);
            }
        }
        HUD(self)->part8C->unkCC = 0;
    }
    RaceManager_HideRacerHud(self, racerNo);
    if (racerNo >= 0) {
        Racer_SetAutoDrive(self->racers[racerNo], 1);
        Racer_StopSounds(self->racers[racerNo]);
    }
}
