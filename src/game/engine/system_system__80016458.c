/* game/engine/system_system__80016458.c: System_Init. Belongs to game/engine/system_system.c, kept apart because its declarations differ from its neighbours'. */
/* 80016458 size 0x158 proven: SCInit, then creates and initialises every manager */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct SoundManager;
struct FontMgr;
struct CDVDErrTask;
struct InitTask;
void SCInit(void);
u32 SCCheckStatus(void);
void CLwGraphics_Create(CLwGraphics *self);
void CLwGraphics_Init(CLwGraphics *self);
void Pad_Create(PadManager *self);
void Pad_Init(PadManager *self);
void Pad_SetDataMode(PadManager *self, s32 mode);
void TaskManager_Create(TaskManager *self);
void TaskManager_Init(TaskManager *self);
void FileManager_Create(FileManager *self);
void FileManager_Init(FileManager *self);
void DebugFont_Create(DebugFont *self);
void DebugFont_Init(DebugFont *self);
void FontMgr_Create(FontMgr *self);
void FontMgr_Init(FontMgr *self, s32 heap);
void SceneManager_Create(SceneManager *self);
void SceneManager_Init(SceneManager *self);
struct HomeButton;
struct GameData;
void HomeButton_Create(HomeButton *self);
void HomeButton_Init(HomeButton *self);
void EffectManager_Create(EffectManager *self);
void EffectManager_Init(EffectManager *self);
void SoundManager_Create(SoundManager *self);
void SoundManager_Init(SoundManager *self);
void GameData_Create(GameData *self);
void GameData_ctor(GameData *self);
void CDVDErrTask_Create(CDVDErrTask *self);
void *operator_new(u32 size, s32 heap);
InitTask *CInitTask_ctor(void *self, s32 priority);
void System_ResetCallback(void);
void System_PowerCallback(void);
void (*OSSetResetCallback(void (*callback)(void)))(void);
void (*OSSetPowerCallback(void (*callback)(void)))(void);
extern CLwGraphics *g_graphics;
extern PadManager *g_padManager;
extern TaskManager *g_taskManager;
extern FileManager *g_fileManager;
extern DebugFont *g_debugFont;
extern FontMgr *gFontMgr;
extern SceneManager *g_sceneManager;
extern HomeButton *g_homeButton;
extern EffectManager *g_effectManager;
extern SoundManager *gSoundManager;
extern GameData *gGameData;
extern CDVDErrTask *gDVDErrTask;
/* starts every manager of the engine and adds the first task */
void System_Init(void) {
    SCInit();
    while (SCCheckStatus() != 0) {
    }
    OSInitFastCast();
    CLwGraphics_Create(g_graphics);
    CLwGraphics_Init(g_graphics);
    Pad_Create(g_padManager);
    Pad_Init(g_padManager);
    Pad_SetDataMode(g_padManager, 1);
    TaskManager_Create(g_taskManager);
    TaskManager_Init(g_taskManager);
    FileManager_Create(g_fileManager);
    FileManager_Init(g_fileManager);
    DebugFont_Create(g_debugFont);
    DebugFont_Init(g_debugFont);
    FontMgr_Create(gFontMgr);
    FontMgr_Init(gFontMgr, 0);
    SceneManager_Create(g_sceneManager);
    SceneManager_Init(g_sceneManager);
    HomeButton_Create(g_homeButton);
    HomeButton_Init(g_homeButton);
    EffectManager_Create(g_effectManager);
    EffectManager_Init(g_effectManager);
    SoundManager_Create(gSoundManager);
    SoundManager_Init(gSoundManager);
    GameData_Create(gGameData);
    GameData_ctor(gGameData);
    OSSetResetCallback(System_ResetCallback);
    OSSetPowerCallback(System_PowerCallback);
    CDVDErrTask_Create(gDVDErrTask);
    void *task = operator_new(0x18, 0);
    if (task != NULL) {
        CInitTask_ctor(task, 2);
    }
}
}
#pragma cplusplus reset
