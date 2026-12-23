/* game/menu/story_gp_clear_task__800F3898.c: CGPClearTask_Exec. Belongs to game/menu/story_gp_clear_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F3898 size 0x258 proven: vtable slot +44 of RTTI class CGPClearTask */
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
    u8 bgm[4];          /* 0x24 */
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
void MenuData_StopBgm(void *self);
void MenuData_PlayBgm(void *self, s32 bgm);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, void *handle, s32 fadeFrames);
extern s32 lbl_80273FA0[]; /* unlock condition for each grand prix */
s32 GameData_GetGrandPrix(void *self);
void GameData_SetGrandPrixProgress(void *self, s32 progress);
s32 GameData_CheckUnlocks(void *self, s32 byStage, s32 condition);
void *CUnLockTask_ctor(void *self, s32 priority, s32 condition);
void *CMMenuTestTask_ctor(void *self, s32 priority);
void CGPClearMenu_Start(void *self, void *menuData);
s32 CGPClearMenu_Exec(void *self);
void *CGPClearMenu_dtor(void *self, s32 destroy);
void *CGPCompleteTask_ctor(void *self, s32 priority);
s32 Pad_IsTrig(void *self, s32 pad, s32 button);
}

/* Runs every frame for the picture of a won cup. State 0 waits for the files; state 1 shows the picture until A
 * is pressed. After the last cup the picture for all cups follows, otherwise unlock messages or the main menu.
 * Always returns 0. */
extern "C" s32 CGPClearTask_Exec(ScreenTask *self) {
    void *pads = g_padManager;

    /* state 0: wait until menu files, texts and both fonts are loaded */
    if (self->state == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CGPClearMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
            /* change from the menu music to the music of this screen */
            MenuData_StopBgm(self->menuData);
            SoundManager_Play(gSoundManager, 2, self->bgm, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (self->state == 1) {
        if (!CGPClearMenu_Exec(self->menu)) {
            /* Grand Prix 3 is the last cup: go on to the picture after all cups */
            if (GameData_GetGrandPrix(gGameData) == 3) {
                void *task = operator_new(0x28, 0);

                if (task != NULL) {
                    task = CGPCompleteTask_ctor(task, 2);
                }
                self->child = (TaskBase *) task;
                if (self->child != NULL) {
                    SoundManager_Stop(gSoundManager, self->bgm, 10);
                    if (self->menu != NULL) {
                        CGPClearMenu_dtor(self->menu, 1);
                        self->menu = NULL;
                    }
                    self->f28();
                }
            } else {
                s32 grandPrix = GameData_GetGrandPrix(gGameData);

                /* new unlocks for this cup: show their messages first and wait (slot 14) */
                if (GameData_CheckUnlocks(gGameData, 0, lbl_80273FA0[grandPrix])) {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CUnLockTask_ctor(task, 2, lbl_80273FA0[grandPrix]);
                    }
                    self->child = (TaskBase *) task;
                    self->f14();
                } else {
                    void *task;

                    SoundManager_Stop(gSoundManager, self->bgm, 10);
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
        }
        /* B is read, but nothing is done with it */
        if (Pad_IsTrig(pads, 0, 0x400)) {
        }
    }
    return 0;
}
#pragma cplusplus reset
