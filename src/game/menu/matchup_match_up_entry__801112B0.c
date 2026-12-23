/* game/menu/matchup_match_up_entry__801112B0.c: CMatchUpEntry_ExecEntry. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 801112B0 size 0x2D8 proven: A joins, B cancels for 4 pads */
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

/* Phase in which players join: A on a free controller joins, B takes the player out again. Returns 1 when all
 * players have joined and their animation has ended. B on a controller that has not joined leaves the screen. */
s32 CMatchUpEntry_ExecEntry(MatchUpEntry *self) {
    void *padManager = g_padManager;
    EntryPlayer *player;
    EntryRecord *record;
    EntryRecord *joined;
    s32 pad;
    s32 readyCount = 0;
    u8 isBackPressed[4];
    bool canJoin[4];

    /* controllers that have not joined yet can still take a place */
    memset(isBackPressed, 0, sizeof(isBackPressed));
    memset(canJoin, 1, sizeof(canJoin));
    record = self->records;
    for (s32 i = 0; i < 4; i++) {
        canJoin[i] = self->records[i].isJoined == 0;
    }
    player = self->players;
    for (s32 i = 0; i < self->playerCount; player++, i++) {
        switch (player->state) {
        /* free place: the first controller that presses A gets it */
        case 0:
            for (pad = 0; pad < 4; pad++) {
                if (Pad_IsConnected(padManager, pad) && canJoin[pad]) {
                    if (Pad_IsTrig(padManager, pad, 0x800)) {
                        if (CMatchUpEntry_JoinPlayer(self, player, pad)) {
                            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
                        }
                        break;
                    }
                    /* B is only noted here and handled at the end */
                    if (Pad_IsTrig(padManager, pad, 0x400)) {
                        isBackPressed[pad] = 1;
                        break;
                    }
                }
            }
            break;
        /* panel is opening */
        case 1:
            if (Anm_IsEnd(player->panel->anims[0])) {
                CMatchUpEntry_SetPlayerState(self, player, 5);
            }
            break;
        /* joined: leaves again when B is pressed or the controller is lost */
        case 5: {
            joined = player->record;

            if (!Pad_IsConnected(padManager, joined->pad) || Pad_IsTrig(padManager, joined->pad, 0x400)) {
                if (Pad_IsTrig(padManager, joined->pad, 0x400)) {
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                }
                CMatchUpEntry_SetPlayerState(self, player, 0);
            /* counts as ready after the animation */
            } else if (Anm_IsEnd(player->window->anims[2])) {
                readyCount++;
            }
            break;
        }
        }
    }
    if (readyCount == self->playerCount) {
        return 1;
    }
    /* back on a remote that has not joined leaves the screen */
    for (s32 pad = 0; pad < 4; record++, pad++) {
        if (isBackPressed[pad] && !record->isJoined) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->isDecided = 0;
            self->isCancelled = 1;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
