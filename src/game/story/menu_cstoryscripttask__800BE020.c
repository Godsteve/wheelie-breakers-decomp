/* game/story/menu_cstoryscripttask__800BE020.c: CStoryScriptTask_Main. Belongs to game/story/menu_cstoryscripttask.c, kept apart because its declarations differ from its neighbours'. */
/* 800BE020 size 0x428 proven: RTTI class CStoryScriptTask, vtable 8026E090; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
class LwTask {
public:
    s32 state;    /* 0x00 */
    s32 priority; /* 0x04 */
    LwTask *next; /* 0x08 */
    LwTask *prev; /* 0x0C */
    virtual ~LwTask();            /* 0x08 */
    virtual s32 getState();       /* 0x0C */
    virtual void requestRun();    /* 0x10 */
    virtual void requestState7(); /* 0x14 */
    virtual void requestState8(); /* 0x18 */
    virtual void finishLoading(); /* 0x1C */
    virtual void sleep();         /* 0x20 */
    virtual void wake();          /* 0x24 */
    virtual void kill();          /* 0x28 */
    virtual s32 isDead();         /* 0x2C */
    LwTask *child;  /* 0x14: task that is waited for */
    s32 step;       /* 0x18: 0 loading, 1 running */
    void *ctrl;     /* 0x1C: input and view of this menu */
    void *menuData; /* 0x20 */
};

#pragma cplusplus on
class StoryScriptTask : public LwTask {
public:
    u8 unk24[0xCA6C];       /* 0x0024 */
    s32 stage;              /* 0xCA90 */
    s32 part;               /* 0xCA94: 0 before the stage, 1 opening, 2 won, 3 lost */
    void *script;           /* 0xCA98 */
};

extern "C" {
typedef struct SaveSlot {
    u8 unk0[0x988];
    s16 clearCount;         /* 0x988: how often the story was finished */
    s16 stage;              /* 0x98A */
    s16 stageClears[12];    /* 0x98C */
} SaveSlot;
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;            /* 0x7B35 */
} GameData;
typedef struct ScriptTaskText {
    char title[0x14];
    char rootDir[2];        /* 0x14: "/" */
    char scriptDir[8];      /* 0x16: "/Script" */
} ScriptTaskText;
extern const ScriptTaskText lbl_802563E4;
extern GameData *gGameData;
char sStoryScriptPaths[13][4][0x40] = {
    {"", "Script/st_001_a_op.dat", "Script/st_001_a_win.dat", "Script/st_001_a_lose.dat"},
    {"", "Script/st_001_b_op.dat", "Script/st_001_b_win.dat", "Script/st_001_b_lose.dat"},
    {"", "Script/st_002_a_op.dat", "Script/st_002_a_win.dat", "Script/st_002_a_lose.dat"},
    {"", "Script/st_003_a_op.dat", "Script/st_003_a_win.dat", "Script/st_003_a_lose.dat"},
    {"", "Script/st_004_a_op.dat", "Script/st_004_a_win.dat", "Script/st_004_a_lose.dat"},
    {"", "Script/st_005_a_op.dat", "Script/st_005_a_win.dat", "Script/st_005_a_lose.dat"},
    {"", "Script/st_005_b_op.dat", "Script/st_005_b_win.dat", "Script/st_005_b_lose.dat"},
    {"", "Script/st_006_a_op.dat", "Script/st_006_a_win.dat", "Script/st_006_a_lose.dat"},
    {"", "Script/st_006_b_op.dat", "Script/st_006_b_win.dat", "Script/st_006_b_lose.dat"},
    {"", "Script/st_007_a_op.dat", "Script/st_007_a_win.dat", "Script/st_007_a_lose.dat"},
    {"", "Script/st_008_a_op.dat", "Script/st_008_a_win.dat", "Script/st_008_a_lose.dat"},
    {"", "Script/st_008_b_op.dat", "Script/st_008_b_win.dat", "Script/st_008_b_lose.dat"},
    {"Script/st_000_a_op.dat", "", "", ""},
};
s32 sStageChapter[14] = {0, 0, 1, 2, 3, 4, 4, 5, 5, 6, 7, 7, 0, 0};
/* stage that follows each chapter, for the first and the second way through the story */
s32 sFirstRunStage[8] = {2, 3, 4, 5, 7, 9, 10, 1};
s32 sSecondRunStage[8] = {2, 3, 4, 6, 8, 9, 11, 0};
s32 sStageUnlock[12] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048};

s32 DVDChangeDir(const char *dir);
void *operator_new(u32 size, s32 heap);
void *StoryScript_ctor(void *self, const char *path);
s32 StoryScript_Setup(void *self);
s32 StoryScript_Update(void *self);
void StoryScript_dtor(void *self, s32 flag);
SaveSlot *GameData_GetActiveSlot(GameData *self);
s32 GameData_CheckUnlocks(GameData *self, s32 kind, s32 condition);
LwTask *CStoryTitleTask_ctor(void *self, s32 priority);
LwTask *CStoryInterTask_ctor(void *self, s32 priority);
LwTask *CStoryClearTask_ctor(void *self, s32 priority);
LwTask *CStoryClearBTask_ctor(void *self, s32 priority);
LwTask *CStoryNextTask_ctor(void *self, s32 priority);
LwTask *CUnLockTask_ctor(void *self, s32 priority, s32 condition);
}

/* Main step of the story script task. Steps 0 to 2 open, load and play the script; step 3 goes on to the next
 * screen, which depends on the part of the stage: 0 before the title, 1 after the title, 2 and 3 after the
 * race. */
extern "C" s32 CStoryScriptTask_Main(StoryScriptTask *self) {
    switch (self->step) {
    /* Open the script file for this stage and part. */
    case 0: {
        void *script;

        DVDChangeDir(lbl_802563E4.scriptDir);
        script = operator_new(0x194, 1);
        if (script != NULL) {
            script = StoryScript_ctor(script, sStoryScriptPaths[self->stage][self->part]);
        }
        self->script = script;
        if (self->script != NULL) {
            DVDChangeDir(lbl_802563E4.rootDir);
            self->step = 1;
        }
        break;
    }
    case 1:
        /* Wait until the script is ready. */
        if (StoryScript_Setup(self->script)) {
            self->step = 2;
        }
        break;
    case 2:
        /* 0 means that the script is over. */
        if (StoryScript_Update(self->script) == 0) {
            if (self->script != NULL) {
                StoryScript_dtor(self->script, 1);
                self->script = NULL;
            }
            self->step = 3;
        }
        break;
    case 3:
        switch (self->part) {
        case 0:
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    /* After part 0 the title of the stage is shown. */
                    task = CStoryTitleTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            self->kill();
            break;
        case 1:
            DVDChangeDir(lbl_802563E4.rootDir);
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    /* After part 1 comes the intermission menu. */
                    task = CStoryInterTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            self->kill();
            break;
        case 2: {
            /* Part 2: the stage was cleared. */
            SaveSlot *slot = GameData_GetActiveSlot(gGameData);

            /* Stages 10 and 11 are the two endings; the story counts as finished once more. */
            if (self->stage == 10) {
            {
                void *task = operator_new(0x28, 0);

                if (task != NULL) {
                    task = CStoryClearTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
                slot->clearCount++;
                slot->stage = self->stage;
                self->kill();
            } else if (self->stage == 11) {
            {
                void *task = operator_new(0x28, 0);

                if (task != NULL) {
                    task = CStoryClearBTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
                slot->clearCount++;
                slot->stage = self->stage;
                self->kill();
            } else {
                /* Any other stage: remember to save, and show what was unlocked or go on directly. */
                gGameData->modified = 1;
                if (GameData_CheckUnlocks(gGameData, 1, sStageUnlock[self->stage])) {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CUnLockTask_ctor(task, 2, sStageUnlock[self->stage]);
                    }
                    self->child = (LwTask *)task;
                    self->requestState7();
                    slot->stageClears[self->stage]++;
                } else {
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CStoryNextTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
                    self->kill();
                }
                /* Next stage: even and odd runs through the story use different versions of the chapters. */
                if (slot->clearCount % 2 == 0) {
                    slot->stage = sFirstRunStage[sStageChapter[self->stage]];
                } else {
                    slot->stage = sSecondRunStage[sStageChapter[self->stage]];
                }
            }
            break;
        }
        /* Part 3: back to the intermission menu. */
        case 3:
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CStoryInterTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            self->kill();
            break;
        }
        break;
    }
    return 0;
}
#pragma cplusplus reset
