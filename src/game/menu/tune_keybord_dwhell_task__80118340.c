/* game/menu/tune_keybord_dwhell_task__80118340.c: CKeybordDwhellTask_Exec. Belongs to game/menu/tune_keybord_dwhell_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80118340 size 0x1A8 proven: vtable slot +44 of RTTI class CKeybordDwhellTask */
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
void CKeybordDwhellMenu_Start(void *menu, void *menuData);
s32 CKeybordDwhellMenu_Exec(void *menu);
void *CKeybordDwhellMenu_dtor(void *menu, s32 mode);
extern void *gSaveDataManager;
s32 CKeybordDwhellMenu_GetResult(void *menu);
s32 SaveDataManager_Exists(void *manager);
void *CSaveLoadTask_ctor(void *self, s32 priority);
void CSaveLoadTask_SetMode(void *self, s32 mode);
void *CDWhellEditTask_ctor(void *self, s32 priority, u8 fromStory);
}

class MenuRunTask : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuData;
    u8 fromStory;
};

/* Main step of the Duel Runner name task: waits for the files and runs the menu. A finished name is saved;
 * after going back, a new profile returns to the Duel Runner design. */
extern "C" s32 CKeybordDwhellTask_Exec(MenuRunTask *self) {
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        /* wait until the menu files, the texts and both fonts are loaded, then open the menu */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CKeybordDwhellMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        if (CKeybordDwhellMenu_Exec(self->menu) == 0) {
            /* the name was accepted: save the game */
            if (CKeybordDwhellMenu_GetResult(self->menu) != -1) {
                s32 isNewSave = 0;
                void *task;
                /* a new profile and no save file yet: the file must be created first */
                if (self->fromStory && !SaveDataManager_Exists(gSaveDataManager)) {
                    isNewSave = 1;
                }
                task = operator_new(0x34, 0);
                if (task) {
                    task = CSaveLoadTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
                if (isNewSave) {
                    /* mode 3: create the save file */
                    CSaveLoadTask_SetMode(task, 3);
                }
                /* wait until the save task has ended */
                self->f14();
            } else {
                if (self->fromStory) {
                    /* back to the Duel Runner design */
                    void *task = operator_new(0x28, 0);
                    if (task) {
                        task = CDWhellEditTask_ctor(task, 2, 1);
                    }
                    self->child = (LwTask *)task;
                }
                if (self->menu) {
                    CKeybordDwhellMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                self->end();
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
