extern FileManager *g_fileManager;
extern PadManager *g_padManager;
extern void *g_homeButton;
extern SceneManager *g_sceneManager;
extern TaskManager *g_taskManager;
extern CLwGraphics *g_graphics;
void FileManager_Update(FileManager *self);
void Pad_Update(PadManager *self);
void HomeButton_Update(void *self);
s32 HomeButton_IsOpen(void *self);
void HomeButton_Draw(void *self);
void SceneManager_SkipOutline(SceneManager *self);
void TaskManager_Update(TaskManager *self, s32 mode);
void TaskManager_PostUpdate(TaskManager *self);
void TaskManager_DeleteDead(TaskManager *self);
void TaskManager_Draw(TaskManager *self, s32 mode);
void TaskManager_DrawLate(TaskManager *self, s32 mode);
void TaskManager_CallSlot6C(TaskManager *self);
void Memory_ProcessFrees(void);
void CLwGraphics_CalcMain(CLwGraphics *self);
void CLwGraphics_CalcLate(CLwGraphics *self);
void CLwGraphics_WaitAndSwap(CLwGraphics *self);
void CLwGraphics_Draw(CLwGraphics *self);
void fn_8001732C(CLwGraphics *self);
void CLwGraphics_CopyDisp(CLwGraphics *self);
void System_ProcessExit(GameSystem *self);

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
