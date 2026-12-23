/* game/race2/menu_main_menu_task__8008BD7C.c: CMMenuTestTask_OnUpdate. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008BD7C size 0x470 proven: vtable+44; starts child tasks by cursor */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void Sleep(); /* +14 wait until the child task ends */
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
    void *next; /* 0x14 */
    s32 state; /* 0x18 0 load menu, 1 run, 2 back to title */
    void *menu; /* 0x1C */
    MenuData *menuData; /* 0x20 */
};
extern void *gFontMgr;
extern GameData *gGameData;
extern void *gPadErrTask;
extern void *gSoundManager;
extern TextData *gTextData;
extern void *g_padManager;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void MenuData_Update(MenuData *self);
s32 MenuData_IsReady(MenuData *self);
void MenuData_PlayBgm(MenuData *self, s32 kind);
void MenuData_StopBgm(MenuData *self);
s32 TextData_IsReady(TextData *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MainMenu_Init(void *self, MenuData *menuData);
s32 MainMenu_Update(void *self);
s32 MainMenu_GetCursor(void *self);
s32 MainMenu_IsDecided(void *self);
void *MainMenu_dtor(void *self, s32 flags);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
SaveSlot *GameData_GetActiveSlot(GameData *self);
s32 GameData_IsMinutePassed(GameData *self);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
void SoundManager_Play(void *self, u32 seId, void *owner, s32 loop, s32 playParam, f32 volume, f32 pitch);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);
void *operator_new(u32 size, s32 heap);
void *CSaveLoadTask_ctor(void *self, s32 priority);
void *CPrologueTask_ctor(void *self, s32 priority);
void *CStoryTitleTask_ctor(void *self, s32 priority);
void *CStoryTask_ctor(void *self, s32 priority);
void *CGrandprixTask_ctor(void *self, s32 priority);
void *CTutorialMenuTask_ctor(void *self, s32 priority);
void *CMatchUpTopTask_ctor(void *self, s32 priority);
void *CTuneUpTask_ctor(void *self, s32 priority);
void *COptionTask_ctor(void *self, s32 priority);
void *CTitleTask_ctor(void *self, s32 priority);
s32 CMMenuTestTask_OnUpdate(CTask *self);

/* new Class(2) with the allocator of the game */
#define NEW_TASK(field, Class, size)      \
    {                                     \
        void *task = operator_new(size, 0); \
        if (task != NULL) {               \
            task = Class##_ctor(task, 2); \
        }                                 \
        field = task;                     \
    }

/* Main step of the main menu task. State 0 waits for files, texts and fonts; state 1 runs the menu and starts
 * the task of the chosen entry. B goes back to the title screen. */
s32 CMMenuTestTask_OnUpdate(CTask *self) {
    void *pads = g_padManager;

    if (self->state == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            MainMenu_Init(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            /* Flag set: run the save task on top of the menu first. */
            if (gGameData->flag7B34[1]) {
                NEW_TASK(self->next, CSaveLoadTask, 0x34);
                self->Sleep();
            }
            MenuData_PlayBgm(self->menuData, 0);
            self->state = 1;
        }
    } else if (self->state == 1) {
        s32 pad = gGameData->mainPad;

        if (MainMenu_Update(self->menu) == 0) {
            /* Remember the entry for the next visit. */
            gGameData->menuCursor[2] = MainMenu_GetCursor(self->menu);
            switch (MainMenu_GetCursor(self->menu)) {
            case 0: {
                SaveSlot *slot = GameData_GetActiveSlot(gGameData);

                /* Story: prologue, story title or story menu, depending on how far the save is. */
                if (slot->storyProgress <= 1) {
                    if (slot->unk98A <= 1) {
                        NEW_TASK(self->next, CPrologueTask, 0x1C);
                    } else {
                        NEW_TASK(self->next, CStoryTitleTask, 0x24);
                    }
                } else {
                    NEW_TASK(self->next, CStoryTask, 0x28);
                }
                break;
            }
            case 1:
                NEW_TASK(self->next, CGrandprixTask, 0x24);
                break;
            case 5:
                NEW_TASK(self->next, CTutorialMenuTask, 0x28);
                break;
            case 2:
                NEW_TASK(self->next, CMatchUpTopTask, 0x24);
                break;
            case 3:
                NEW_TASK(self->next, CTuneUpTask, 0x24);
                break;
            case 4:
                NEW_TASK(self->next, COptionTask, 0x24);
                break;
            }
            if (self->next != NULL) {
                /* These three entries replace the menu. For the others it only sleeps and comes back later. */
                if (MainMenu_GetCursor(self->menu) == 0 || MainMenu_GetCursor(self->menu) == 1
                    || MainMenu_GetCursor(self->menu) == 5) {
                    if (self->menu != NULL) {
                        MainMenu_dtor(self->menu, 1);
                        self->menu = NULL;
                    }
                    self->Finish();
                } else {
                    self->Sleep();
                }
            }
        /* Button B: back to the title, all menu positions are reset. */
        } else if (Pad_IsTrig(pads, pad, 0x400) && MainMenu_IsDecided(self->menu) == 0) {
            gGameData->menuCursor[2] = 0;
            gGameData->menuCursor[1] = 0;
            gGameData->menuCursor[3] = 0;
            gGameData->menuCursor[0] = 0;
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            MenuData_StopBgm(self->menuData);
            /* Save before leaving; state 2 marks that the title follows afterwards. */
            if (GameData_IsMinutePassed(gGameData)) {
                NEW_TASK(self->next, CSaveLoadTask, 0x34);
                self->Sleep();
                self->state = 2;
            } else {
                s32 i;

                if (self->menu != NULL) {
                    MainMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                self->Finish();
                for (i = 0; i < 4; i++) {
                    /* The title does not need to watch for lost Wii Remotes. */
                    CPadErrTask_SetWatch(gPadErrTask, i, 0);
                }
                NEW_TASK(self->next, CTitleTask, 0x30);
            }
        }
    }
    return 0;
}
}
#pragma cplusplus reset
