/* game/engine/system_system_part2.c  0x800165B0-0x80016950. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CLwGraphics_CalcLate(CLwGraphics *self);
void CLwGraphics_CalcMain(CLwGraphics *self);
void CLwGraphics_CopyDisp(CLwGraphics *self);
void CLwGraphics_Draw(CLwGraphics *self);
void CLwGraphics_WaitAndSwap(CLwGraphics *self);
void FileManager_Update(FileManager *self);
void HomeButton_Draw(void *self);
s32 HomeButton_IsOpen(void *self);
void HomeButton_Update(void *self);
void Memory_ProcessFrees(void);
void OSRestart(u32 resetCode);
void OSReturnToDataManager(void);
void OSReturnToMenu(void);
void OSShutdownSystem(void);
void Pad_Update(PadManager *self);
s32 SaveDataManager_GetStatus(void *arg0);
void SceneManager_SkipOutline(SceneManager *self);
void SoundManager_Destroy(void *manager);
void SoundManager_StopAll(void *arg0);
s32 System_IsExiting(void *arg0);
void System_MainLoop(GameSystem *self);
void System_ProcessExit(GameSystem *self);
void System_RequestExit(void *arg0, s32 arg1);
void System_SetExitDisabled(void *arg0, s8 arg1);
void TaskManager_CallSlot6C(TaskManager *self);
void TaskManager_DeleteDead(TaskManager *self);
void TaskManager_Draw(TaskManager *self, s32 mode);
void TaskManager_DrawLate(TaskManager *self, s32 mode);
void TaskManager_PostUpdate(TaskManager *self);
void TaskManager_Update(TaskManager *self, s32 mode);
void VISetBlack(s32 arg0);
void fn_8001732C(CLwGraphics *self);
extern void *gSaveDataManager;
extern void *gSoundManager;
extern FileManager *g_fileManager;
extern CLwGraphics *g_graphics;
extern void *g_homeButton;
extern PadManager *g_padManager;
extern SceneManager *g_sceneManager;
extern TaskManager *g_taskManager;

/* 800165B0 size 0x1D4 proven: frame loop calling all manager updates, draw and swap */
/* The main loop of the game. Each pass is one frame: input, task updates, deletion and frees, scene
 * calculation, drawing and the exit check. */
void System_MainLoop(GameSystem *self) {
    s32 mode;
    u8 pause1;
    u8 pause2;
    s32 homeOpen;
    s32 updated;

    while (self->running) {
        /* pauseMode1 is the race pause, pauseMode2 the Wii Remote error. */
        pause1 = self->pauseMode1;
        pause2 = self->pauseMode2;
        FileManager_Update(g_fileManager);
        Pad_Update(g_padManager);
        HomeButton_Update(g_homeButton);
        homeOpen = HomeButton_IsOpen(g_homeButton);
        if (homeOpen) {
            SceneManager_SkipOutline(g_sceneManager);
            /* Only while homeWasOpen is set, which the opening movie does while it plays: the game goes on for up to 18 more frames before it stops. */
            if (self->homeWasOpen && self->homeCounter > 0) {
                self->homeCounter--;
                homeOpen = 0;
            }
        } else {
            self->homeCounter = 18;
        }
        updated = 0;
        if (!homeOpen && self->exitPhase != 3) {
            /* Update the tasks; the Wii Remote error comes before the race pause. */
            if (pause2) {
                TaskManager_Update(g_taskManager, 2);
                mode = 2;
            } else if (pause1) {
                TaskManager_Update(g_taskManager, 1);
                mode = 1;
            } else {
                TaskManager_Update(g_taskManager, 0);
                mode = 0;
            }
            updated = 1;
        }
        if (!homeOpen && self->exitPhase != 3) {
            /* Apply the state changes, then delete dead tasks and free the memory they gave back. */
            TaskManager_PostUpdate(g_taskManager);
        }
        if (updated) {
            TaskManager_DeleteDead(g_taskManager);
        }
        Memory_ProcessFrees();
        if (self->exitPhase == 0 && !homeOpen) {
            /* Calculate the scene and let the tasks draw. Nothing of this happens while the game exits or the Home menu is open. */
            CLwGraphics_CalcMain(g_graphics);
            TaskManager_Draw(g_taskManager, mode);
            if (!pause2 && !pause1) {
                if (self->exitPhase != 3) {
                    TaskManager_CallSlot6C(g_taskManager);
                }
                CLwGraphics_CalcLate(g_graphics);
            }
            TaskManager_DrawLate(g_taskManager, mode);
        }
        /* Wait for the picture change, then draw the new frame. */
        CLwGraphics_WaitAndSwap(g_graphics);
        if (self->exitPhase == 0) {
            CLwGraphics_Draw(g_graphics);
            HomeButton_Draw(g_homeButton);
        }
        fn_8001732C(g_graphics);
        CLwGraphics_CopyDisp(g_graphics);
        /* Go on with a requested reset, power off or return to the menu. */
        System_ProcessExit(self);
    }
}

/* 80016784 size 0x90 proven: stores exit mode and starts the exit phase */
void System_RequestExit(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    if (((void *) gSaveDataManager != NULL) && (SaveDataManager_GetStatus(gSaveDataManager) == 1)) {
        M2C_FIELD(arg0, s32 *, 0xC) = 1;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xC) == 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x18) == 0)) {
        M2C_FIELD(g_homeButton, s8 *, 0x64) = 0;
        SoundManager_StopAll(gSoundManager);
        VISetBlack(1);
        M2C_FIELD(arg0, s32 *, 0xC) = 2;
    }
}

/* 80016814 size 0x8 likely: byte +18 blocks System_RequestExit | live: ran only where expected */
void System_SetExitDisabled(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x18) = arg1;
}

/* 8001681C size 0x14 proven: tests exit phase != 0 */
s32 System_IsExiting(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC) != 0;
}

/* 80016830 size 0x120 proven: fades, stops devices, then reset, menu or power off */
#define g_homeButton (*(u8 * *)&g_homeButton)
#define SaveDataManager_GetStatus ((s32 (*)(void *manager))SaveDataManager_GetStatus)
#define SoundManager_StopAll ((void (*)(void *manager))SoundManager_StopAll)
#define VISetBlack ((void (*)(s32 black))VISetBlack)
/* Carries out a requested exit step by step over several frames: wait for the save data, stop the sound, then
 * reset, return to the menu or switch off. */
void System_ProcessExit(GameSystem *self) {
    s32 status;
    s32 ready;

    if (self->exitDisabled) {
        return;
    }
    ready = 0;
    switch (self->exitPhase) {
    case 0:
        break;
    case 1:
        if (gSaveDataManager != NULL) {
            status = SaveDataManager_GetStatus(gSaveDataManager);
            /* Phase 1: go on only when the save data manager has status 0 or 2, so the save is not cut off. */
            if (status == 0 || status == 2) {
                g_homeButton[0x64] = 0;
                SoundManager_StopAll(gSoundManager);
                /* Make the screen black before the sound system is taken down. */
                VISetBlack(1);
                self->exitPhase = 2;
            }
        }
        break;
    case 2:
        SoundManager_Destroy(gSoundManager);
        self->exitPhase = 3;
        break;
    case 3:
        ready = 1;
        break;
    }
    if (ready) {
        /* 0 restart, 1 Wii menu, 2 power off, 3 data management screen. */
        switch (self->exitMode) {
        case 0:
            OSRestart(0);
            break;
        case 1:
            OSReturnToMenu();
            break;
        case 2:
            OSShutdownSystem();
            break;
        case 3:
            OSReturnToDataManager();
            break;
        }
    }
}
#undef g_homeButton
#undef SaveDataManager_GetStatus
#undef SoundManager_StopAll
#undef VISetBlack
