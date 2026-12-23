/* game/menu/story_story_next_task_part2.c  0x8011D980-0x8011DCE8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
void CStoryNextMenu_Draw(void *arg0);
s32 CStoryNextMenu_Exec(MenuObject *self);
s32 CStoryNextMenu_ExecInput(MenuObject *self);
s32 CStoryNextMenu_GetResult(void *arg0);
s32 CStoryNextMenu_ctor(void *arg0);
void *CStoryNextMenu_dtor(void *self, s32 mode);
s32 CStoryNextTask_Init(void *arg0);
MenuTask *CStoryNextTask_ctor(MenuTask *self, s32 priority);
MenuTask *CStoryNextTask_dtor(MenuTask *self, s32 mode);
M2C_UNK CStoryNextView_Draw(s32, s32, u8);
s32 CStoryNextView_OnKey(void *view, s32 key);
void CStoryNextView_Update(void *view);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
M2C_UNK MenuData_Draw(s32);
void MenuData_LoadWithBgm(void *arg0);
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
s32 SceneManager_GetLayer(s32, M2C_UNK);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CStoryNextTask[];
extern void *gFontMgr;
extern u8 *gGameData;
extern void *gMenuData;
extern void *gSoundManager;
extern void *gTextData;
extern void *g_padManager;
extern s32 g_sceneManager;
extern const f32 lbl_803B2FA8;
s32 operator_new(s32 arg0, s32 arg1);

/* 8011D980 size 0x48 tested: returns 0 when finished | live: off (returns 1): OK does nothing, the screen stays; on: OK leaves it */
/* Runs one frame of the menu. State 1 reads the buttons; other states do nothing. Returns 0 when the menu is
 * finished, else 1. */
s32 CStoryNextMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CStoryNextMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}

/* 8011D9C8 size 0x58 tested: camera setup and draw | live: off: black screen */
void CStoryNextMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CStoryNextView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}

/* 8011DA20 size 0x128 tested: pad input to the view | live: off (returns 1): OK does nothing, the screen stays; called from Exec only */
/* Reads the buttons of the "next stage" menu. Returns 0 when A was pressed, else 1. result is the item under
 * the cursor. B does nothing. */
s32 CStoryNextMenu_ExecInput(MenuObject *self) {
    const s32 pad = *(s32 *)(gGameData + 0x7B38);
    void *const pads = g_padManager;
    s32 isRunning = 1;
    s32 isMoved = 0;

    /* 8 is up, 4 is down, 0x800 is A and 0x400 is B */
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CStoryNextView_OnKey(self->view, 8);
        isMoved = 1;
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CStoryNextView_OnKey(self->view, 4);
        isMoved = 1;
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        isRunning = 0;
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else {
        Pad_IsTrig(pads, pad, 0x400);
    }
    /* cursor sound */
    if (isMoved) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    CStoryNextView_Update(self->view);
    return isRunning;
}

/* 8011DB48 size 0x8 tested: returns result member | live: forced to 1 with the cursor on Next Stage: OK goes to the main menu (Exit Story Mode) instead of the next stage title */
s32 CStoryNextMenu_GetResult(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

/* 8011DB50 size 0x4C proven: writes RTTI vtable of CStoryNextTask */
/* Sets up the "next stage" task of the story with an empty menu and no child task. */
MenuTask *CStoryNextTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CStoryNextTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    self->child = NULL;
    return self;
}

/* 8011DB9C size 0x88 proven: vtable slot +08 of RTTI class CStoryNextTask */
/* Frees the "next stage" task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CStoryNextTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CStoryNextTask;
        if (self->menu != NULL) {
            CStoryNextMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 8011DC24 size 0x94 proven: vtable slot +30 of RTTI class CStoryNextTask */
s32 CStoryNextTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x24, 0);
    if (var_r3 != 0) {
        var_r3 = CStoryNextMenu_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    if ((void *) gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    M2C_FIELD(arg0, void **, 0x20) = (void *) gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 8011DCB8 size 0x30 proven: vtable slot +34 of RTTI class CStoryNextTask */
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

/* Loading step of the "next stage" task of the story. There is nothing to wait for here, so the task goes on to
 * its Exec step at once. */
extern "C" s32 CStoryNextTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
