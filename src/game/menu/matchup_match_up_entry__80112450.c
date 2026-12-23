/* game/menu/matchup_match_up_entry__80112450.c: CMatchUpEntry_SetPlayerState. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80112450 size 0x20C proven: 9-case switch, anims, starts Remote read */
#include "wb/menu.h"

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
    CTextPaneSet *panes;
    void **anims;
} EntryWindow;

typedef struct EntryPlayer {
    EntryRecord *record;
    void *panel;
    EntryWindow *window;        /* 0x08 */
    u8 unkC[0x14];
    u8 state;                   /* 0x20 */
} EntryPlayer;

extern void *g_padManager;
s32 Pad_ReadGameData(void *self, s32 pad, void *buffer, u16 size);
void CMatchUpEntry_LeavePlayer(void *self, EntryPlayer *player);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Changes the state of a player in the entry screen and starts the animations for it. States: 0 not joined, 1
 * joining, 2 reading the Wii Remote, 3 done, 4 message, 5 joined, 6 choosing data, 7 controller lost, 8 ready. */
void CMatchUpEntry_SetPlayerState(void *self, EntryPlayer *player, u8 state) {
    EntryRecord *record = player->record;

    switch (state) {
    case 0:
        /* gives the place free again */
        CMatchUpEntry_LeavePlayer(self, player);
        break;
    case 1:
        break;
    case 4:
        break;
    case 7:
        break;
    case 5: {
        EntryWindow *window = player->window;
        Anm_Restart(window->anims[1]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[1]));
        Anm_Restart(window->anims[2]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[2]));
        break;
    }
    case 3: {
        EntryWindow *window = player->window;
        Anm_Restart(window->anims[0]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[0]));
        break;
    }
    case 2: {
        /* start reading 0x86C bytes of player data from the Wii Remote */
        void *padManager = g_padManager;
        record->message = NULL;
        record->data.groups[0].count = 0;
        record->readState = Pad_ReadGameData(padManager, record->pad, *record->data.profile, 0x86C);
        break;
    }
    /* choosing data */
    case 6: {
        EntryWindow *window = player->window;
        Anm_Restart(window->anims[0]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[0]));
        Anm_Restart(window->anims[2]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[2]));
        /* keep the choice when the controller comes back or "ready" is taken back */
        if (player->state != 7 && player->state != 8) {
            /* start with data of this console, then the remote, then the active slot */
            if (record->data.groups[1].count <= 0) {
                if (!record->isGoodData) {
                    record->group = 2;
                } else {
                    record->group = 0;
                }
            } else {
                record->group = 1;
            }
            record->item = 0;
        }
        break;
    }
    case 8: {
        EntryWindow *window = player->window;
        Anm_Restart(window->anims[1]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[1]));
        Anm_Restart(window->anims[2]);
        Model_SetAnim(window->model, Anm_GetObj(window->anims[2]));
        break;
    }
    }
    player->state = state;
}
