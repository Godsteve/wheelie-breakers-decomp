extern void *g_padManager;
extern void *gPadErrTask;
extern GameData *gGameData;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
void CPadErrTask_Create(void *task);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);

/* the first pad that presses the button becomes the main pad; 0 ends the title */
s32 Title_CheckStart(void *self) {
    s32 result = 1;
    void *padManager;
    s32 pressed = 0;
    s32 pad;

    padManager = g_padManager;
    for (pad = 0; pad < 4; pad++) {
        if (Pad_IsTrig(padManager, pad, 0x800) != 0) {
            pressed = 1;
            gGameData->mainPad = pad;
            if (gPadErrTask == NULL) {
                CPadErrTask_Create(gPadErrTask);
            }
            CPadErrTask_SetWatch(gPadErrTask, pad, 1);
            break;
        }
    }
    if (pressed != 0) {
        result = 0;
    }
    return result;
}
