/* game/menu/matchup_match_up_top_task__8011BA40.c: CMatchUpTopMenu_ExecInput. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011BA40 size 0x180 tested: pad input to the view | live: off: no key moves the cursor; called from Exec only */
#include "wb/menu.h"

extern const f32 lbl_803B2FA8; /* full volume */
extern u8 *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
s32 Pad_IsRepeat(void *pads, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *pads, s32 pad, u32 buttons);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);
s32 CMatchUpTopView_OnKey(void *view, s32 key);
void CMatchUpTopView_SetItemState(void *view, s32 item, s32 state);
void CMatchUpTopView_Update(void *view);
s32 CMatchUpTopView_UpdateItem(void *view, s32 item);

typedef struct CMatchUpTopMenu {
    void *menuCommon;
    void *view;
    void *dialog;
    s32 state;
    s32 unk10;
    s32 result;
    u8 unk18[8];
    u8 visible;
    u8 isDecided;       /* 0x21: the picture of the chosen item still moves */
} CMatchUpTopMenu;

/* Reads the buttons of the match-up top menu. Returns 0 when the chosen item has finished its animation, else
 * 1. result is the item under the cursor. The B button is handled by the task that owns the menu. */
s32 CMatchUpTopMenu_ExecInput(CMatchUpTopMenu *self) {
    const s32 pad = *(s32 *)(gGameData + 0x7B38);
    void *const pads = g_padManager;
    s32 isRunning = 1;
    s32 isMoved = 0;

    /* A was pressed: only wait for the end of the item's animation */
    if (self->isDecided) {
        if (CMatchUpTopView_UpdateItem(self->view, self->result)) {
            self->isDecided = 0;
            isRunning = 0;
            CMatchUpTopView_SetItemState(self->view, self->result, 0);
        }
        return isRunning;
    }
    /* 8 is up, 4 is down, 0x800 is A and 0x400 is B */
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CMatchUpTopView_OnKey(self->view, 8);
        isMoved = 1;
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CMatchUpTopView_OnKey(self->view, 4);
        isMoved = 1;
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        self->isDecided = 1;
        /* state 2: decided */
        CMatchUpTopView_SetItemState(self->view, self->result, 2);
    } else {
        Pad_IsTrig(pads, pad, 0x400);
    }
    /* cursor sound */
    if (isMoved) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    CMatchUpTopView_Update(self->view);
    return isRunning;
}
