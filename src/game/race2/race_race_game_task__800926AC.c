/* game/race2/race_race_game_task__800926AC.c: CRaceGameTask_SetupRace. Belongs to game/race2/race_race_game_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800926AC size 0x78C proven: fills 0x1CC RaceSetting from GameData */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
extern "C" {
/* one racer of the race that is about to start */
typedef struct RacerSetup {
    s32 bike; /* 0x0 */
    s32 character; /* 0x4 */
    s32 suit; /* 0x8 */
    s32 helmet; /* 0xC */
    s32 startRank; /* 0x10 */
    s32 pad; /* 0x14 */
    s16 *deck; /* 0x18 the first number is the AI profile */
    s32 isComputer; /* 0x1C */
    s16 bikeParam[5]; /* 0x20 */
    const char *name; /* 0x2C */
    const char *bikeName; /* 0x30 */
} RacerSetup; /* size 0x34 */
typedef struct RaceSetupFull {
    s32 mode; /* 0x0 */
    s32 unk4; /* 0x4 */
    u32 unk8; /* 0x8 */
    s32 lapCount; /* 0xC */
    s32 racerCount; /* 0x10 */
    s32 course; /* 0x14 */
    s32 bgm; /* 0x18 */
    s32 tutorialLesson; /* 0x1C */
    s32 raceMode; /* 0x20 0 story, 1 grand prix, 2 versus, 4 test riding, 5 tutorial */
    s32 raceIndex; /* 0x24 */
    u8 unk28; /* 0x28 */
    u8 unk29; /* 0x29 */
    u8 unk2A; /* 0x2A */
    RacerSetup racers[8]; /* 0x2C */
} RaceSetupFull; /* size 0x1CC */
typedef struct RaceResourceView {
    u8 unk0[0x72C];
    s32 mode; /* 0x72C */
    s32 raceMode; /* 0x730 */
    s32 course; /* 0x734 */
    s32 unk738; /* 0x738 */
    s32 playerCount; /* 0x73C */
    u8 unk740[0x88];
} RaceResourceView; /* size 0x7C8 */
typedef struct RaceManager RaceManager; /* size 0x41C */
typedef struct CRaceGameTask {
    u8 unk0[0x14];
    RaceManager *raceManager; /* 0x14 */
    RaceResourceView *resource; /* 0x18 */
    s32 state; /* 0x1C */
    RaceSetupFull *setup; /* 0x20 */
    s32 result; /* 0x24 */
} CRaceGameTask;
typedef struct SlotOptions {
    u8 unk0[0x916];
    u8 unk916; /* 0x916 */
    u8 unk917; /* 0x917 */
} SlotOptions;
extern GameData *gGameData;
extern CardInfo *gCardInfo;
extern void *g_padManager;
extern const s16 lbl_80250FE0[7]; /* story opponents that race with setup->unk4 = 1 */
extern const s32 sGrandPrixRaceCount[4];
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
u32 Memory_GetUsedMEM1(void);
s16 GameData_GetCourse(GameData *self);
s32 GameData_GetMode(GameData *self);
s32 GameData_GetUnk3208(GameData *self);
s32 GameData_GetLapCount(GameData *self);
s32 GameData_GetRacerCount(GameData *self);
s32 GameData_GetPlayerCount(GameData *self);
void GameData_GetRacerAppearance(GameData *self, s32 racer, s16 *bike, s16 *character, s16 *suit, s16 *helmet);
const char *GameData_GetRacerName(GameData *self, s32 racer);
const char *GameData_GetBikeName(GameData *self, s32 racer);
s16 *GameData_GetRacerDeck(GameData *self, s32 racer);
s16 *GameData_GetRacerBikeParam(GameData *self, s32 racer);
s32 GameData_GetStartRank(GameData *self, s32 racer);
s32 GameData_GetPlayerPad(GameData *self, s32 racer);
s32 GameData_GetGrandPrix(GameData *self);
s32 GameData_GetGrandPrixProgress(GameData *self);
SlotOptions *GameData_GetActiveSlot(GameData *self);
s32 GameData_GetBgm(GameData *self);
RaceResourceView *RaceResource_ctor(RaceResourceView *self);
void RaceResource_SetSolidVersion(RaceResourceView *self, s8 version);
void RaceResource_SetLightStage(RaceResourceView *self, s32 lightStage);
void RaceResource_SetRacers(RaceResourceView *self, s32 count, s32 *bikes, s32 *characters, s32 *suits, s32 *helmets);
void RaceResource_AddAICardProfile(RaceResourceView *self, s32 profile);
void RaceResource_StartLoad(RaceResourceView *self);
RaceManager *RaceManager_ctor(RaceManager *self);
void Pad_SetEnabled(void *self, s32 pad, s32 enabled);
void CardInfo_Create(CardInfo *self);
void CardInfo_LoadDefault(CardInfo *self);
void CardInfo_Load(CardInfo *self, const char *path);

/* Creates the race setup from the game data, then the race resource and manager, and starts loading. */
void CRaceGameTask_SetupRace(CRaceGameTask *self) {
    Memory_GetUsedMEM1();
    GameData *gameData = gGameData;
    s32 course = GameData_GetCourse(gameData);
    self->setup = (RaceSetupFull *)operator_new(sizeof(RaceSetupFull), 1);
    memset(self->setup, 0, sizeof(RaceSetupFull));
    s32 mode = GameData_GetMode(gameData);
    s32 raceKind = GameData_GetUnk3208(gameData);
    self->setup->lapCount = GameData_GetLapCount(gameData);
    self->setup->course = course;
    s32 racerCount = GameData_GetRacerCount(gameData);
    self->setup->racerCount = racerCount;
    s32 playerCount = GameData_GetPlayerCount(gameData);

    for (s32 i = 0; i < racerCount; i++) {
        s16 bike;
        s16 character;
        s16 suit;
        s16 helmet;

        GameData_GetRacerAppearance(gameData, i, &bike, &character, &suit, &helmet);
        self->setup->racers[i].bike = bike;
        self->setup->racers[i].character = character;
        self->setup->racers[i].suit = suit;
        self->setup->racers[i].helmet = helmet;
        self->setup->racers[i].name = GameData_GetRacerName(gameData, i);
        self->setup->racers[i].bikeName = GameData_GetBikeName(gameData, i);
        if (i < playerCount) {
            self->setup->racers[i].isComputer = 0;
        } else {
            self->setup->racers[i].isComputer = 1;
        }
        self->setup->racers[i].deck = GameData_GetRacerDeck(gameData, i);
        s16 *bikeParam = GameData_GetRacerBikeParam(gameData, i);
        RacerSetup *racer = &self->setup->racers[i];
        racer->bikeParam[0] = bikeParam[0];
        racer->bikeParam[1] = bikeParam[1];
        racer->bikeParam[2] = bikeParam[2];
        racer->bikeParam[3] = bikeParam[3];
        racer->bikeParam[4] = bikeParam[4];
        self->setup->racers[i].startRank = GameData_GetStartRank(gameData, i);
        self->setup->racers[i].pad = GameData_GetPlayerPad(gameData, i);
    }

    s32 isRival = 0;
    RaceResourceView *resource = (RaceResourceView *)operator_new(sizeof(RaceResourceView), 0);
    if (resource != NULL) {
        resource = RaceResource_ctor(resource);
    }
    self->resource = resource;
    RaceResource_SetSolidVersion(resource, 0);
    self->setup->raceIndex = 0;
    self->setup->unk28 = 0;
    self->setup->mode = raceKind;
    if (mode == 0) {
        self->setup->raceMode = 0;
        for (s32 i = 0; i < 7; i++) {
            if (self->setup->racers[1].character == lbl_80250FE0[i]) {
                isRival = 1;
                break;
            }
        }
        if (isRival) {
            self->setup->unk4 = 1;
        } else {
            self->setup->unk4 = 0;
        }
        RaceResource_SetSolidVersion(self->resource, 1);
        self->setup->raceIndex = gameData->raceIndex;
        Pad_SetEnabled(g_padManager, GameData_GetPlayerPad(gGameData, 0), 1);
    } else if (mode == 1) {
        self->setup->unk4 = 2;
        self->setup->raceMode = 1;
        s32 cup = GameData_GetGrandPrix(gameData);
        s32 progress = GameData_GetGrandPrixProgress(gameData);
        s32 firstRace = 0;
        if (cup >= 1) {
            for (s32 i = 0; i < cup; i++) {
                firstRace += sGrandPrixRaceCount[i];
            }
        }
        self->setup->raceIndex = firstRace + progress;
        Pad_SetEnabled(g_padManager, GameData_GetPlayerPad(gGameData, 0), 1);
    } else if (mode == 2) {
        self->setup->unk4 = 2;
        self->setup->raceMode = 2;
        self->setup->raceIndex = playerCount - 1;
    } else if (mode == 4) {
        self->setup->mode = 3;
        self->setup->unk4 = 2;
        self->setup->raceMode = 4;
        self->setup->unk29 = 0;
        Pad_SetEnabled(g_padManager, GameData_GetPlayerPad(gGameData, 0), 1);
    } else {
        self->setup->mode = 2;
        self->setup->unk4 = 2;
        self->setup->raceMode = 5;
        self->setup->tutorialLesson = gameData->raceIndex;
    }

    SlotOptions *slot = GameData_GetActiveSlot(gameData);
    if (mode != 4) {
        self->setup->unk29 = slot->unk916;
    }
    self->setup->unk2A = slot->unk917;
    if (playerCount > 1) {
        RaceResource_SetLightStage(self->resource, 1);
    } else {
        RaceResource_SetLightStage(self->resource, 0);
    }
    if (gCardInfo == NULL) {
        CardInfo_Create(gCardInfo);
        CardInfo_LoadDefault(gCardInfo);
        CardInfo_Load(gCardInfo, "/Card/CardInfo.dat");
    }
    RaceManager *raceManager = (RaceManager *)operator_new(0x41C, 0);
    if (raceManager != NULL) {
        raceManager = RaceManager_ctor(raceManager);
    }
    self->raceManager = raceManager;
    self->setup->bgm = GameData_GetBgm(gameData);

    s32 bikes[8];
    s32 characters[8];
    s32 suits[8];
    s32 helmets[8];
    for (s32 i = 0; i < racerCount; i++) {
        bikes[i] = self->setup->racers[i].bike;
        characters[i] = self->setup->racers[i].character;
        suits[i] = self->setup->racers[i].suit;
        helmets[i] = self->setup->racers[i].helmet;
    }
    RaceResource_SetRacers(self->resource, racerCount, bikes, characters, suits, helmets);
    for (s32 i = 0; i < racerCount; i++) {
        if (i >= playerCount) {
            RaceResource_AddAICardProfile(self->resource, self->setup->racers[i].deck[0]);
        }
    }
    self->resource->mode = self->setup->mode;
    self->resource->raceMode = self->setup->raceMode;
    self->resource->course = course;
    self->resource->playerCount = playerCount;
    RaceResource_StartLoad(self->resource);
}
}
#pragma cplusplus reset
