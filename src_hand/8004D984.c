typedef struct RankingData {
    RaceSetup *setup; /* 0x0 */
    Stage *stage; /* 0x4 */
    void *race; /* 0x8 RaceManager */
    void *tutorialStep; /* 0xC */
    s32 frame; /* 0x10 */
    s32 lap[8]; /* 0x14 */
    s32 maxLap[8]; /* 0x34 */
    f32 coursePos[8]; /* 0x54 */
    f32 progress[8]; /* 0x74 */
    f32 unk94[8];
    f32 prevProgress[8]; /* 0xB4 */
    s32 time[8]; /* 0xD4 */
    u32 flags[8]; /* 0xF4 1 new lap, 0x100 retired, 0x200 finished */
    RaceVec3 direction[8]; /* 0x114 */
    s32 racerAtPlace[8]; /* 0x174 */
    s32 place[8]; /* 0x194 */
    s32 retiredRacer[8]; /* 0x1B4 */
    s32 retiredCount; /* 0x1D4 */
    s32 finishedCount; /* 0x1D8 */
    s32 unk1DC[2];
    f32 startPos; /* 0x1E4 */
    f32 goalPos; /* 0x1E8 */
    s32 wait; /* 0x1EC */
    s32 lapTime[4]; /* 0x1F0 */
    s32 lapBonus[8]; /* 0x200 */
    u8 unk220;
} RankingData;
typedef struct TutorialStepView {
    u8 unk0[0x24];
    s16 startGrid;  /* 0x24 */
    u8 unk26[0x9C];
    s16 goalKind;   /* 0xC2 */
    s16 goalGrid;   /* 0xC4 */
} TutorialStepView;
void Stage_GetGridPosition(Stage *stage, s32 gridNo, RaceVec3 *pos, f32 *angle);
f32 Stage_FindCoursePosition(Stage *stage, const RaceVec3 *pos, RaceVec3 *direction, f32 lastPos);

/* Puts the ranking back to the start of a race: no laps, no times, and the places in the order of the racer
 * numbers. */
void RaceRanking_Reset(RankingData *self) {
    s32 i;

    self->frame = 0;
    for (i = 0; i < 8; i++) {
        self->lap[i] = 0;
        self->maxLap[i] = 0;
        /* -1 = not known yet. */
        self->coursePos[i] = -1.0f;
        self->progress[i] = -1.0f;
        self->unk94[i] = -1.0f;
        self->prevProgress[i] = -1.0f;
        self->time[i] = 0;
        self->racerAtPlace[i] = i;
        self->retiredRacer[i] = -1;
        self->flags[i] = 0;
        self->lapBonus[i] = 0;
    }
    self->retiredCount = 0;
    self->finishedCount = 0;
    self->unk1DC[0] = 0;
    self->unk1DC[1] = 0;
    for (i = 0; i < 8; i++) {
        /* place is the reverse table: racer number to place. */
        self->place[self->racerAtPlace[i]] = i;
    }
    /* In a tutorial, start and goal are places on the course grid. */
    if (self->tutorialStep != NULL) {
        RaceVec3 pos;
        f32 angle;
        TutorialStepView *step = self->tutorialStep;

        Stage_GetGridPosition(self->stage, step->startGrid, &pos, &angle);
        self->startPos = Stage_FindCoursePosition(self->stage, &pos, NULL, -1.0f);
        self->goalPos = self->startPos;
        step = self->tutorialStep;
        /* Only these kinds have a goal place of their own; otherwise the goal is the start. */
        if (step->goalKind == 0 || step->goalKind == 1 || step->goalKind == 4) {
            Stage_GetGridPosition(self->stage, step->goalGrid, &pos, &angle);
            self->goalPos = Stage_FindCoursePosition(self->stage, &pos, NULL, -1.0f);
        }
    }
    self->wait = 0;
    for (i = 0; i < 4; i++) {
        self->lapTime[i] = 0;
    }
    self->unk220 = 0;
}
