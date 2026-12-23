/* game/race1/race_race_manager_2__8004414C.c: RaceManager_ResetRace. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8004414C size 0x5A0 tested: resets stage, racers, HUD, ranking and recorder | live: off at Race Again: laps stay 1 instead of 0 */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
typedef struct RacerView { u8 unk0[0x42C]; RaceVec3 pos; } RacerView;
typedef struct Shot { u8 unk0[0x140]; } Shot;
typedef struct RacerSetupView {
    s32 unk0;
    s32 characterId;     /* 0x4 */
    u8 unk8[8];
    s32 startRank;       /* 0x10 */
    u8 unk14[0xC];
    s16 speedLevel;      /* 0x20 */
    s16 accelLevel;      /* 0x22 */
    s16 handlingLevel;   /* 0x24 */
    s16 unk26;
    u8 unk28[0xC];
} RacerSetupView;
typedef struct RaceSetupView { s32 mode; u8 unk4[0x28]; RacerSetupView racers[8]; } RaceSetupView;
typedef struct RaceHudParts {
    void *unk0[5];
    void *life[4];     /* 0x14 */
    void *gauge[4];    /* 0x24 */
    u8 unk34[0x54];
    void *racerStatus; /* 0x88 */
    void *map;         /* 0x8C */
} RaceHudParts;
typedef struct RaceManagerView {
    RaceSetupView *setup;
    u8 unk4[4];
    void *racers[8];          /* 0x8 */
    void *stage;              /* 0x28 */
    void *ranking;            /* 0x2C */
    void *cameras[4];         /* 0x30 */
    void *recorder;           /* 0x40 */
    Shot *shots;              /* 0x44, 50 of them */
    void *voice;              /* 0x48 */
    void *collision;
    RaceHudParts *hud;        /* 0x50 */
    void *aiDifficulty;       /* 0x54 */
    u8 unk58[0x6C];
    s32 serial;               /* 0xC4 */
    u8 unkC8[0x14];
    s32 racerCount;           /* 0xDC */
    s32 cameraCount;          /* 0xE0 */
    u8 unkE4[8];
    s32 humanCount;           /* 0xEC */
    s32 unkF0;
    s32 unkF4;
    u8 unkF8[0x14];
    s32 unk10C;
    u8 unk110[0x2C];
    s32 unk13C;
    u8 unk140[8];
    s32 newRecord;            /* 0x148 */
    u32 hudFlagsA[8];         /* 0x14C */
    u32 hudFlagsB[8];         /* 0x16C */
    s32 hudSetCard[8][3];     /* 0x18C */
    s32 hudHand[8][6];        /* 0x1EC */
    s32 hudValue[8];          /* 0x2AC */
    u8 unk2CC[0x12];
    u8 darkenActive[4];       /* 0x2DE */
    u8 darkenKind[4];         /* 0x2E2 */
    u8 unk2E6[2];
    s32 darkenTimer[4];       /* 0x2E8 */
    u8 unk2F8[0x14];
    u8 unk30C;
    u8 unk30D[3];
    s32 unk310;
    u8 unk314[7];
    u8 unk31B;
    s32 unk31C;
    u8 unk320[0xC];
    s32 unk32C[4][8];         /* 0x32C [player][racer] */
    u8 unk3AC[0x20];
    s32 unk3CC[4];
    s16 unk3DC[4];
    s16 unk3E4;
    u8 unk3E6[4];
    u8 unk3EA[2];
    s32 unk3EC[4];
    s32 unk3FC;
    u8 hideHud;               /* 0x400 wanted state */
    u8 hudHidden;             /* 0x401 current state */
    u8 unk402[0xF];
    u8 updateOddHalf;         /* 0x411 */
} RaceManagerView;
typedef struct FontMgr { u8 unk0[0x43808]; u8 visible; } FontMgr;
extern FontMgr *gFontMgr;
void ReplayRecorder_Reset(void *recorder);
void Racer_SetSpeedLevel(void *racer, s32 level);
void Racer_SetAccelLevel(void *racer, s32 level);
void Racer_SetHandlingLevel(void *racer, s32 level);
void Racer_SetLifeBonus(void *racer, s16 value);
void Racer_Reset(void *racer);
void *Racer_GetDuel(void *racer);
void RacerDuel_SetDestinyDrawThreshold(void *duel, s32 value);
void Racer_SetFlags(void *racer, u32 flags);
u32 Racer_GetFlags(void *racer);
s32 Racer_GetSpeedLevel(void *racer);
s32 Racer_GetLifePoints(void *racer);
void RaceCamera_Reset(void *camera);
void Stage_Reset(void *stage);
void RaceRanking_Reset(void *ranking);
void RaceAIData_ClearFlag8_A(void *ai);
void RaceHud_Reset(void *hud);
void RaceVoice_Reset(void *voice);
void RaceGaugeHud_SetVisible(void *hud, s32 visible);
void RaceGaugeHud_SetSpeedLevel(void *hud, s32 level);
void RaceLifeHud_SetVisible(void *hud, s32 visible);
void RaceLifeHud_SetValue(void *hud, s16 value);
void RacerStatusHud_SetRacer(void *hud, s32 row, s32 characterId, s32 playerIcon);
void RacerStatusHud_SetLife(void *hud, s32 row, s16 life);
void RacerStatusHud_SetRank(void *hud, s32 row, s32 rank);
void CRaceMapHud_SetVisible(void *hud, s32 visible);
void CRaceMapHud_SetLap(void *hud, s32 icon, s32 a);
void CRaceMapHud_SetIconPos(void *hud, s32 icon, RaceVec3 *pos);
void Shot_Kill(void *shot);
void SceneLayer_SetFadeEnabled(void *layer, s32 enabled);
void SceneLayer_SetFlags(void *layer, u32 flags);
void SceneLayer_ClearFlags(void *layer, u32 flags);

static inline void *GetGauge(RaceHudParts *hud, s32 i) {
    return hud->gauge[i];
}

static inline void *GetLife(RaceHudParts *hud, s32 i) {
    return hud->life[i];
}

static inline void *GetStatus(RaceHudParts *hud) {
    return hud->racerStatus;
}

static inline void *GetMap(RaceHudParts *hud) {
    return hud->map;
}

static inline void UpdateHudHidden(RaceManagerView *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);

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

/* Puts the whole race back to its start: racers, cameras, course, ranking, display and all counters. It is used
 * before every start, for a restart and before a replay. */
void RaceManager_ResetRace(RaceManagerView *self) {
    s32 j;
    s32 i;

    /* The recording starts from frame 0 again. */
    ReplayRecorder_Reset(self->recorder);
    for (i = 0; i < self->racerCount; i++) {
        /* Tuning levels and life bonus come from the race settings. */
        Racer_SetSpeedLevel(self->racers[i], self->setup->racers[i].speedLevel);
        Racer_SetAccelLevel(self->racers[i], self->setup->racers[i].accelLevel);
        Racer_SetHandlingLevel(self->racers[i], self->setup->racers[i].handlingLevel);
        Racer_SetLifeBonus(self->racers[i], self->setup->racers[i].unk26);
        Racer_Reset(self->racers[i]);
        /* Ten points are needed for a Destiny Draw. */
        RacerDuel_SetDestinyDrawThreshold(Racer_GetDuel(self->racers[i]), 10);
        if (self->setup->mode == 1) {
            /* Flag 8: in survival mode a racer is out when his life points are gone. */
            Racer_SetFlags(self->racers[i], 8);
        }
    }
    for (i = 0; i < self->cameraCount; i++) {
        RaceCamera_Reset(self->cameras[i]);
    }
    for (i = 0; i < 4; i++) {
        SceneLayer_SetFadeEnabled(SceneManager_GetLayer(g_sceneManager, i + 10), 0);
        /* No view is darkened. */
        self->darkenActive[i] = 0;
        self->darkenKind[i] = 0;
        self->darkenTimer[i] = 0;
    }
    Stage_Reset(self->stage);
    RaceRanking_Reset(self->ranking);
    RaceAIData_ClearFlag8_A(self->aiDifficulty);
    RaceHud_Reset(self->hud);
    for (s32 i = 0; i < self->humanCount; i++) {
        /* Display of each human player. */
        void *gauge = GetGauge(self->hud, i);

        RaceGaugeHud_SetVisible(gauge, 1);
        RaceGaugeHud_SetSpeedLevel(gauge, Racer_GetSpeedLevel(self->racers[i]));
    }
    /* With three or four players each view has its own life display. */
    if (self->humanCount >= 3) {
        for (s32 i = 0; i < self->humanCount; i++) {
            void *life = GetLife(self->hud, i);

            RaceLifeHud_SetVisible(life, 1);
            RaceLifeHud_SetValue(life, Racer_GetLifePoints(self->racers[i]));
        }
    }
    {
        /* List of all racers; icon 4 = computer, -1 = empty line. */
        void *status = GetStatus(self->hud);

        for (s32 i = 0; i < 8; i++) {
            if (i < self->racerCount) {
                if (i < self->humanCount) {
                    RacerStatusHud_SetRacer(status, i, self->setup->racers[i].characterId, i);
                } else {
                    RacerStatusHud_SetRacer(status, i, self->setup->racers[i].characterId, 4);
                }
                RacerStatusHud_SetLife(status, i, Racer_GetLifePoints(self->racers[i]));
                RacerStatusHud_SetRank(status, i, self->setup->racers[i].startRank);
            } else {
                RacerStatusHud_SetRacer(status, i, -1, 0);
            }
        }
    }
    {
        /* Course map with one icon for each racer that can be seen. */
        void *map = GetMap(self->hud);

        CRaceMapHud_SetVisible(map, 1);
        for (s32 i = 0; i < self->racerCount; i++) {
            if (i < self->humanCount) {
                CRaceMapHud_SetLap(map, i, 1);
            }
            if (!(Racer_GetFlags(self->racers[i]) & 0x10000000)) {
                RaceVec3 pos = ((RacerView *)self->racers[i])->pos;

                CRaceMapHud_SetIconPos(map, i, &pos);
            }
        }
    }
    RaceVoice_Reset(self->voice);
    for (i = 0; i < self->humanCount; i++) {
        for (s32 j = 0; j < self->racerCount; j++) {
            self->unk32C[i][j] = 0;
        }
        self->unk3E6[i] = 0;
        self->unk3EC[i] = -1;
        self->unk3CC[i] = 0;
        self->unk3DC[i] = -1;
    }
    self->unk3FC = 1200;
    self->unk3E4 = 0;
    self->unkF0 = 0;
    self->unkF4 = 0;
    self->unk10C = 0;
    /* Remove all projectiles. */
    for (s32 i = 0; i < 50; i++) {
        Shot_Kill(&self->shots[i]);
    }
    self->unk30C = 0;
    self->unk310 = 0;
    self->unk13C = 0;
    self->newRecord = 0;
    for (s32 i = 0; i < 8; i++) {
        /* Empty the status bits collected for the display. */
        self->hudFlagsA[i] = 0;
        self->hudFlagsB[i] = 0;
        for (s32 j = 0; j < 3; j++) {
            self->hudSetCard[i][j] = 0;
        }
        for (j = 0; j < 6; j++) {
            self->hudHand[i][j] = 0;
        }
        self->hudValue[i] = 0;
    }
    self->serial = 0;
    self->unk31C = 900;
    self->hideHud = 0;
    self->unk31B = 0;
    UpdateHudHidden(self);
    self->updateOddHalf = 1;
}
}
#pragma cplusplus reset
