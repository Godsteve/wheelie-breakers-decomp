/* game/menu/matchup_match_up_entry__80111F10.c: CMatchUpEntry_CheckRemoteRead. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80111F10 size 0x124 proven: read result of pad, selects message, checks data 80096530 */
#include "wb/menu.h"

typedef struct EntryRecord {
    u8 isLeaving;               /* also: the profile was read and is good */
    u8 isJoined;
    u8 unk2[2];
    s8 slot;
    u8 unk5[3];
    s32 pad;                    /* 0x08 */
    s32 readState;              /* 0x0C negative: error */
    const char *message;        /* 0x10 */
    void **profile;             /* 0x14 */
    u8 unk18[0x14];
} EntryRecord;

typedef struct CMatchUpEntry {
    u8 unk0[0x190];
    const char *readingText;    /* 0x190 */
    const char *badDataText;
    const char *noRemoteText;   /* 0x198 */
} CMatchUpEntry;

extern void *g_padManager;
extern void *gGameData;
s32 Pad_GetGameDataState(void *self, s32 pad);
s32 Profile_CheckChecksum(void *gameData, void *profile);

/* gives the player state that follows from the state of the remote's memory, -1: none */
s32 CMatchUpEntry_CheckRemoteRead(CMatchUpEntry *self, EntryRecord *record) {
    s32 state = Pad_GetGameDataState(g_padManager, record->pad);
    s32 next = -1;

    record->readState = state;
    record->isLeaving = 0;
    switch (state) {
    case 2:
        next = 4;
        break;
    case 1:
        next = -1;
        break;
    case 0:
        next = 6;
        if (!Profile_CheckChecksum(gGameData, *record->profile)) {
            next = 4;
            record->message = self->badDataText;
        } else {
            record->isLeaving = 1;
        }
        break;
    case -1:
        next = 7;
        record->message = self->readingText;
        break;
    case -2:
        next = 7;
        record->message = self->noRemoteText;
        break;
    case -3:
        next = 7;
        record->message = self->noRemoteText;
        break;
    case -4:
        next = 4;
        record->message = self->noRemoteText;
        break;
    case -5:
        next = 4;
        record->message = self->badDataText;
        break;
    case -6:
        next = 4;
        record->message = self->badDataText;
        break;
    }
    return next;
}
