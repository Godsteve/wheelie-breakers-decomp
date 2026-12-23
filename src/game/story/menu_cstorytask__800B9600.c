/* game/story/menu_cstorytask__800B9600.c: CStoryTask_Main. Belongs to game/story/menu_cstorytask.c, kept apart because its declarations differ from its neighbours'. */
/* 800B9600 size 0x2CC proven: RTTI class CStoryTask, vtable 8026C8D0; slot 44, state 6 */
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

class StoryTask : public LwTask {
public:
    void *charFile; /* 0x24: CStoryCharFile */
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
typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x98A];
    /* 0x98A */ s16 stage;
} SaveSlot;
extern void *g_padManager;
extern GameData *gGameData;
extern void *gSoundManager;
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void MenuData_Update(void *self);
void CStoryCharFile_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 CStoryCharFile_IsLoaded(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void StoryCtrl_Setup(void *self, void *menuData, void *charFile);
void SceneManager_SetOutlineEnabled(void *self, s32 isEnabled);
s32 StoryCtrl_Update(void *self);
s32 StoryCtrl_GetCursor(void *self);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void *operator_new(u32 size, s32 heap);
LwTask *CPrologueTask_ctor(void *self, s32 priority);
LwTask *CStoryTitleTask_ctor(void *self, s32 priority);
LwTask *CStorySelectTask_ctor(void *self, s32 priority);
void StoryCtrl_dtor(void *self, s32 flag);
void CStoryCharFile_dtor(void *self, s32 flag);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 StoryCtrl_IsDeciding(void *self);
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
LwTask *CMMenuTestTask_ctor(void *self, s32 priority);
}

/* Main step of the story menu task. Step 0 waits for the files; step 1 runs the menu and goes on to the story,
 * to the choice of a stage, or back to the main menu. */
extern "C" s32 CStoryTask_Main(StoryTask *self) {
    void *padManager = g_padManager;

    if (self->step == 0) {
        MenuData_Update(self->menuData);
        /* The character files are loaded piece by piece. */
        CStoryCharFile_Update(self->charFile);
        /* Wait until menu files, character, texts and both fonts are there. */
        if (MenuData_IsReady(self->menuData) && CStoryCharFile_IsLoaded(self->charFile) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            StoryCtrl_Setup(self->ctrl, self->menuData, self->charFile);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        s32 pad = gGameData->pad;

        if (StoryCtrl_Update(self->ctrl) == 0) {
            /* Remember the choice for the next visit. */
            gGameData->storyCursor = StoryCtrl_GetCursor(self->ctrl);
            switch (StoryCtrl_GetCursor(self->ctrl)) {
            case 0:
                /* Go on with the story: the first two stages begin with the prologue, the others with the title of the stage. */
                if ((u16)(s32)GameData_GetActiveSlot(gGameData)->stage <= 1) {
                    {
                        void *task = operator_new(0x1C, 0);

                        if (task != NULL) {
                            task = CPrologueTask_ctor(task, 2);
                        }
                        self->child = (LwTask *)task;
                    }
                } else {
                    {
                        void *task = operator_new(0x24, 0);

                        if (task != NULL) {
                            task = CStoryTitleTask_ctor(task, 2);
                        }
                        self->child = (LwTask *)task;
                    }
                }
                break;
            /* Choose a stage. */
            case 1:
                {
                    void *task = operator_new(0x24, 0);

                    if (task != NULL) {
                        task = CStorySelectTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            }
            /* Free everything and end; the new task takes over. */
            if (self->child != NULL) {
                if (self->ctrl != NULL) {
                    StoryCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                if (self->charFile != NULL) {
                    CStoryCharFile_dtor(self->charFile, 1);
                    self->charFile = NULL;
                }
                self->kill();
            }
        /* Cancel: back to the main menu. */
        } else if (Pad_IsTrig(padManager, pad, 0x400) && !StoryCtrl_IsDeciding(self->ctrl)) {
            gGameData->storyCursor = 0;
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CMMenuTestTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            if (self->ctrl != NULL) {
                StoryCtrl_dtor(self->ctrl, 1);
                self->ctrl = NULL;
            }
            if (self->charFile != NULL) {
                CStoryCharFile_dtor(self->charFile, 1);
                self->charFile = NULL;
            }
            self->kill();
        }
    }
    return 0;
}
#pragma cplusplus reset
