/* game/race2/race_race_game_task__80091F74.c: CRaceGameTask_OnUpdate. Belongs to game/race2/race_race_game_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80091F74 size 0x5C0 proven: vtable+44; runs race load/run/result states */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
/* RaceSetup and RaceManager, the parts used here */
typedef struct RaceSetupView {
    u8 unk0[0x10];
    s32 racerCount; /* 0x10 */
} RaceSetupView;
typedef struct RaceManagerView {
    u8 unk0[0x104];
    s32 result; /* 0x104 0: finished, 1: back to the menu, 2: ... */
} RaceManagerView;
typedef struct SlotView {
    u8 unk0[0x8A4];
    u32 clearedTutorials; /* 0x8A4 one bit per lesson */
    u8 unk8A8[0x78];
    s16 cupPoints[4][8]; /* 0x920 [cup][racer] */
} SlotView;
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
};
class CRaceGameTask : public CTask {
public:
    RaceManagerView *raceManager; /* 0x14 */
    void *resource;               /* 0x18 RaceResource */
    s32 state;                    /* 0x1C 0: loading, 1: race, 2: result */
    RaceSetupView *setup;         /* 0x20 */
    s32 result;                   /* 0x24 RaceManager.result */
};
extern void *gCardInfo;
extern void *g_sceneManager;
extern void *g_graphics;
extern GameData *gGameData;
extern const s32 sGrandPrixRaceCount[];
void *operator_new(u32 size, s32 heap);
void __dl__FPv(void *ptr);
s32 CardInfo_IsReady(void *self);
s32 CardInfo_Update(void *self);
void RaceResource_UpdateLoad(void *self);
s32 RaceResource_IsLoaded(void *self);
void *RaceResource_dtor(void *self, s16 flags);
u32 Memory_GetUsedMEM1(void);
void RaceManager_Init(RaceManagerView *self, void *resource, RaceSetupView *setup);
s32 RaceManager_Update(RaceManagerView *self);
s32 RaceManager_GetFinishPlace(RaceManagerView *self, s32 racer);
void *RaceManager_dtor(RaceManagerView *self, s16 flags);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);
void GameData_SetResultRank(GameData *self, s32 racer, s32 rank);
s32 GameData_GetResultRank(GameData *self, s32 racer);
SlotView *GameData_GetActiveSlot(GameData *self);
s32 GameData_GetGrandPrix(GameData *self);
s32 GameData_GetGrandPrixProgress(GameData *self);
void GameData_SetGrandPrixProgress(GameData *self, s32 progress);
void *CStoryScriptTask_ctor(void *self, s32 priority, s32 stage, s32 mode);
void *CMMenuTestTask_ctor(void *self, s32 priority);
void *CGPInterTask_ctor(void *self, s32 priority);
void *CGPClearTask_ctor(void *self, s32 priority);
void *CGPOverTask_ctor(void *self, s32 priority);
void *CTutorialMenuTask_ctor(void *self, s32 priority);
void CTutorialMenuTask_SetSaveFlag(void *self, s8 save);
s32 CRaceGameTask_OnUpdate(CRaceGameTask *self);

/* the race index is the number of the lesson here */
static inline void GameData_SetTutorialCleared(GameData *self) {
    s32 lesson = self->raceIndex;

    GameData_GetActiveSlot(self)->clearedTutorials |= 1 << lesson;
}

/* Loads the race, runs it and starts the task that follows it. */
s32 CRaceGameTask_OnUpdate(CRaceGameTask *self) {
    s32 mode;
    s32 raceIndex;
    void *task;
    s32 i;

    if (self->state == 0) {
        void *cardInfo = gCardInfo;

        CardInfo_IsReady(cardInfo);
        RaceResource_UpdateLoad(self->resource);
        Memory_GetUsedMEM1();
        if (RaceResource_IsLoaded(self->resource) && !CardInfo_Update(cardInfo)) {
            RaceManager_Init(self->raceManager, self->resource, self->setup);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
        }
    } else if (self->state == 1) {
        if (!RaceManager_Update(self->raceManager)) {
            for (i = 0; i < self->setup->racerCount; i++) {
                GameData_SetResultRank(gGameData, i, RaceManager_GetFinishPlace(self->raceManager, i));
            }
            self->result = self->raceManager->result;
            if (self->raceManager != NULL) {
                RaceManager_dtor(self->raceManager, 1);
                self->raceManager = NULL;
            }
            if (self->resource != NULL) {
                RaceResource_dtor(self->resource, 1);
                self->resource = NULL;
            }
            if (self->setup != NULL) {
                __dl__FPv(self->setup);
                self->setup = NULL;
            }
            self->state = 2;
        }
    } else {
        GameData *gameData = gGameData;

        if (gameData->gameMode == 0) {
            if (self->result == 0) {
                gameData->flag7B34[1] = 1;
                raceIndex = gGameData->raceIndex;
                if (gGameData->gameMode == 0) {
                    s32 rank = GameData_GetResultRank(gGameData, 0);
                    mode = 3;

                    if (rank == 0) {
                        mode = 2;
                    }

                    task = operator_new(0xCA9C, 0);
                    if (task != NULL) {
                        CStoryScriptTask_ctor(task, 2, raceIndex, mode);
                    }
                }
            } else if (self->result == 1) {
                task = operator_new(0x24, 0);
                if (task != NULL) {
                    CMMenuTestTask_ctor(task, 2);
                }
            }
        } else if (gameData->gameMode == 1) {
            if (self->result == 0) {
                gameData->flag7B34[1] = 1;
                SlotView *slot = GameData_GetActiveSlot(gameData);
                s32 cup = GameData_GetGrandPrix(gameData);
                s32 progress = GameData_GetGrandPrixProgress(gameData);
                /* the points when the player wins all remaining races (20 each) and every other racer gets 1 per race */
                s16 points[8] = {
                    slot->cupPoints[cup][0], slot->cupPoints[cup][1], slot->cupPoints[cup][2], slot->cupPoints[cup][3],
                    slot->cupPoints[cup][4], slot->cupPoints[cup][5], slot->cupPoints[cup][6], slot->cupPoints[cup][7],
                };
                s32 raceCount = sGrandPrixRaceCount[cup];
                s32 canWin = 1;
                s32 race;

                for (race = progress + 1; race < raceCount; race++) {
                    for (i = 0; i < 8; i++) {
                        if (i == 0) {
                            points[i] += 20;
                        } else {
                            points[i] += 1;
                        }
                    }
                }
                for (i = 1; i < 8; i++) {
                    if (points[0] < points[i]) {
                        canWin = 0;
                        break;
                    }
                }
                if (raceCount > progress + 1 && canWin) {
                    GameData_SetGrandPrixProgress(gameData, progress + 1);
                    task = operator_new(0x24, 0);
                    if (task != NULL) {
                        CGPInterTask_ctor(task, 2);
                    }
                } else {
                    s32 isWinner = 1;

                    if (canWin) {
                        s32 best = slot->cupPoints[cup][0];
                        for (i = 1; i < 8; i++) {
                            if (best < slot->cupPoints[cup][i]) {
                                isWinner = 0;
                                break;
                            }
                        }
                    } else {
                        isWinner = 0;
                    }
                    if (isWinner) {
                        task = operator_new(0x28, 0);
                        if (task != NULL) {
                            CGPClearTask_ctor(task, 2);
                        }
                    } else {
                        task = operator_new(0x2C, 0);
                        if (task != NULL) {
                            CGPOverTask_ctor(task, 2);
                        }
                    }
                }
            } else {
                task = operator_new(0x24, 0);
                if (task != NULL) {
                    CMMenuTestTask_ctor(task, 2);
                }
            }
        } else if (gameData->gameMode == 3) {
            task = operator_new(0x28, 0);
            if (task != NULL) {
                task = CTutorialMenuTask_ctor(task, 2);
            }
            if (self->result == 0) {
                CTutorialMenuTask_SetSaveFlag(task, 1);
                GameData_SetTutorialCleared(gGameData);
            }
        } else if (gameData->gameMode == 2) {
            if (self->result != 2) {
                gameData->flag7B34[1] = 1;
            }
        }
        CLwGraphics_SetClearColor(g_graphics, 0, 0, 0);
        self->Finish();
    }
    return 0;
}
}
#pragma cplusplus reset
