/* game/race1/race_race_resource.c  0x80048E7C-0x800491C8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

RaceResource *RaceResource_ctor(RaceResource *self);
extern BikeParam *gBikeParams[8];

/* 80048E7C size 0x34C likely: clears all file pointers and sets up gBikeParams | live: ran only where expected */
/* Constructor of the store for all race files: every pointer is NULL and the standard settings are made.
 * Loading starts in RaceResource_StartLoad. */
RaceResource *RaceResource_ctor(RaceResource *self) {
    s32 i;
    s32 j;

    /* Bike and rider of eight racers in two levels of detail. */
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 2; j++) {
            self->bikeModel[j][i] = NULL;
            self->bikeModel[j + 2][i] = NULL;
            self->riderModel[j][i] = NULL;
            self->riderModel[j + 2][i] = NULL;
            self->bikeTexture[j][i] = NULL;
            self->riderTexture[j][i] = NULL;
        }
        self->bikeParamText[i] = NULL;
        gBikeParams[i] = NULL;
    }
    /* Files of the course. */
    self->stageModel = NULL;
    self->stageSky = NULL;
    self->stagePos = NULL;
    self->stageArea = NULL;
    self->stageInfo = NULL;
    self->stageCam = NULL;
    self->chrStartCam = NULL;
    for (i = 0; i < 100; i++) {
        self->raceGui[i] = NULL;
    }
    self->stageHit = NULL;
    /* Monsters, also in two levels of detail. */
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 2; j++) {
            self->monsterModel[j][i] = NULL;
            self->monsterModel[j + 2][i] = NULL;
            self->monsterTexture[j][i] = NULL;
        }
    }
    self->stagePath = NULL;
    self->stageAiPath = NULL;
    self->stageOutline[0] = NULL;
    self->stageOutline[1] = NULL;
    /* Files that every race needs. */
    self->bikeShadow = NULL;
    self->drawPointModel = NULL;
    self->actionPointModel = NULL;
    self->introBase = NULL;
    self->startCam = NULL;
    self->goalLine = NULL;
    self->summonCam = NULL;
    self->lensFlare = NULL;
    *(void **)self->unk518 = NULL;
    self->effectHandles = NULL;
    self->modelEffects = NULL;
    self->modelEffectCount = 0;
    *(void **)self->unk59C = NULL;
    self->monsterArchive = NULL;
    self->raceGuiArchive = NULL;
    self->effectArchive = NULL;
    self->raceCommonArchive = NULL;
    self->stageCommonArchive = NULL;
    self->raceGuiTexture = NULL;
    /* State 0 = loading has not started. */
    self->state = 0;
    self->stageNo = 0;
    self->racerCount = 1;
    self->bikeId[0] = 0;
    self->riderId[0] = 0;
    self->effectList = NULL;
    self->monsterInfo = NULL;
    self->tutorialData = NULL;
    self->aiCardReq = NULL;
    self->aiCardNG[0] = NULL;
    self->aiCardNG[1] = NULL;
    self->aiCardNG[2] = NULL;
    for (i = 0; i < 7; i++) {
        /* Up to seven card profiles for computer racers; -1 = free. */
        self->aiCardProfile[i] = -1;
        self->aiCardPriority[i] = NULL;
    }
    self->aiDifficult = NULL;
    /* Switches: load monsters, display and common files; the fourth one chooses debug files. */
    self->unk724[0] = 1;
    self->unk724[1] = 1;
    self->unk724[2] = 1;
    self->unk724[3] = 0;
    self->lightStage = 0;
    self->solidVersion = 0;
    return self;
}
