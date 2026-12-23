/* game/menu/matchup_match_up_entry__8011265C.c: CMatchUpEntry_JoinPlayer. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 8011265C size 0x1CC proven: pad a2 takes a free entry slot */
#include "wb/menu.h"

typedef struct PictureSet {
    void *model;
    s32 unk4;
    void **anims;
} PictureSet;

typedef struct EntryText {
    u8 unk0[0x18];
    s32 pad;                /* number shown in the text */
} EntryText;

typedef struct EntryRecord {
    u8 isLeaving;
    u8 isJoined;
    u8 unk2[2];
    s8 slot;
    u8 unk5[3];
    s32 pad;
    u8 unkC[8];
    void **profile;         /* 0x14 */
    u8 unk18[0x14];
} EntryRecord;

typedef struct EntryPlayer {
    EntryRecord *record;
    PictureSet *panel;
    u8 unk8[8];
    PictureSet *number;     /* 0x10 */
    u8 unk14[4];
    EntryText *texts[2];    /* 0x18 */
    u8 state;
    u8 unk21[3];
} EntryPlayer;

typedef struct CMatchUpEntry {
    u8 unk0[0x1B8];
    EntryPlayer players[4];
    void *messagePlayer;
    s32 unk24C;
    s32 playerCount;        /* 0x250 */
    u8 unk254[0x44];
    EntryRecord records[4]; /* 0x298 */
    u8 unk348[8];
    s32 joinedCount;        /* 0x350 */
} CMatchUpEntry;

extern void *gGameData;
void *GameData_GetRemoteProfile(void *gameData, s32 pad);
void Anm_Restart(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);
void CMatchUpEntry_SetPlayerState(CMatchUpEntry *self, EntryPlayer *player, u8 state);

/* Gives a free place in the entry screen to the player with controller pad. Returns 1, or 0 if all places are
 * taken, this place is in use or the controller has joined already. */
s32 CMatchUpEntry_JoinPlayer(CMatchUpEntry *self, EntryPlayer *player, s32 pad) {
    EntryRecord *record;
    PictureSet *picture;
    u8 slot;

    if (self->playerCount <= self->joinedCount) {
        return 0;
    }
    if (player->record != NULL) {
        return 0;
    }
    record = &self->records[pad];
    if (record->isJoined) {
        return 0;
    }
    /* number of this place */
    for (slot = 0; slot < 4; slot++) {
        if (&self->players[slot] == player) {
            break;
        }
    }
    /* there is one record per controller */
    record->isJoined = 1;
    record->pad = pad;
    record->slot = slot;
    record->isLeaving = 0;
    *record->profile = GameData_GetRemoteProfile(gGameData, pad);
    /* opening animation, and the number of the controller */
    picture = player->panel;
    Anm_Restart(picture->anims[0]);
    Model_SetAnim(picture->model, Anm_GetObj(picture->anims[0]));
    picture = player->number;
    Anm_SetFrame(picture->anims[0], (f32)record->pad);
    Model_SetAnim(picture->model, Anm_GetObj(picture->anims[0]));
    /* both button helps show the keys of this controller */
    player->texts[0]->pad = record->pad;
    player->texts[1]->pad = record->pad;
    CMatchUpEntry_SetPlayerState(self, player, 1);
    player->record = record;
    self->joinedCount++;
    return 1;
}
