/* game/menu/matchup_match_up_entry__801116C8.c: CMatchUpEntry_ExecDataSelect. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 801116C8 size 0x3A4 proven: choose which data, decide */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct MatchUpDataGroup {
    const char **names;
    s32 count;
} MatchUpDataGroup;

typedef struct EntryRecord {
    u8 isGoodData;              /* the profile of the remote was read */
    u8 isJoined;
    s8 group;                   /* chosen save data: group and place in the group */
    s8 item;
    s8 slot;
    u8 unk5[3];
    s32 pad;                    /* 0x08 */
    s32 readState;              /* 0x0C */
    const char *message;        /* 0x10 */
    union {
        void **profile;         /* first name of the first group */
        MatchUpDataGroup groups[3]; /* 0x14 remote, used slots, active slot */
    } data;
} EntryRecord;

typedef struct EntryWindow {
    void *model;
    CTextPaneSet *panes;        /* the first pane gives the place of the model */
    void **anims;
} EntryWindow;

typedef struct EntryPlayer {
    EntryRecord *record;
    EntryWindow *panel;         /* 0x04 */
    EntryWindow *window;        /* 0x08 */
    EntryWindow *dataWindow;    /* 0x0C */
    EntryWindow *number;        /* 0x10 */
    void *unk14;
    CButtonGuide *guide;        /* 0x18 */
    void *unk1C;
    u8 state;                   /* 0x20 */
} EntryPlayer;

typedef struct EntryDialog {
    u8 unk0[0x34];
    Vec3f pos;                  /* 0x34 */
    u8 unk40[0x28];
    u8 unk68;
} EntryDialog;

typedef struct MatchUpEntry {
    u8 phase;                   /* 2 join, 3 read remotes, 4 choose data, 5 done */
    u8 unk1[0x127];
    void *dialogModel;          /* 0x128 */
    u8 unk12C[0x1C];
    EntryWindow title;          /* 0x148 */
    const char *texts[7];       /* 0x154 */
    const char *joinText;       /* 0x170 */
    u8 unk174[0x1C];
    const char *readingText;    /* 0x190 */
    u8 unk194[0x24];
    EntryPlayer players[4];     /* 0x1B8 */
    EntryPlayer *messagePlayer; /* 0x248 */
    s32 unk24C;
    s32 playerCount;            /* 0x250 */
    u8 unk254[0x38];
    Vec3f scale;                /* 0x28C */
    EntryRecord records[4];     /* 0x298 */
    EntryDialog *dialog;        /* 0x348 */
    s32 unk34C;
    s32 joinedCount;            /* 0x350 */
    u8 isCancelled;             /* 0x354 */
    u8 isDecided;
} MatchUpEntry;

extern void *g_padManager;
extern void *gSoundManager;
extern void *g_sceneManager;
extern void *gMenuData;
extern const f32 lbl_803B2FA8;  /* 1.0f, default volume */
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_IsConnected(void *self, s32 pad);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void *memset(void *dst, s32 value, u32 size);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
s32 Anm_IsEnd(void *anm);
void Model_SetAnim(void *model, void *obj);
s32 CMatchUpEntry_JoinPlayer(MatchUpEntry *self, EntryPlayer *player, s32 pad);
s32 CMatchUpEntry_ExecMessage(MatchUpEntry *self);
void CMatchUpEntry_PrevData(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_NextData(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_SetPhase(MatchUpEntry *self, s32 phase);
void CMatchUpEntry_SetPlayerState(MatchUpEntry *self, EntryPlayer *player, u8 state);
void CMatchUpEntry_DrawDataPanel(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawEntryComplete(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawReadyPanel(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawMessage(MatchUpEntry *self);

/* Phase in which each player chooses his data (Wii Remote, a save slot or the current game). Returns 1 when all
 * players are ready. A lost controller stops everything and shows a message. */
s32 CMatchUpEntry_ExecDataSelect(MatchUpEntry *self) {
    EntryPlayer *player = self->players;
    s32 readyCount = 0;
    void *padManager = g_padManager;
    EntryRecord *record;

    for (s32 i = 0; i < self->playerCount; i++) {
        EntryPlayer *lost = &self->players[i];

        switch (lost->state) {
        /* controller lost: only this message is handled until it is closed */
        case 7:
            self->dialog->unk68 = 1;
            if (self->messagePlayer == NULL) {
                self->messagePlayer = lost;
                record = lost->record;
                if (!CMatchUpEntry_ExecMessage(self)) {
                    CMatchUpEntry_SetPlayerState(self, self->messagePlayer, 6);
                }
                record->message = self->readingText;
                return 0;
            }
            break;
        }
    }
    for (s32 i = 0; i < self->playerCount; player++, i++) {
        record = player->record;
        switch (player->state) {
        /* choosing: left and right go through all data */
        case 6:
            if (Pad_IsConnected(padManager, record->pad)) {
                /* left: earlier entry, with the arrow animation */
                if (Pad_IsRepeat(padManager, record->pad, 1)) {
                    record->item--;
                    SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    EntryWindow *window = self->players[i].dataWindow;
                    Anm_Restart(window->anims[0]);
                    Model_SetAnim(window->model, Anm_GetObj(window->anims[0]));
                    CMatchUpEntry_PrevData(self, player);
                /* right: next entry */
                } else if (Pad_IsRepeat(padManager, record->pad, 2)) {
                    record->item++;
                    SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    EntryWindow *window = self->players[i].dataWindow;
                    Anm_Restart(window->anims[1]);
                    Model_SetAnim(window->model, Anm_GetObj(window->anims[1]));
                    CMatchUpEntry_NextData(self, player);
                } else if (Pad_IsTrig(padManager, record->pad, 0x800)) {
                    s32 isUsable = 1;

                    /* A: group 0 is the Wii Remote; it cannot be chosen without good data */
                    if (record->group == 0 && !record->isGoodData) {
                        isUsable = 0;
                    }
                    void *soundManager = gSoundManager;
                    if (isUsable) {
                        SoundManager_Play(soundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
                        CMatchUpEntry_SetPlayerState(self, player, 8);
                    } else {
                        SoundManager_Play(soundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else if (Pad_IsTrig(padManager, record->pad, 0x400)) {
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    /* B: all players go back to joining */
                    CMatchUpEntry_SetPhase(self, 2);
                }
            } else {
                CMatchUpEntry_SetPlayerState(self, player, 7);
            }
            break;
        case 7:
            break;
        /* ready: B takes it back */
        case 8:
            if (Pad_IsConnected(padManager, record->pad)) {
                if (Pad_IsTrig(padManager, record->pad, 0x400)) {
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    CMatchUpEntry_SetPlayerState(self, player, 6);
                } else if (Anm_IsEnd(player->window->anims[2])) {
                    readyCount++;
                }
            } else {
                CMatchUpEntry_SetPlayerState(self, player, 7);
            }
            break;
        }
    }
    return readyCount == self->playerCount;
}
}
#pragma cplusplus reset
