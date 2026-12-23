/* game/menu/story_gp_over_task__800F45D4.c: CGPOverTask_Exec. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F45D4 size 0x178 proven: vtable slot +44 of RTTI class CGPOverTask */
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
    TaskBase *child;      /* 0x14 */
    s32 state;          /* 0x18: 0 loading, 1 running */
    void *menu;         /* 0x1C */
    void *menuData;     /* 0x20 */
    void *file;         /* 0x24 */
    u8 bgm[4];          /* 0x28 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern void *gSoundManager;
extern struct GameDataPad { u8 unk0_[0x7B38]; s32 mainPad; } *gGameData;
extern f32 lbl_803B2FA8;
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void MenuData_StopBgm(void *self);
void MenuData_PlayBgm(void *self, s32 bgm);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, void *handle, s32 fadeFrames);
void CGameOverFile_Update(void *self);
s32 CGameOverFile_IsLoaded(void *self);
s32 GameData_GetGrandPrixProgress(void *self);
void GameData_SetGrandPrixProgress(void *self, s32 progress);
void CGPOverMenu_Start(void *self, void *menuData, void *file);
s32 CGPOverMenu_Exec(void *self);
void *CMMenuTestTask_ctor(void *self, s32 priority);
}

/* Runs every frame for the window after a lost Grand Prix race. State 0 waits for the files, state 1 shows the
 * window until A is pressed and then goes to the main menu. Always returns 0. */
extern "C" s32 CGPOverTask_Exec(ScreenTask *self) {
    /* state 0: wait until all files, texts and both fonts are loaded */
    if (self->state == 0) {
        MenuData_Update(self->menuData);
        CGameOverFile_Update(self->file);
        if (CGameOverFile_IsLoaded(self->file) && MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            GameData_GetGrandPrixProgress(gGameData);
            /* the cup is lost: start again from the first race */
            GameData_SetGrandPrixProgress(gGameData, 0);
            CGPOverMenu_Start(self->menu, self->menuData, self->file);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
            /* change from the menu music to the music of this screen */
            MenuData_StopBgm(self->menuData);
            SoundManager_Play(gSoundManager, 0xF, self->bgm, 0, 0, lbl_803B2FA8, 1.0f);
        }
    /* state 1: after A stop the music, start the main menu and end this task (slot 28) */
    } else if (self->state == 1) {
        if (!CGPOverMenu_Exec(self->menu)) {
            void *task;

            SoundManager_Stop(gSoundManager, self->bgm, 10);
            task = operator_new(0x24, 0);
            if (task != NULL) {
                task = CMMenuTestTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
            MenuData_PlayBgm(self->menuData, 0);
            if (self->child != NULL) {
                self->f28();
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
