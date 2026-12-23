/* game/race2/data_game_data_part2.c  0x80093DE4-0x800940E8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 GameData_GetGrandPrix(GameData *self);
s16 GameData_GetGrandPrixProgress(GameData *self);
s32 GameData_GetPlayerDeck(GameData *self, s32 arg1);
s32 GameData_GetPlayerProfile(s32 arg0, s32 arg1);
s32 GameData_GetUnk5970(GameData *self, s32 arg1);
void GameData_InitVersusProfiles(GameData *self);
void GameData_LoadPlayerProfileFromActive(GameData *self, s32 player);
void GameData_LoadPlayerProfileFromRemote(GameData *self, s32 player);
void GameData_LoadPlayerProfileFromSlot(GameData *self, s32 player, s32 slot);
void GameData_SetGrandPrix(GameData *self, s32 arg1);
void GameData_SetGrandPrixProgress(GameData *self, s16 arg1);
void GameData_SetupVersus(GameData *self);
void GameData_StampSaveTime(GameData *self);
u64 OSGetTime(void);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);
extern TextData *gTextData;
extern const s32 lbl_80253DB0[];
void *memcpy(void *dst, const void *src, u32 size);
s32 sprintf(char *dst, const char *format, ...);

/* 80093DE4 size 0x38 proven: OSGetTime into slot+9A8 */
/* Stores the current time as save time in the active save slot. */
void GameData_StampSaveTime(GameData *self) {
    *(u64 *) &self->activeSlot->saveTimeHi = OSGetTime();
}

/* 80093E1C size 0x8 proven: setter 3538 */
void GameData_SetGrandPrix(GameData *self, s32 arg1) {
    self->grandPrix = arg1;
}

/* 80093E24 size 0x8 proven: getter 3538 */
s32 GameData_GetGrandPrix(GameData *self) {
    return self->grandPrix;
}

/* 80093E2C size 0x18 proven: slot+918[gp] */
void GameData_SetGrandPrixProgress(GameData *self, s16 arg1) {
    self->activeSlot->grandPrixProgress[self->grandPrix] = arg1;
}

/* 80093E44 size 0x18 proven: slot+918[gp] */
s16 GameData_GetGrandPrixProgress(GameData *self) {
    return self->activeSlot->grandPrixProgress[self->grandPrix];
}

/* 80093E5C size 0x5C likely: 34B0=2, start ranks in reverse racer order, default bgm by course from 80253DB0 | live: ran only where expected */
/* Prepares a versus race: game mode 2 and the starting order. */
void GameData_SetupVersus(GameData *self) {
    s32 i;

    self->gameMode = 2;
    for (i = 0; i < self->racerCount; i++) {
        /* The start order is turned around: racer 0 starts last. */
        self->startRank[i] = self->racerCount - i - 1;
    }
    /* No music chosen: take the normal music of the course. */
    if (self->bgm < 0) {
        self->bgm = lbl_80253DB0[self->course];
    }
}

/* 80093EB8 size 0x20 likely: 34B0=2 and clears the four profile flags 5784 | live: ran only where expected */
void GameData_InitVersusProfiles(GameData *self) {
    self->gameMode = 2;
    self->profileValid[0] = 0;
    self->profileValid[1] = 0;
    self->profileValid[2] = 0;
    self->profileValid[3] = 0;
}

/* 80093ED8 size 0xA0 proven: copies active slot into profile/deck */
/* Copies the active save slot into the profile of a player and fills in his deck. The deck gets a name made
 * from the player name. */
void GameData_LoadPlayerProfileFromActive(GameData *self, s32 player) {
    memcpy(self->profile[player], self->activeSlot->name, sizeof(self->profile[0]));
    self->profileValid[player] = 1;
    /* The deck lies at 0x360 in the profile and is 0x3A bytes long. */
    memcpy(&self->playerDeck[player].id, &self->profile[player][0x360], 0x3A);
    sprintf(self->playerDeck[player].name, TextData_GetText(gTextData, 15, 0, 7937), self->profile[player]);
}

/* 80093F78 size 0xA4 proven: copies the given slot into profile/deck */
/* Copies a chosen save slot into the profile of a player and fills in his deck. The deck gets a name made from
 * the player name. */
void GameData_LoadPlayerProfileFromSlot(GameData *self, s32 player, s32 slot) {
    memcpy(self->profile[player], self->slots[slot].name, sizeof(self->profile[0]));
    self->profileValid[player] = 1;
    /* The deck lies at 0x360 in the profile and is 0x3A bytes long. */
    memcpy(&self->playerDeck[player].id, &self->profile[player][0x360], 0x3A);
    sprintf(self->playerDeck[player].name, TextData_GetText(gTextData, 15, 0, 7937), self->profile[player]);
}

/* 8009401C size 0x9C proven: memcpy 86C bytes from 5980[] to 35D4[], builds deck */
/* Copies the remote profile of a player (data from outside this save file) into his profile and fills in his
 * deck. The deck gets a name made from the player name. */
void GameData_LoadPlayerProfileFromRemote(GameData *self, s32 player) {
    memcpy(self->profile[player], self->remoteProfile[player], sizeof(self->profile[0]));
    self->profileValid[player] = 1;
    /* The deck lies at 0x360 in the profile and is 0x3A bytes long. */
    memcpy(&self->playerDeck[player].id, &self->profile[player][0x360], 0x3A);
    sprintf(self->playerDeck[player].name, TextData_GetText(gTextData, 15, 0, 7937), self->profile[player]);
}

/* 800940B8 size 0x10 proven: 35D4 + n*86C */
s32 GameData_GetPlayerProfile(s32 arg0, s32 arg1) {
    return arg0 + (arg1 * 0x86C) + 0x35D4;
}

/* 800940C8 size 0x10 proven: 5788 + n*7A */
s32 GameData_GetPlayerDeck(GameData *self, s32 arg1) {
    return (s32) &self->playerDeck[arg1];
}

/* 800940D8 size 0x10 guess: getter 5970[] | live: ran only where expected */
s32 GameData_GetUnk5970(GameData *self, s32 arg1) {
    return self->unk5970[arg1];
}
