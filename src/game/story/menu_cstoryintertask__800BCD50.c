/* game/story/menu_cstoryintertask__800BCD50.c: CStoryInterTask_Main. Belongs to game/story/menu_cstoryintertask.c, kept apart because its declarations differ from its neighbours'. */
/* 800BCD50 size 0x2B0 proven: RTTI class CStoryInterTask, vtable 8026CF08; slot 44, state 6 */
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
typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x98A];
    /* 0x98A */ s16 stage;
} SaveSlot;
extern void *g_padManager;
extern GameData *gGameData;
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void StoryInterCtrl_Setup(void *self, void *menuData);
void SceneManager_SetOutlineEnabled(void *self, s32 isEnabled);
void GameData_StampSaveTime(GameData *self);
void *operator_new(u32 size, s32 heap);
LwTask *CSaveLoadTask_ctor(void *self, s32 priority);
void StoryInterCtrl_dtor(void *self, s32 flag);
void MenuData_PlayBgm(void *self, s32 track);
s32 StoryInterCtrl_Update(void *self);
s32 StoryInterCtrl_GetCursor(void *self);
LwTask *CTuneUpTask_ctor(void *self, s32 priority);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void MenuData_Destroy(void);
void FontMgr_ReleaseFont(void *self, s32 font);
void GameData_SetupStoryRace(GameData *self, s32 race);
LwTask *CRaceGameTask_ctor(void *self, s32 priority);
LwTask *CMMenuTestTask_ctor(void *self, s32 priority);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
}

/* Main step of the intermission menu task. Step 0 waits for the files and saves the game first if something has
 * changed; step 1 runs the menu and opens the tune-up menu, the race of the stage, or the main menu. */
extern "C" s32 CStoryInterTask_Main(LwTask *self) {
    void *padManager = g_padManager;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            StoryInterCtrl_Setup(self->ctrl, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            /* Something is not saved yet: write the save data as a child task and come back. */
            if (gGameData->modified) {
                GameData_StampSaveTime(gGameData);
                {
                    void *task = operator_new(0x34, 0);

                    if (task != NULL) {
                        task = CSaveLoadTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                if (self->ctrl != NULL) {
                    StoryInterCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->requestState7();
            }
            gGameData->player = 1;
            MenuData_PlayBgm(self->menuData, 0);
            self->step = 1;
        }
    } else if (self->step == 1) {
        if (StoryInterCtrl_Update(self->ctrl) == 0) {
            /* The player has made a choice. */
            switch (StoryInterCtrl_GetCursor(self->ctrl)) {
            /* Tune-up menu. */
            case 0:
                {
                    void *task = operator_new(0x24, 0);

                    if (task != NULL) {
                        task = CTuneUpTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Start the race: free the menu files and fonts, then set up the race of the present stage. */
            case 1: {
                SaveSlot *slot = GameData_GetActiveSlot(gGameData);

                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                GameData_SetupStoryRace(gGameData, slot->stage);
                {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CRaceGameTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                self->kill();
                break;
            }
            /* Back to the main menu. */
            case 2:
                {
                    void *task = operator_new(0x24, 0);

                    if (task != NULL) {
                        task = CMMenuTestTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                gGameData->storyCursor = 0;
                break;
            }
            if (self->child != NULL) {
                /* Only the tune-up menu comes back to this task. */
                if (StoryInterCtrl_GetCursor(self->ctrl) == 0) {
                    self->requestState7();
                } else {
                    self->kill();
                }
                if (self->ctrl != NULL) {
                    StoryInterCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
            }
        }
        /* Cancel does nothing here. */
        if (Pad_IsTrig(padManager, 0, 0x400)) {
        }
    }
    return 0;
}
#pragma cplusplus reset
