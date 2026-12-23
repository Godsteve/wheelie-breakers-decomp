/* game/menu/story_story_clear_b_task__800FDF40.c: CStoryClearBTask_Exec. Belongs to game/menu/story_story_clear_b_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800FDF40 size 0x180 proven: vtable slot +44 of RTTI class CStoryClearBTask */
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
    u8 bgm[4];          /* 0x24 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern void *gSoundManager;
extern void *g_padManager;
extern struct GameDataPad { u8 unk0_[0x7B38]; s32 mainPad; } *gGameData;
extern f32 lbl_803B2FA8;
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void MenuData_StopBgm(void *self);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, void *handle, s32 fadeFrames);
void CStoryClearBMenu_Start(void *self, void *menuData);
s32 CStoryClearBMenu_Exec(void *self);
void *CStoryClearBMenu_dtor(void *self, s32 destroy);
void *CEndingTask_ctor(void *self, s32 priority);
s32 Pad_IsTrigRaw(void *self, s32 pad, s32 button);
}

/* Runs every frame for the ending picture with Jack after Story Mode. State 0 waits for the files, state 1
 * shows the picture until A is pressed and then starts the credits. Always returns 0. */
extern "C" s32 CStoryClearBTask_Exec(ScreenTask *self) {
    void *const pads = g_padManager;
    const s32 pad = gGameData->mainPad;

    /* state 0: wait until menu files, texts and both fonts are loaded */
    if (self->state == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CStoryClearBMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
            /* change from the menu music to the music of this screen */
            MenuData_StopBgm(self->menuData);
            SoundManager_Play(gSoundManager, 3, self->bgm, 0, 0, lbl_803B2FA8, 1.0f);
        }
    /* state 1: the player closes the picture, the credits follow */
    } else if (self->state == 1) {
        if (!CStoryClearBMenu_Exec(self->menu)) {
            void *task = operator_new(0x18, 0);

            if (task != NULL) {
                task = CEndingTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
            if (self->child != NULL) {
                /* stop the music; 10 is probably the fade time in frames */
                SoundManager_Stop(gSoundManager, self->bgm, 10);
                if (self->menu != NULL) {
                    CStoryClearBMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                /* slot 14: wait for the credits to end */
                self->f14();
            }
        }
        /* B is read, but nothing is done with it */
        if (Pad_IsTrigRaw(pads, pad, 0x400)) {
        }
    }
    return 0;
}
#pragma cplusplus reset
