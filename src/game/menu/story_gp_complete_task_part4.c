/* game/menu/story_gp_complete_task_part4.c  0x800F2EDC-0x800F305C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPCompleteMenu_Draw(void *arg0);
s32 CGPCompleteTask_Draw(void *arg0);
void CGPCompleteView_ctor(void);

/* 800F2EDC size 0x3C proven: vtable slot +68 of RTTI class CGPCompleteTask */
s32 CGPCompleteTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CGPCompleteMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 800F2F18 size 0x140 proven: vtable slot +70 of RTTI class CGPCompleteTask */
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

class ScreenTask : public TaskBase {
public:
    TaskBase *child;    /* 0x14 */
    s32 state;          /* 0x18: 0 loading, 1 running */
    void *menu;         /* 0x1C */
    void *menuData;     /* 0x20 */
    u8 bgm[4];          /* 0x24 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern struct GameDataPad { u8 unk0_[0x7B35]; u8 modified; u8 unk7B36_[2]; s32 mainPad; } *gGameData;
void MenuData_PlayBgm(void *self, s32 bgm);
extern s32 lbl_80273DF0[]; /* unlock condition for each grand prix */
s32 GameData_GetGrandPrix(void *self);
s32 GameData_GetGrandPrixProgress(void *self);
void GameData_SetGrandPrixProgress(void *self, s32 progress);
s32 GameData_CheckUnlocks(void *self, s32 byStage, s32 condition);
void *CUnLockTask_ctor(void *self, s32 priority, s32 condition);
void *CMMenuTestTask_ctor(void *self, s32 priority);
}

/* Runs while the task waits for the credits or the unlock messages. When that child has ended, it shows unlock
 * messages if there are new ones, otherwise it goes back to the main menu. Always returns 0. */
extern "C" s32 CGPCompleteTask_ExecChild(ScreenTask *self) {
    s32 grandPrix;

    /* slot 2C: has the child ended? */
    if (self->child->f2C()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        GameData_GetGrandPrixProgress(gGameData);
        grandPrix = GameData_GetGrandPrix(gGameData);
        /* new unlocks for this cup: show their messages first and wait (slot 14) */
        if (GameData_CheckUnlocks(gGameData, 0, lbl_80273DF0[grandPrix])) {
            void *task = operator_new(0x28, 0);

            if (task != NULL) {
                task = CUnLockTask_ctor(task, 2, lbl_80273DF0[grandPrix]);
            }
            self->child = (TaskBase *) task;
            self->f14();
        } else {
            void *task;

            /* nothing left to show: reset the cup progress, go to the main menu and end this task (slot 28) */
            GameData_SetGrandPrixProgress(gGameData, 0);
            task = operator_new(0x24, 0);
            if (task != NULL) {
                task = CMMenuTestTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
            MenuData_PlayBgm(self->menuData, 0);
            self->f28();
        }
    }
    return 0;
}
#pragma cplusplus reset

/* 800F3058 size 0x4 likely: clears members | live: ran only where expected */
void CGPCompleteView_ctor(void) {

}
