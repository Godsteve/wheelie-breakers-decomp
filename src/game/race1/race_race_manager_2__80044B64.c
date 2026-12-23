/* game/race1/race_race_manager_2__80044B64.c: RaceManager_StartVsIntro. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80044B64 size 0x1C4 tested: prepares state 2, plays c01_Start_Cam | live: off: state stays 1 */
#include "wb/race1.h"

typedef struct SetupRacerView {
    /* 0x00 */ s32 nameId;
    /* 0x04 */ s32 iconId;
    u8 unk8[0x2C];
} SetupRacerView; /* size 0x34 */
typedef struct SetupView {
    u8 unk0[0x58];
    /* 0x58 */ SetupRacerView racers[2];
} SetupView;
typedef struct SetupIntroView {
    u8 unk0[0x64];
    /* 0x64 */ s32 introNo;
} SetupIntroView;
extern const char sStartCamNames[][32];
void Stage_GetGridPosition(Stage *stage, s32 gridNo, RaceVec3 *pos, f32 *angle);
void *G3dResource_GetResAnmScnByName(G3dResource *resource, const char *name);
void RaceManager_UpdateIntroCamera(RaceManager *self, f32 frame, f32 angle);
void RaceManager_SetIntroRiderAnim(RaceManager *self, s16 rivalNo);
void Racer_SetIntroPose(void *racer, s32 pose, s32 a);
void RaceVoice_RequestNavi(void *voice, s16 kind, s16 naviNo, s16 delay);
void Stage_SetLensFlareEnabled(Stage *stage, s32 a);

/* Starts the introduction of the two opponents. Racer 1 is shown first, for 180 frames. */
void RaceManager_StartVsIntro(RaceManager *self) {
    s16 introNo;
    RaceVec3 gridPos;
    f32 gridAngle;
    f32 angle;
    void *rankingHud;
    s32 naviNo;
    s32 i;

    self->state = 2;
    self->introStep = 1;
    Racer_SetFlags(self->racers[0], 0x10000000);
    rankingHud = self->hud->part78;
    /* Names of both racers on the display. */
    for (i = 0; i < 2; i++) {
        RaceRankingHud_SetSlotText(rankingHud, i, ((SetupView *)self->setup)->racers[i].nameId, ((SetupView *)self->setup)->racers[i].iconId);
    }
    RaceRankingHud_Command(rankingHud, 5);
    Stage_GetGridPosition(self->stage, 0, &gridPos, &gridAngle);
    angle = gridAngle;
    /* Choose the camera movement; number 0 is replaced by 16 in sub mode 1. If the file has no such movement, number 0 is used. */
    introNo = ((SetupIntroView *)self->setup)->introNo;
    if (introNo == 0 && self->setup->subMode == 1) {
        introNo = 16;
    }
    if (G3dResource_GetResAnmScnByName(self->resource5C, sStartCamNames[introNo]) != NULL) {
        self->introAnimNo = introNo;
        RaceManager_UpdateIntroCamera(self, 0.0f, angle);
    } else {
        self->introAnimNo = 0;
    }
    /* Sub mode 1: only the rider is shown at first (0x20000000 hides the bike). */
    if (self->setup->subMode == 1) {
        RaceManager_SetIntroRiderAnim(self, ((SetupIntroView *)self->setup)->introNo);
        Racer_SetFlags(self->racers[1], 0x20000000);
        Racer_SetIntroPose(self->racers[1], 1, 0);
    } else {
        Racer_SetIntroPose(self->racers[1], 1, 1);
    }
    Racer_ClearFlags(self->racers[1], 0x10000000);
    self->timer = 180;
    naviNo = 0;
    if (self->setup->flags & 1) {
        naviNo = 1;
    }
    /* Let the announcer speak; flag 1 of the settings chooses another line. */
    RaceVoice_RequestNavi(self->voice, 1, naviNo, -1);
    Stage_SetLensFlareEnabled(self->stage, 0);
}
