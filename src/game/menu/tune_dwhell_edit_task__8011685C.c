/* game/menu/tune_dwhell_edit_task__8011685C.c: CDWhellEditMenu_ExecInput. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011685C size 0x158 tested: pad input to the view | live: off: the list does not react to keys; called from Exec only */
#include "wb/menu.h"

extern const f32 lbl_803B2FA8; /* full volume */
extern u8 *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
s32 CDWhellEditView_GetIndex(void *view);
s32 CDWhellEditView_OnKey(void *view, s32 key);
void CDWhellEditView_UpdateSelectedRow(void *view);
void CRidePreview_SetBike(void *preview, s32 view, s16 bike, s16 colour);

typedef struct CDWhellEditMenu {
    MenuObject base;
    void *preview;
} CDWhellEditMenu;

/* Reads the buttons of the Duel Runner design menu. Returns 0 when A has chosen a runner, else 1. The B button
 * is handled by the task that owns the menu. */
s32 CDWhellEditMenu_ExecInput(CDWhellEditMenu *self) {
    s32 previous;
    s32 index;

    CRidePreview_Update(self->preview);
    /* remember the entry to see below whether it changed */
    previous = CDWhellEditView_GetIndex(self->base.view);
    {
        const s32 pad = *(s32 *)(gGameData + 0x7B38);
        void *const pads = g_padManager;
        s32 isRunning = 1;
        s32 isMoved = 0;

        /* 8 is up, 4 is down, 0x800 is A and 0x400 is B */
        if (Pad_IsRepeat(pads, pad, 8)) {
            self->base.result = CDWhellEditView_OnKey(self->base.view, 8);
            isMoved = 1;
        } else if (Pad_IsRepeat(pads, pad, 4)) {
            self->base.result = CDWhellEditView_OnKey(self->base.view, 4);
            isMoved = 1;
        } else if (Pad_IsTrig(pads, pad, 0x800)) {
            /* -1 means the choice was stored */
            if (CDWhellEditView_OnKey(self->base.view, 0x800) == -1) {
                isRunning = 0;
            }
        } else {
            Pad_IsTrig(pads, pad, 0x400);
        }
        if (isMoved) {
            /* cursor sound */
            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        CDWhellEditView_UpdateSelectedRow(self->base.view);
        index = CDWhellEditView_GetIndex(self->base.view);
        /* show the new runner in the preview */
        if (previous != index) {
            CRidePreview_SetBike(self->preview, 0, 0, index);
        }
        return isRunning;
    }
}
