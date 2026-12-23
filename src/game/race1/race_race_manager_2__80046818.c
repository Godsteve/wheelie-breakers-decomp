/* game/race1/race_race_manager_2__80046818.c: RaceManager_SetupTutorialStep. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80046818 size 0x27C tested: places racer, monster and stage for the current tutorial step | live: clear.s01: off, step counter runs to 3 and the game hangs in state 11; on, state 10 of the next step */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct TutorialStep {
    s32 unk0;
    u32 textIds[4];       /* 0x4, group * 1000000 + line number in decimal digits */
    u8 unk14[0x10];
    s16 startGrid;        /* 0x24 */
    s16 setup[0x26];      /* 0x26 */
    s16 rivalFlags;       /* 0x72 */
    s16 rivalGrid;        /* 0x74, -1 no rival */
    s16 rivalSetup[0x26]; /* 0x76 */
    s16 goalKind;         /* 0xC2 */
    s16 goalGrid;         /* 0xC4 */
    u8 unkC6[6];
} TutorialStep;
typedef struct TutorialLesson { s32 stepCount; TutorialStep *steps; } TutorialLesson;
typedef struct PauseMenuView { u8 unk0[0x194]; const char *helpText[4]; } PauseMenuView;
extern void *gTextData;
extern char lbl_80244CE8[];
TutorialLesson *TutorialData_GetLesson(void *tutorialData, s32 lesson);
void Stage_GetGridPosition(Stage *stage, s32 gridNo, RaceVec3 *pos, f32 *angle);
void Stage_SetGoalLinePosition(Stage *stage, s32 gridNo);
void Racer_SetStartPos(void *racer, const RaceVec3 *pos, f32 angle);
void Racer_Reset(void *racer);
void Racer_ApplyTutorialSetup(void *racer, const s16 *setup);
void Racer_SetTutorialControl(void *racer, s32 enabled);
void Racer_SetControlEnabled(void *racer, s32 enabled);
void Racer_SetFlags(void *racer, u32 flags);
void RaceRanking_SetTutorialStep(void *ranking, TutorialStep *step);
void RaceRanking_Reset(void *ranking);
char *TextData_GetText(void *textData, s32 group, s32 page, s32 line);
void CRacePauseMenu_SetState(void *menu, s32 selection, s32 state);
void RaceCamera_Reset(void *camera);

static inline PauseMenuView *GetMenu(RaceHud *hud) {
    return (PauseMenuView *)hud->part90;
}

/* Sets up one step of a tutorial lesson: places the player and the rival, gives them the cards of the step,
 * sets the goal and opens the message window. */
void RaceManager_SetupTutorialStep(RaceManager *self) {
    TutorialStep *step = &TutorialData_GetLesson(self->res->tutorialData, self->setup->tutorialLesson)->steps[self->tutorialStep];
    RaceVec3 pos;
    f32 angle;

    /* Place the player and give him the cards and values of the step. */
    Stage_GetGridPosition(self->stage, step->startGrid, &pos, &angle);
    {
        RaceVec3 startPos = pos;

        Racer_SetStartPos(self->racers[0], &startPos, angle);
    }
    Racer_Reset(self->racers[0]);
    Racer_ApplyTutorialSetup(self->racers[0], step->setup);
    /* The same for the rival, if the step has one (a grid number below 0 means none). */
    if (step->rivalGrid >= 0) {
        Stage_GetGridPosition(self->stage, step->rivalGrid, &pos, &angle);
        {
            RaceVec3 startPos = pos;

            Racer_SetStartPos(self->racers[1], &startPos, angle);
        }
        Racer_Reset(self->racers[1]);
        Racer_ApplyTutorialSetup(self->racers[1], step->rivalSetup);
        /* Bit 0: the rival is steered by the tutorial controller. */
        if (step->rivalFlags & 1) {
            Racer_SetTutorialControl(self->racers[1], 1);
        } else {
            Racer_SetTutorialControl(self->racers[1], 0);
        }
    } else {
        /* No rival: hide racer 1. */
        Racer_SetFlags(self->racers[1], 0x10000000);
    }
    /* Nobody may drive while the message is open. */
    Racer_SetControlEnabled(self->racers[0], 0);
    Racer_SetControlEnabled(self->racers[1], 0);
    RaceRanking_SetTutorialStep(self->ranking, step);
    RaceRanking_Reset(self->ranking);
    /* Goal kinds 0, 1 and 4 use a goal line; 0x100 = it is visible, 0x200 = it is off. */
    if (step->goalKind == 0 || step->goalKind == 4 || step->goalKind == 1) {
        Stage_SetGoalLinePosition(self->stage, step->goalGrid);
        self->stage->flags |= 0x100;
        self->stage->flags &= ~0x200;
    } else {
        self->stage->flags |= 0x200;
        self->stage->flags &= ~0x100;
    }
    /* Up to four lines of help text; 0 = empty line. */
    PauseMenuView *menu = GetMenu(self->hud);

    for (s32 i = 0; i < 4; i++) {
        if (step->textIds[i] == 0) {
            menu->helpText[i] = &lbl_80244CE8[0xF];
        } else {
            /* The text number is made of three parts: millions, the next two digits, and the last four digits. */
            menu->helpText[i] = TextData_GetText(gTextData, step->textIds[i] / 1000000, step->textIds[i] / 10000 % 100, step->textIds[i] % 10000);
        }
    }
    CRacePauseMenu_SetState(menu, 0, 7);
    RaceCamera_Reset(self->cameras[0]);
    /* State 10 = tutorial message. */
    self->state = 10;
}
}
#pragma cplusplus reset
