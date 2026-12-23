/* game/menu/matchup_match_up_task__800F7DD8.c: CMatchUpTask_ExecChild. Belongs to game/menu/matchup_match_up_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F7DD8 size 0x170 proven: vtable slot +70 of RTTI class CMatchUpTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class RaceTask : public TaskBase {
public:
    u8 unk14_[0x10];
    s32 result;         /* 0x24 */
};

class ScreenTask : public TaskBase {
public:
    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    void *opponentSelect; /* 0x1C */
    class MainCpuSelect *mainCpuSelect; /* 0x20 */
    void *recipeSelect2P; /* 0x24 */
    void *recipeSelect; /* 0x28 */
    u8 unk2C_[0xC];
    RaceTask *child;    /* 0x38 */
    u8 isRunning;       /* 0x3C */
    s32 entryStep;      /* 0x40 */
    s32 playerCount;    /* 0x44 */
    s32 isLoading;      /* 0x48 */
    s32 (ScreenTask::*initFunc)(); /* 0x4C */
    s32 (ScreenTask::*execFunc)(); /* 0x58 */
    s32 (ScreenTask::*drawFunc)(); /* 0x64 */
};

extern "C" {
extern void *gFontMgr;
extern void *g_padManager;
extern struct GameDataPad { u8 unk0_[0x7B35]; u8 modified; u8 unk7B36_[2]; s32 mainPad; } *gGameData;
extern void *gMenuData;
extern void *gPadErrTask;
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void FontMgr_LoadFont(void *self, s32 font);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);
void Pad_SetEnabled(void *self, s32 pad, s32 enabled);
}

/* Runs while the match-up task waits for the race. When the race task has ended with result 2 the match-up
 * menus open again, otherwise this task ends too. Always returns 0. */
extern "C" s32 CMatchUpTask_ExecChild(ScreenTask *self) {
    s32 padNo;

    /* slot 2C: has the race task ended? */
    if (self->child->f2C()) {
        /* result 2: back to the match-up menus */
        if (self->child->result == 2) {
            if (self->child != NULL) {
                delete self->child;
                self->child = NULL;
            }
            /* the race freed the menu files and fonts: load them again; Exec waits for them */
            if (gMenuData == NULL) {
                MenuData_Create();
                MenuData_LoadWithBgm(gMenuData);
                FontMgr_LoadFont(gFontMgr, 1);
                FontMgr_LoadFont(gFontMgr, 2);
                self->isLoading = 1;
            }
            self->f10();
        } else {
            /* leave the match-up mode: only the main controller stays switched on */
            for (padNo = 0; padNo < 4; padNo++) {
                CPadErrTask_SetWatch(gPadErrTask, padNo, 0);
                Pad_SetEnabled(g_padManager, padNo, 0);
            }
            CPadErrTask_SetWatch(gPadErrTask, gGameData->mainPad, 1);
            Pad_SetEnabled(g_padManager, gGameData->mainPad, 1);
            /* slot 28: end this task */
            self->f28();
            if (self->child != NULL) {
                delete self->child;
                self->child = NULL;
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
