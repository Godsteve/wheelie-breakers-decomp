/* game/story/menu_cstoryselecttask__800B9F94.c: CStorySelectTask_Main. Belongs to game/story/menu_cstoryselecttask.c, kept apart because its declarations differ from its neighbours'. */
/* 800B9F94 size 0x1D8 proven: RTTI class CStorySelectTask, vtable 8026C958; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
class LwTask {
public:
    s32 state;    /* 0x00 */
    s32 priority; /* 0x04 */
    LwTask *next; /* 0x08 */
    LwTask *prev; /* 0x0C */
    virtual ~LwTask();            /* 0x08 */
    virtual s32 getState();       /* 0x0C */
    virtual void requestRun();    /* 0x10 */
    virtual void requestState7(); /* 0x14 */
    virtual void requestState8(); /* 0x18 */
    virtual void finishLoading(); /* 0x1C */
    virtual void sleep();         /* 0x20 */
    virtual void wake();          /* 0x24 */
    virtual void kill();          /* 0x28 */
    virtual s32 isDead();         /* 0x2C */
    LwTask *child;  /* 0x14: task that is waited for */
    s32 step;       /* 0x18: 0 loading, 1 running */
    void *ctrl;     /* 0x1C: input and view of this menu */
    void *menuData; /* 0x20 */
};

extern "C" {
typedef struct GameData {
    /* 0x0000 */ u8 unk0[0x3540];
    /* 0x3540 */ s32 tuneUpCursor;
    /* 0x3544 */ u8 unk3544[8];
    /* 0x354C */ s32 storyCursor;
    /* 0x3550 */ u8 unk3550[0x45E5];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B38 */ s32 pad;
} GameData;
extern void *g_padManager;
extern GameData *gGameData;
extern void *gSoundManager;
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void StorySelectCtrl_Setup(void *self, void *menuData);
void SceneManager_SetOutlineEnabled(void *self, s32 isEnabled);
s32 StorySelectCtrl_Update(void *self);
void *operator_new(u32 size, s32 heap);
LwTask *CStoryTitleTask_ctor(void *self, s32 priority);
void StorySelectCtrl_dtor(void *self, s32 flag);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 StorySelectCtrl_IsDeciding(void *self);
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
LwTask *CStoryTask_ctor(void *self, s32 priority);
}

/* Main step of the stage selection task. Step 0 waits for the files; step 1 runs the screen and goes on to the
 * title of the chosen stage, or back to the story menu. */
extern "C" s32 CStorySelectTask_Main(LwTask *self) {
    void *padManager = g_padManager;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            StorySelectCtrl_Setup(self->ctrl, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        s32 pad = gGameData->pad;

        /* A stage was chosen: show its title next. */
        if (StorySelectCtrl_Update(self->ctrl) == 0) {
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CStoryTitleTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            if (self->child != NULL) {
                if (self->ctrl != NULL) {
                    StorySelectCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->kill();
            }
        /* Cancel: back to the story menu. */
        } else if (Pad_IsTrig(padManager, pad, 0x400) && !StorySelectCtrl_IsDeciding(self->ctrl)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            {
                void *task = operator_new(0x28, 0);

                if (task != NULL) {
                    task = CStoryTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            if (self->ctrl != NULL) {
                StorySelectCtrl_dtor(self->ctrl, 1);
                self->ctrl = NULL;
            }
            self->kill();
        }
    }
    return 0;
}
#pragma cplusplus reset
