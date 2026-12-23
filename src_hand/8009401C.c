extern TextData *gTextData;
void *memcpy(void *dst, const void *src, u32 size);
s32 sprintf(char *dst, const char *format, ...);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);

/* Copies the remote profile of a player (data from outside this save file) into his profile and fills in his
 * deck. The deck gets a name made from the player name. */
void GameData_LoadPlayerProfileFromRemote(GameData *self, s32 player) {
    memcpy(self->profile[player], self->remoteProfile[player], sizeof(self->profile[0]));
    self->profileValid[player] = 1;
    /* The deck lies at 0x360 in the profile and is 0x3A bytes long. */
    memcpy(&self->playerDeck[player].id, &self->profile[player][0x360], 0x3A);
    sprintf(self->playerDeck[player].name, TextData_GetText(gTextData, 15, 0, 7937), self->profile[player]);
}
