/* game/menu/save_load_task__80119D78.c: CLoadTask_Exec. Belongs to game/menu/save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80119D78 size 0xD8 proven: vtable slot +44 of RTTI class CLoadTask */
#include "wb/menu.h"

#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};
extern "C" {
extern void *gFontMgr;
extern void *gMenuData;
void *operator_new(u32 size, s32 heap);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *menuData);
void FontMgr_LoadFont(void *manager, s32 font);
}

/* a task that owns one small menu object */
class MenuTaskObj : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuCommon;
};
extern "C" {
extern u8 *gGameData;
void GameData_ClearSlot(void *gameData, s32 slot);
void *CProfileDataTask_ctor(void *self, s32 priority, s32 a, s32 b);
void *CSaveLoadTask_ctor(void *self, s32 priority);
void CSaveLoadTask_SetMode(void *self, s32 mode);

/* Starts loading the save file at the start of the game. When saving is switched off, all five save slots are
 * cleared instead and the profile screen comes at once. */
s32 CLoadTask_Exec(MenuTaskObj *self) {
    s32 slot;
    void *task;

    if (gGameData[0x7B34] != 0) {   /* saving is switched off */
        for (slot = 0; slot < 5; slot++) {
            GameData_ClearSlot(gGameData, slot);
        }
        task = operator_new(0x30, 0);
        if (task != NULL) {
            CProfileDataTask_ctor(task, 2, 1, 1);
        }
        self->end();
    } else {
        /* load the save file with a child task */
        task = operator_new(0x34, 0);
        if (task != NULL) {
            task = CSaveLoadTask_ctor(task, 2);
        }
        self->child = (LwTask *)task;
        /* mode 2: load */
        CSaveLoadTask_SetMode(task, 2);
        /* wait until the child has ended */
        self->f14();
    }
    return 0;
}
}
#pragma cplusplus reset
