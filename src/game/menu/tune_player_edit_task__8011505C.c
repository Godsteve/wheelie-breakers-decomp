/* game/menu/tune_player_edit_task__8011505C.c: CPlayerEditMenu_ExecInput. Belongs to game/menu/tune_player_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011505C size 0x154 tested: pad input to the view | live: off: the list does not react to keys; called from Exec only */
#include "wb/menu.h"

extern const f32 lbl_803B2FA8; /* full volume */
extern u8 *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
s32 CPlayerEditView_GetIndex(void *view);
s32 CPlayerEditView_OnKey(void *view, s32 key);
void CPlayerEditView_UpdateSelectedRow(void *view);
void CRidePreview_SetRider(void *preview, s16 character, s16 costume);

typedef struct CPlayerEditMenu {
    MenuObject base;
    void *preview;
} CPlayerEditMenu;

/* Handles the buttons of the "Character Design" screen and updates list and preview. Returns 0 when A has
 * chosen an entry, otherwise 1. */
s32 CPlayerEditMenu_ExecInput(CPlayerEditMenu *self) {
    s32 previous;
    s32 index;

    CRidePreview_Update(self->preview);
    previous = CPlayerEditView_GetIndex(self->base.view);
    {
        const s32 pad = *(s32 *)(gGameData + 0x7B38);
        void *const pads = g_padManager;
        s32 isRunning = 1;
        s32 isMoved = 0;

        /* 8 up, 4 down */
        if (Pad_IsRepeat(pads, pad, 8)) {
            self->base.result = CPlayerEditView_OnKey(self->base.view, 8);
            isMoved = 1;
        } else if (Pad_IsRepeat(pads, pad, 4)) {
            self->base.result = CPlayerEditView_OnKey(self->base.view, 4);
            isMoved = 1;
        } else if (Pad_IsTrig(pads, pad, 0x800)) {
            /* A: -1 means that the choice was taken */
            if (CPlayerEditView_OnKey(self->base.view, 0x800) == -1) {
                isRunning = 0;
            }
        } else {
            /* B is handled by the task */
            Pad_IsTrig(pads, pad, 0x400);
        }
        if (isMoved) {
            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        CPlayerEditView_UpdateSelectedRow(self->base.view);
        index = CPlayerEditView_GetIndex(self->base.view);
        /* another entry: show it in the preview */
        if (previous != index) {
            CRidePreview_SetRider(self->preview, 0, index);
        }
        return isRunning;
    }
}
