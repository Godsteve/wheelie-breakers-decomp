/* game/menu/story_story_clear_b_task_part4.c  0x800FE0C0-0x800FE25C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryClearBMenu_Draw(void *arg0);
s32 CStoryClearBTask_Draw(void *arg0);
void CStoryClearBView_ctor(void);

/* 800FE0C0 size 0x3C proven: vtable slot +68 of RTTI class CStoryClearBTask */
s32 CStoryClearBTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CStoryClearBMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 800FE0FC size 0x15C proven: vtable slot +70 of RTTI class CStoryClearBTask */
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
    TaskBase *child;      /* 0x14 */
    s32 state;          /* 0x18 */
    void *menu;         /* 0x1C */
    void *menuData;     /* 0x20 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern struct GameDataPad { u8 unk0_[0x7B38]; s32 mainPad; } *gGameData;
void MenuData_PlayBgm(void *self, s32 bgm);
typedef struct SaveSlot {
    /* 0x0 */ u8 unk0_[0x98A];
    /* 0x98A */ s16 unk98A;
    /* 0x98C */ s16 clearCount[4];
} SaveSlot;

extern const s32 lbl_80274930[]; /* unlock condition for each value of unk98A */
SaveSlot *GameData_GetActiveSlot(void *self);
s32 GameData_CheckUnlocks(void *self, s32 byStage, s32 condition);
void *CUnLockTask_ctor(void *self, s32 priority, s32 condition);
void *CMMenuTestTask_ctor(void *self, s32 priority);
}

/* Runs while the task waits for the credits or the unlock messages. Shows unlock messages while there are new
 * ones; after that it counts the story clear, sets the story stage back to 0 and goes to the main menu. Always
 * returns 0. */
extern "C" s32 CStoryClearBTask_ExecChild(ScreenTask *self) {
    /* slot 2C: has the child ended? */
    if (self->child->f2C()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        /* unk98A is the story stage; the table gives the unlock condition for it */
        SaveSlot *slot = GameData_GetActiveSlot(gGameData);

        if (GameData_CheckUnlocks(gGameData, 1, lbl_80274930[slot->unk98A])) {
            void *task = operator_new(0x28, 0);

            if (task != NULL) {
                task = CUnLockTask_ctor(task, 2, lbl_80274930[slot->unk98A]);
            }
            self->child = (TaskBase *) task;
            /* slot 14: wait until the messages are closed */
            self->f14();
        } else {
            void *task;

            /* count the clear of this stage and start again from stage 0 */
            slot->clearCount[slot->unk98A]++;
            slot->unk98A = 0;
            task = operator_new(0x24, 0);
            if (task != NULL) {
                task = CMMenuTestTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
            MenuData_PlayBgm(self->menuData, 0);
            /* slot 28: end this task */
            self->f28();
        }
    }
    return 0;
}
#pragma cplusplus reset

/* 800FE258 size 0x4 likely: clears members | live: ran only where expected */
void CStoryClearBView_ctor(void) {

}
