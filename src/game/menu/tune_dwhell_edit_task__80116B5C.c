/* game/menu/tune_dwhell_edit_task__80116B5C.c: CDWhellEditTask_Exec. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80116B5C size 0x1FC proven: vtable slot +44 of RTTI class CDWhellEditTask */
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
void CDWhellEditMenu_Start(void *menu, void *menuData);
s32 CDWhellEditMenu_Exec(void *menu);
void *CDWhellEditMenu_dtor(void *menu, s32 mode);
void *CKeybordDwhellTask_ctor(void *self, s32 priority, u8 fromStory);
void *CPlayerEditTask_ctor(void *self, s32 priority, u8 fromStory);

}

class MenuRunTask : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuData;
    u8 fromStory;
};

/* Main step of the Duel Runner design task: waits for the files, runs the menu, and then starts the next or the
 * previous screen when the player is making a new profile. */
extern "C" s32 CDWhellEditTask_Exec(MenuRunTask *self) {
    void *const pads = g_padManager;

    if (self->step == 0) {
        MenuData_Update(self->menuData);
        /* wait until the menu files, the texts and both fonts are loaded, then open the menu */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CDWhellEditMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        const s32 pad = *(s32 *)(gGameData + 0x7B38);
        /* a runner was chosen; for a new profile the next screen asks for its name */
        if (CDWhellEditMenu_Exec(self->menu) == 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->fromStory) {
                void *task = operator_new(0x28, 0);
                if (task) {
                    task = CKeybordDwhellTask_ctor(task, 2, 1);
                }
                self->child = (LwTask *)task;
            }
            if (self->menu) {
                CDWhellEditMenu_dtor(self->menu, 1);
                self->menu = NULL;
            }
            self->end();
        /* B: for a new profile go back to the character design */
        } else if (Pad_IsTrig(pads, pad, 0x400)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->fromStory) {
                void *task = operator_new(0x28, 0);
                if (task) {
                    task = CPlayerEditTask_ctor(task, 2, self->fromStory);
                }
                self->child = (LwTask *)task;
            }
            if (self->menu) {
                CDWhellEditMenu_dtor(self->menu, 1);
                self->menu = NULL;
            }
            self->end();
        }
    }
    return 0;
}
#pragma cplusplus reset
