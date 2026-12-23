/* game/menu/matchup_match_up_entry__80112E20.c: CMatchUpEntry_ExecMessage. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80112E20 size 0x178 proven: open, wait for A, close */
#include "wb/menu.h"

typedef struct CMatchUpEntry {
    u8 phase;
    u8 unk1[0x247];
    u8 **messagePlayer;     /* 0x248: its first field is the entry record */
    u8 unk24C[0xFC];
    u8 *dialog;             /* 0x348 */
    s32 messageStep;        /* 0x34C */
} CMatchUpEntry;

typedef struct EntryRecord {
    u8 isJoined;
    u8 unk1;
    u8 isLeaving;
    u8 unk3[5];
    s32 pad;
} EntryRecord;

extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* full volume */
void MenuDialogOk_SetButtonState(void *dialog, s32 button, s32 state);
s32 MenuDialogOk_IsButtonAnimEnd(void *dialog, s32 button);
s32 Pad_IsConnected(void *pads, s32 pad);
s32 Pad_IsTrig(void *pads, s32 pad, u32 button);
void CMatchUpEntry_SetPlayerState(CMatchUpEntry *self, void *player, u8 state);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);

/* Shows the message for one player and waits for A on his controller. Returns 1 while it is open and 0 when it
 * is closed or there is none. */
s32 CMatchUpEntry_ExecMessage(CMatchUpEntry *self) {
    void *pads;
    EntryRecord *record;

    if (self->messagePlayer == NULL) {
        return 0;
    }
    self->dialog[0x68] = 1;
    pads = g_padManager;
    record = (EntryRecord *)*self->messagePlayer;
    /* 1 open, 2 wait for A, 3 wait for the button animation */
    switch (self->messageStep) {
    case 1:
        MenuDialogOk_SetButtonState(self->dialog, 0, 0);
        self->messageStep++;
        /* fall through */
    case 2:
        if (Pad_IsConnected(pads, record->pad)) {
            if (Pad_IsTrig(pads, record->pad, 0x800)) {
                /* while reading the Wii Remotes: byte 0 = 0, the data of the remote is not good;
                 * byte 2 = 1, choose group 1, the save slots */
                if (self->phase == 3) {
                    record->isLeaving = 1;
                    record->isJoined = 0;
                }
                MenuDialogOk_SetButtonState(self->dialog, 0, 2);
                self->messageStep++;
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        } else {
            /* controller lost: start again with that message */
            CMatchUpEntry_SetPlayerState(self, self->messagePlayer, 7);
            self->messageStep = 1;
        }
        break;
    case 3:
        if (MenuDialogOk_IsButtonAnimEnd(self->dialog, 0)) {
            self->messageStep = 1;
            return 0;
        }
        break;
    }
    return 1;
}
