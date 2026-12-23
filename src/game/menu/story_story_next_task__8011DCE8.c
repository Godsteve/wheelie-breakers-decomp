/* game/menu/story_story_next_task__8011DCE8.c: CStoryNextTask_Exec. Belongs to game/menu/story_story_next_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011DCE8 size 0x140 proven: vtable slot +44 of RTTI class CStoryNextTask */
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
extern void *gTextData;
extern void *gSoundManager;
extern u8 *gGameData;
extern void *g_padManager;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* full volume */
void *operator_new(u32 size, s32 heap);
void MenuData_Update(void *menuData);
s32 MenuData_IsReady(void *menuData);
s32 TextData_IsReady(void *textData);
s32 FontMgr_IsFontLoaded(void *manager, s32 font);
void SceneManager_SetOutlineEnabled(void *manager, s32 enabled);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
s32 Pad_IsTrig(void *pads, s32 pad, u32 button);
void CStoryNextMenu_Start(void *menu, void *menuData);
s32 CStoryNextMenu_Exec(void *menu);
void *CStoryNextMenu_dtor(void *menu, s32 mode);
s32 CStoryNextMenu_GetResult(void *menu);
void *CStoryTitleTask_ctor(void *self, s32 priority);
void *CMMenuTestTask_ctor(void *self, s32 priority);
}

class MenuRunTask : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuData;
    u8 fromStory;
};

/* Main step of the "next stage" task: waits for the files, runs the menu, and then starts either the next story
 * title or the main menu. */
extern "C" s32 CStoryNextTask_Exec(MenuRunTask *self) {
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        /* wait until the menu files, the texts and both fonts are loaded, then open the menu */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CStoryNextMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        if (CStoryNextMenu_Exec(self->menu) == 0) {
            self->end();
            /* item 2: go on with the story; any other item: main menu */
            if (CStoryNextMenu_GetResult(self->menu) == 2) {
                void *task = operator_new(0x24, 0);
                if (task) {
                    task = CStoryTitleTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            } else {
                void *task = operator_new(0x24, 0);
                if (task) {
                    task = CMMenuTestTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            self->end();
        }
    }
    return 0;
}
#pragma cplusplus reset
