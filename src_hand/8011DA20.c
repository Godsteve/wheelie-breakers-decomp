extern const f32 lbl_803B2FA8; /* full volume */
extern u8 *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
s32 CStoryNextView_OnKey(void *view, s32 key);
void CStoryNextView_Update(void *view);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);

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
