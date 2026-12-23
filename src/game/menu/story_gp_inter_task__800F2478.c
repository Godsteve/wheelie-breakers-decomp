/* game/menu/story_gp_inter_task__800F2478.c: CGPInterTask_Exec. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F2478 size 0x2F8 proven: vtable slot +44 of RTTI class CGPInterTask */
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

class ScreenTask : public TaskBase {
public:
    TaskBase *child;    /* 0x14 */
    s32 state;          /* 0x18: 0 loading, 1 running */
    void *menu;         /* 0x1C */
    void *menuData;     /* 0x20 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern void *gSoundManager;
extern void *g_padManager;
extern struct GameDataPad { u8 unk0_[0x7B35]; u8 modified; u8 unk7B36_[2]; s32 mainPad; } *gGameData;
extern f32 lbl_803B2FA8;
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 a, s32 b, f32 volume, f32 pitch);
void CGPInterMenu_Start(void *self, void *menuData);
s32 CGPInterMenu_Exec(void *self);
s32 CGPInterMenu_GetResult(void *self);
void *CGPInterMenu_dtor(void *self, s32 destroy);
void *CSaveLoadTask_ctor(void *self, s32 priority);
void *CTuneUpTask_ctor(void *self, s32 priority);
void *CMMenuTestTask_ctor(void *self, s32 priority);
void *CRaceGameTask_ctor(void *self, s32 priority);
s32 GameData_GetGrandPrix(void *self);
s32 GameData_GetGrandPrixProgress(void *self);
void GameData_SetupGrandPrixRace(void *self, s32 grandPrix, s32 progress);
void MenuData_Destroy(void);
void FontMgr_ReleaseFont(void *self, s32 font);
s32 Pad_IsTrig(void *self, s32 pad, s32 button);
}

/* Runs every frame for the Intermission task. State 0 waits for the files, state 1 runs the menu and acts on
 * the chosen line, state 2 starts the race. Always returns 0. */
extern "C" s32 CGPInterTask_Exec(ScreenTask *self) {
    void *pads = g_padManager;

    /* state 0: wait until menu files, texts and both fonts are loaded */
    if (self->state == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CGPInterMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            /* unsaved changes: open the save task first; slot 14 makes this task wait for it */
            if (gGameData->modified) {
                void *task = operator_new(0x34, 0);

                if (task != NULL) {
                    task = CSaveLoadTask_ctor(task, 2);
                }
                self->child = (TaskBase *) task;
                if (self->menu != NULL) {
                    CGPInterMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                self->f14();
            }
            self->state = 1;
        }
    /* state 1: run the menu until a line is chosen */
    } else if (self->state == 1) {
        s32 pad = gGameData->mainPad;

        if (!CGPInterMenu_Exec(self->menu)) {
            /* confirm sound */
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            switch (CGPInterMenu_GetResult(self->menu)) {
            /* Tune-up Mode */
            case 0: {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CTuneUpTask_ctor(task, 2);
                }
                self->child = (TaskBase *) task;
                break;
            }
            /* Start Race: free the menu files and fonts, prepare the race, start it next frame */
            case 1: {
                s32 grandPrix = GameData_GetGrandPrix(gGameData);
                s32 progress = GameData_GetGrandPrixProgress(gGameData);

                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                GameData_SetupGrandPrixRace(gGameData, grandPrix, progress);
                if (self->menu != NULL) {
                    CGPInterMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                self->state = 2;
                break;
            }
            /* Exit Grand Prix Mode: back to the main menu */
            case 2: {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CMMenuTestTask_ctor(task, 2);
                }
                self->child = (TaskBase *) task;
                break;
            }
            }
            if (self->child != NULL) {
                /* after tuning we come back here, so wait (slot 14); otherwise end this task (slot 28) */
                if (CGPInterMenu_GetResult(self->menu) == 0) {
                    self->f14();
                } else {
                    self->f28();
                }
                if (self->menu != NULL) {
                    CGPInterMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
            }
        /* B is read, but nothing is done with it */
        } else if (Pad_IsTrig(pads, pad, 0x400)) {
        }
    /* state 2: start the race task and end this one */
    } else if (self->state == 2) {
        void *task = operator_new(0x28, 0);

        if (task != NULL) {
            task = CRaceGameTask_ctor(task, 2);
        }
        self->child = (TaskBase *) task;
        self->f28();
    }
    return 0;
}
#pragma cplusplus reset
