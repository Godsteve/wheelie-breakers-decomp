/* game/menu/matchup_match_up_entry__80112928.c: CMatchUpEntry_SetPhase. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80112928 size 0x4F8 proven: titles, help, pad rights per phase */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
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
    u8 isAnswered;              /* 0x68 */
} EntryDialog;

typedef struct MatchUpEntry {
    u8 phase;                   /* 2 join, 3 read remotes, 4 choose data, 5 done */
    u8 unk1[0x127];
    void *dialogModel;          /* 0x128 */
    u8 unk12C[4];
    void **dialogAnims;         /* 0x130 */
    u8 unk134[0x14];
    EntryWindow title;          /* 0x148 */
    u8 unk154[0x10];
    const char *joinHelp;       /* 0x164 */
    const char *selectHelp;     /* 0x168 */
    u8 unk16C[4];
    const char *joinText;       /* 0x170 */
    u8 unk174[0x18];
    const char *waitText;       /* 0x18C */
    const char *readingText;    /* 0x190 */
    u8 unk194[0x18];
    const char *joinTitle;      /* 0x1AC */
    u8 unk1B0[4];
    const char *selectTitle;    /* 0x1B4 */
    EntryPlayer players[4];     /* 0x1B8 */
    EntryPlayer *messagePlayer; /* 0x248 */
    s32 decidedCount;           /* 0x24C */
    s32 playerCount;            /* 0x250 */
    s32 slotOrder[5];           /* 0x254 */
    u8 unk268[0x24];
    Vec3f scale;                /* 0x28C */
    EntryRecord records[4];     /* 0x298 */
    EntryDialog *dialog;        /* 0x348 */
    s32 unk34C;
    s32 joinedCount;            /* 0x350 */
    u8 isCancelled;             /* 0x354 */
    u8 isDecided;
} MatchUpEntry;

/* what each player chose, kept while the next screens run */
typedef struct EntrySelection {
    u8 isGoodData;
    u8 isJoined;
    s8 group;
    s8 item;
    u8 slot;
    s32 pad;                    /* 0x08 */
} EntrySelection;

extern EntrySelection gMatchUpEntrySelection[4];
extern u8 gMatchUpEntryFlag;    /* the screen was left with a selection that can be shown again */
extern void *g_padManager;
extern void *gPadErrTask;
extern void *gMenuData;
extern void *gGameData;
void *memset(void *dst, s32 value, u32 size);
s32 Pad_IsConnected(void *self, s32 pad);
void Pad_SetEnabled(void *self, s32 pad, s32 enabled);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);
void MenuData_SetTitle(void *self, const char *text);
void MenuData_SetHelpText(void *self, const char *text);
void MenuDialogOk_SetMessage(EntryDialog *self, const char *message);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);
void GameData_SetPlayerPad(void *self, s32 player, s32 pad);
void GameData_LoadPlayerProfileFromRemote(void *self, s32 pad);
void GameData_LoadPlayerProfileFromSlot(void *self, s32 pad, s32 slot);
void GameData_LoadPlayerProfileFromActive(void *self, s32 pad);
s32 CMatchUpEntry_JoinPlayer(MatchUpEntry *self, EntryPlayer *player, s32 pad);
s32 CMatchUpEntry_CheckRemoteRead(MatchUpEntry *self, EntryRecord *record);
s32 CMatchUpEntry_ExecRemoteLoad(MatchUpEntry *self);
void CMatchUpEntry_SetPlayerState(MatchUpEntry *self, EntryPlayer *player, u8 state);

/* Changes the phase of the entry screen: 2 join, 3 read the Wii Remotes, 4 choose data, 5 finished. Sets titles
 * and help texts and switches the controllers on that are needed. */
void CMatchUpEntry_SetPhase(MatchUpEntry *self, s32 phase) {
    s32 n;
    EntryPlayer *first;
    EntryPlayer *entered;
    EntryRecord *record;
    EntryPlayer *cursor;

    void *padManager = g_padManager;

    switch (phase) {
    case 2: {
        /* join: all places are free, no controller checks */
        MenuData_SetTitle(gMenuData, self->joinTitle);
        MenuData_SetHelpText(gMenuData, self->joinHelp);
        for (s32 i = 0; i < self->playerCount; i++) {
            CMatchUpEntry_SetPlayerState(self, &self->players[i], 0);
        }
        for (s32 i = 0; i < 4; i++) {
            CPadErrTask_SetWatch(gPadErrTask, i, 0);
        }
        break;
    }
    case 3: {
        /* read: show the "please wait" window */
        MenuData_SetTitle(gMenuData, NULL);
        MenuData_SetHelpText(gMenuData, NULL);
        Anm_Restart(self->dialogAnims[0]);
        Model_SetAnim(self->dialogModel, Anm_GetObj(self->dialogAnims[0]));
        MenuDialogOk_SetMessage(self->dialog, self->waitText);
        self->dialog->isAnswered = 0;
        for (s32 i = 0; i < 4; i++) {
            CPadErrTask_SetWatch(gPadErrTask, i, 0);
            Pad_SetEnabled(g_padManager, i, 0);
        }

        /* only the controllers of the players stay switched on */
        entered = self->players;
        first = entered;
        for (n = 0; n < self->playerCount; first++, n++) {
            EntryRecord *record = first->record;

            CPadErrTask_SetWatch(gPadErrTask, record->pad, 1);
            Pad_SetEnabled(g_padManager, record->pad, 1);
        }
        for (s32 i = 0; i < self->playerCount; entered++, i++) {
            CMatchUpEntry_SetPlayerState(self, entered, 2);
        }
        /* nothing to read: go on at once */
        if (CMatchUpEntry_ExecRemoteLoad(self)) {
            CMatchUpEntry_SetPhase(self, 4);
        }
        break;
    }
    case 4: {
        /* choose data */
        MenuData_SetTitle(gMenuData, self->selectTitle);
        MenuData_SetHelpText(gMenuData, self->selectHelp);
        if (gMatchUpEntryFlag) {
            for (s32 i = 0; i < 4; i++) {
                CPadErrTask_SetWatch(gPadErrTask, i, 0);
                Pad_SetEnabled(g_padManager, i, 0);
            }
            for (s32 i = 0; i < self->playerCount; i++) {
                /* coming back to this screen: let the same players join again with their old choice */
                EntrySelection *selected = &gMatchUpEntrySelection[i];
                EntryPlayer *player = &self->players[selected->slot];

                CMatchUpEntry_JoinPlayer(self, player, selected->pad);
                record = player->record;
                record->isGoodData = selected->isGoodData;
                record->isJoined = selected->isJoined;
                record->group = selected->group;
                record->item = selected->item;
                record->slot = selected->slot;
                record->pad = selected->pad;
                CMatchUpEntry_SetPlayerState(self, player, 6);
                record->group = selected->group;
                record->item = selected->item;
                record->data.groups[0].count = 1;
                CPadErrTask_SetWatch(gPadErrTask, record->pad, 1);
                Pad_SetEnabled(g_padManager, record->pad, 1);
            }
        } else {
            cursor = self->players;
            for (s32 i = 0; i < self->playerCount; cursor++, i++) {
                record = cursor->record;

                /* first time: start with the data of the Wii Remote if it is good; SetPlayerState(6) below chooses again */
                record->message = NULL;
                if (CMatchUpEntry_CheckRemoteRead(self, record) == 6 && record->isGoodData == 1) {
                    record->group = 0;
                }
                record->data.groups[0].count = 1;
                if (!Pad_IsConnected(padManager, record->pad)) {
                    CMatchUpEntry_SetPlayerState(self, cursor, 7);
                } else {
                    CMatchUpEntry_SetPlayerState(self, cursor, 6);
                }
            }
        }
        for (s32 i = 0; i < 4; i++) {
            CPadErrTask_SetWatch(gPadErrTask, i, 0);
            Pad_SetEnabled(g_padManager, i, 0);
        }
        cursor = self->players;
        for (s32 i = 0; i < self->playerCount; cursor++, i++) {
            record = cursor->record;

            CPadErrTask_SetWatch(gPadErrTask, record->pad, 1);
            Pad_SetEnabled(g_padManager, record->pad, 1);
        }
        break;
    }
    case 5: {
        memset(gMatchUpEntrySelection, 0, sizeof(gMatchUpEntrySelection));
        /* finished: remember the choices for the next visit */
        gMatchUpEntryFlag = 1;
        EntryPlayer *player = self->players;
        for (s32 i = 0; i < self->playerCount; player++, i++) {
            EntrySelection *selected = &gMatchUpEntrySelection[i];
            record = player->record;

            selected->isGoodData = record->isGoodData;
            selected->isJoined = record->isJoined;
            selected->group = record->group;
            selected->item = record->item;
            selected->slot = record->slot;
            selected->pad = record->pad;
            GameData_SetPlayerPad(gGameData, i, record->pad);
            /* load the profile: 0 Wii Remote, 1 save slot, 2 current game */
            switch (record->group) {
            case 0:
                GameData_LoadPlayerProfileFromRemote(gGameData, record->pad);
                break;
            case 1:
                GameData_LoadPlayerProfileFromSlot(gGameData, record->pad, self->slotOrder[record->item]);
                break;
            case 2:
                GameData_LoadPlayerProfileFromActive(gGameData, record->pad);
                break;
            }
        }
        self->decidedCount = self->playerCount;
        break;
    }
    }
    self->phase = phase;
}
}
#pragma cplusplus reset
