/* game/menu/tune_test_riding_task__800DF568.c: CTestRidingTask_Exec. Belongs to game/menu/tune_test_riding_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF568 size 0xFC proven: vtable slot +44 of RTTI class CTestRidingTask */
#include "wb/menu.h"

#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void unk10();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

typedef struct TestRiding {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk1[0xC];
    /* 0x0D */ u8 startRide;
} TestRiding;

class CTestRidingTask : public LwTask {
public:
    LwTask *unk14;
    LwTask *child;
    s32 unk1C;
    TestRiding *testRiding;
};

typedef struct GameDataTestRide {
    /* 0x0000 */ u8 unk0[0x7B36];
    /* 0x7B36 */ u8 player;
} GameDataTestRide;

extern "C" {
extern void *gFontMgr;
extern GameDataTestRide *gGameData;
void FontMgr_ReleaseFont(void *self, s32 font);
void MenuData_Destroy(void);
s32 CTestRiding_Exec(TestRiding *self);
s32 CTestRiding_GetCourseId(TestRiding *self);
void CTestRiding_dtor(TestRiding *self, s32 flag);
void GameData_SetupTestRiding(GameDataTestRide *self, s32 courseId, s32 player);
void *operator_new(u32 size, s32 heap);
LwTask *CRaceGameTask_ctor(void *memory, s32 priority);

/* Running step of the test ride task. When a course was chosen, it frees the menu data and starts the race as a
 * child task; when the player left, the task ends. */
s32 CTestRidingTask_Exec(CTestRidingTask *self) {
    if (CTestRiding_Exec(self->testRiding) == 0) {
        if (self->testRiding->startRide) {
            /* make room for the race: fonts and menu data go first */
            FontMgr_ReleaseFont(gFontMgr, 1);
            FontMgr_ReleaseFont(gFontMgr, 2);
            MenuData_Destroy();
            s16 courseId;
            GameDataTestRide *gameData = gGameData;
            courseId = CTestRiding_GetCourseId(self->testRiding);
            /* prepare the race data for a test ride on this course */
            GameData_SetupTestRiding(gameData, courseId, gameData->player);
            if (self->testRiding != NULL) {
                CTestRiding_dtor(self->testRiding, 1);
                self->testRiding = NULL;
            }
            /* the race runs as a child of this task */
            LwTask *task = (LwTask *)operator_new(0x28, 1);
            if (task != NULL) {
                task = CRaceGameTask_ctor(task, 2);
            }
            self->child = task;
            if (self->child != NULL) {
                self->startChild();
            }
        } else {
            self->end();
        }
    }
    return 0;
}
}

#pragma cplusplus reset
