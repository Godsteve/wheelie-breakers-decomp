/* game/menu/matchup_match_up_top_task__8011BD68.c: CMatchUpTopTask_Exec. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011BD68 size 0x1E0 proven: vtable slot +44 of RTTI class CMatchUpTopTask */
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
void CMatchUpTopMenu_Start(void *menu, void *menuData);
s32 CMatchUpTopMenu_Exec(void *menu);
void *CMatchUpTopMenu_dtor(void *menu, s32 mode);
s32 CMatchUpTopMenu_GetResult(void *menu);
s32 CMatchUpTopMenu_IsDecided(void *menu);
void GameData_SetPlayerCount(void *gameData, s32 count);
void *CMatchUpTask_ctor(void *self, s32 priority);
}

class MenuRunTask : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuData;
    u8 fromStory;
};

/* Main step of the match-up top task: waits for the files, runs the menu, and then starts the match-up screen
 * for the chosen number of players. */
extern "C" s32 CMatchUpTopTask_Exec(MenuRunTask *self) {
    void *const pads = g_padManager;

    if (self->step == 0) {
        MenuData_Update(self->menuData);
        /* wait until the menu files, the texts and both fonts are loaded, then open the menu */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CMatchUpTopMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        const s32 pad = *(s32 *)(gGameData + 0x7B38);
        if (CMatchUpTopMenu_Exec(self->menu) == 0) {
            void *task;
            void *gameData;
            self->end();
            /* keep the number of players */
            *(s32 *)(gGameData + 0x353C) = CMatchUpTopMenu_GetResult(self->menu);
            gameData = gGameData;
            GameData_SetPlayerCount(gameData, CMatchUpTopMenu_GetResult(self->menu));
            task = operator_new(0x70, 0);
            if (task) {
                task = CMatchUpTask_ctor(task, 2);
            }
            self->child = (LwTask *)task;
            if (task) {
                if (self->menu) {
                    CMatchUpTopMenu_dtor(self->menu, 1);
                    self->menu = NULL;
                }
                /* the screen follows as a child, so this task waits for it instead of ending */
                self->f14();
            }
        /* B before anything was decided: back, and 1 player is the choice next time */
        } else if (Pad_IsTrig(pads, pad, 0x400) && CMatchUpTopMenu_IsDecided(self->menu) == 0) {
            *(s32 *)(gGameData + 0x353C) = 1;
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->end();
        }
    }
    return 0;
}
#pragma cplusplus reset
