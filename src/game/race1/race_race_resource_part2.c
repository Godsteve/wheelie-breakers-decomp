/* game/race1/race_race_resource_part2.c  0x800498BC-0x80049ABC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceResource_AddAICardProfile(RaceResource *self, s32 profile);
void RaceResource_SetLightStage(RaceResource *self, s8 arg1);
void RaceResource_SetSolidVersion(RaceResource *self, s8 arg1);

/* 800498BC size 0xE4 likely: stores bike and character ids and custom colours per racer | live: ran only where expected */
typedef struct ResourceRacers {
    u8 unk0[0x738];
    /* 0x738 */ s32 racerCount;
    /* 0x73C */ s32 viewCount;
    /* 0x740 */ s32 bikeId[8];
    /* 0x760 */ s32 riderId[8];
    /* 0x780 */ s32 bikeColor[8];
    /* 0x7A0 */ s32 riderColor[8];
} ResourceRacers;

/* Sets which bikes and riders have to be loaded. Without a list of riders, each rider has the same number as
 * his bike. The colours are 0 when no list is given. */
void RaceResource_SetRacers(ResourceRacers *self, s32 count, s32 *bikes, s32 *riders, s32 *bikeColors, s32 *riderColors) {
    s32 i;

    self->racerCount = count;
    for (i = 0; i < self->racerCount; i++) {
        self->bikeId[i] = bikes[i];
        /* Standard values first; the lists that were given replace them below. */
        self->riderId[i] = bikes[i];
        self->bikeColor[i] = 0;
        self->riderColor[i] = 0;
    }
    if (riders != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->riderId[i] = riders[i];
        }
    }
    if (bikeColors != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->bikeColor[i] = bikeColors[i];
        }
    }
    if (riderColors != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->riderColor[i] = riderColors[i];
        }
    }
}

/* 800499A0 size 0x54 tested: adds an entry to +0x57C (up to 7) | live: off: profile list +0x57C stays -1 (7 entries normally) */
/* Asks for a card profile of the computer racers (0 to 20) to be loaded. There are seven places, and a profile
 * that is already there is not added again. */
void RaceResource_AddAICardProfile(RaceResource *self, s32 profile) {
    s32 i;

    if (profile >= 0 && profile < 21) for (i = 0; i < 7; i++) {
        if (self->aiCardProfile[i] < 0) {
            self->aiCardProfile[i] = profile;
            break;
        }
        if (profile == self->aiCardProfile[i]) {
            break;
        }
    }
}

/* 800499F4 size 0x8 likely: flag for the light stage model archive names | live: ran only where expected */
void RaceResource_SetLightStage(RaceResource *self, s8 arg1) {
    self->lightStage = (u8) arg1;
}

/* 800499FC size 0x8 likely: flag for RaceCommonSolid.arc | live: ran only where expected */
void RaceResource_SetSolidVersion(RaceResource *self, s8 arg1) {
    self->solidVersion = (u8) arg1;
}

/* 80049A04 size 0xB8 proven: opens EffectList.dat and sets load state */
typedef struct GameDataTask { u8 unk0[0x7B30]; void *nowLoadingTask; } GameDataTask;
extern void *gFileDeleteTask;
extern GameDataTask *gGameData;
extern const char sRaceResourceStrings[][27];
void *operator_new(u32 size, s32 heap);
void *EffectList_ctor(void *self);
void EffectList_Load(void *self, const char *path);

/* Starts loading the race files and shows the loading screen. The first step is the list of effects. */
void RaceResource_StartLoad(RaceResource *self) {
    void *effectList;

    if (self->state != 0) {
        return;
    }
    /* Files of the last scene are still being deleted: wait in state 1. */
    if (CFileDeleteTask_IsBusy(gFileDeleteTask)) {
        self->state = 1;
        CNowLoadingTask_Show(gGameData->nowLoadingTask);
        return;
    }
    effectList = operator_new(0x14, 1);
    if (effectList != NULL) {
        effectList = EffectList_ctor(effectList);
    }
    self->effectList = effectList;
    /* Two different lists: one for debugging and the normal one. */
    if (self->unk724[3]) {
        EffectList_Load(self->effectList, sRaceResourceStrings[0]);
    } else {
        EffectList_Load(self->effectList, sRaceResourceStrings[1]);
    }
    /* State 2 = loading. */
    self->state = 2;
    CNowLoadingTask_Show(gGameData->nowLoadingTask);
}
