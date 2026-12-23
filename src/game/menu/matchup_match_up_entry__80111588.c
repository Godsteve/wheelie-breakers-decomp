/* game/menu/matchup_match_up_entry__80111588.c: CMatchUpEntry_ExecRemoteLoad. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80111588 size 0x140 proven: waits for Wii Remote data reads */
#include "wb/menu.h"

typedef struct MatchUpEntryPlayer {
    s32 *data;
    u8 unk4[0x1C];
    u8 state;       /* 2 reading, 3 done, 4 and 7 error */
    u8 unk21[3];
} MatchUpEntryPlayer;

typedef struct CMatchUpEntry {
    u8 unk0[0x1B8];
    MatchUpEntryPlayer players[4];
    MatchUpEntryPlayer *messagePlayer;  /* 0x248 */
    s32 unk24C;
    s32 playerCount;                    /* 0x250 */
} CMatchUpEntry;

s32 CMatchUpEntry_CheckRemoteRead(CMatchUpEntry *self, s32 *data);
s32 CMatchUpEntry_ExecMessage(CMatchUpEntry *self);
void CMatchUpEntry_SetPlayerState(CMatchUpEntry *self, MatchUpEntryPlayer *player, u8 state);

/* Phase in which the data on the Wii Remotes of all players is read. Returns 1 when every player is done. If
 * something went wrong, a message is shown first, one player after the other. */
s32 CMatchUpEntry_ExecRemoteLoad(CMatchUpEntry *self) {
    MatchUpEntryPlayer *player = self->players;
    s32 isIdle = 1;
    s32 doneCount = 0;
    s32 i;

    for (i = 0; i < self->playerCount; player++, i++) {
        switch (player->state) {
        /* reading: -1 = still busy, 6 = finished without problem, other results are the state for a message */
        case 2: {
            s32 result = CMatchUpEntry_CheckRemoteRead(self, player->data);
            if (result != -1) {
                if (result == 6) {
                    CMatchUpEntry_SetPlayerState(self, player, 3);
                } else {
                    if (self->messagePlayer == NULL) {
                        self->messagePlayer = player;
                    }
                    CMatchUpEntry_SetPlayerState(self, player, result);
                }
            } else {
                isIdle = 0;
            }
            break;
        }
        /* this player is done */
        case 3:
            doneCount++;
            break;
        /* 4 and 7: a message for this player is waiting */
        case 4:
        case 7:
            if (self->messagePlayer == NULL) {
                self->messagePlayer = player;
            }
            break;
        }
    }
    /* show the message when nobody is reading any more; the player is done when it is closed */
    if (self->messagePlayer != NULL && isIdle) {
        if (CMatchUpEntry_ExecMessage(self) == 0) {
            CMatchUpEntry_SetPlayerState(self, self->messagePlayer, 3);
        }
    } else if (doneCount == self->playerCount) {
        return 1;
    }
    return 0;
}
