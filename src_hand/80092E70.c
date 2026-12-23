extern const char sDefaultPlayerName[]; /* the name of the rider, at +9 the name of the bike */
void GameData_InitSlot(GameData *self, SaveSlot *slot);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
char *strcpy(char *dst, const char *src);

/* Clears all save slots and makes the default profile of slot 0, which all players use. */
void GameData_ctor(GameData *self) {
    SaveSlot *slot;
    s32 i;

    for (i = 0; i < 5; i++) {
        self->slots[i].id = i;
        GameData_InitSlot(self, &self->slots[i]);
    }
    self->activeSlot = &self->slots[0];
    self->mode = 5;
    self->racerCount = 1;
    memset(self->racerChar, 0, sizeof(self->racerChar));
    memset(self->racerBike, 0, sizeof(self->racerBike));
    memset(self->racerHelmet, 0, sizeof(self->racerHelmet));
    memset(self->racerSuit, 0, sizeof(self->racerSuit));
    memset(self->racerDeck, 0, sizeof(self->racerDeck));
    self->course = 0;
    self->bgm = 17;
    self->grandPrix = 0;
    slot = &self->slots[0];
    strcpy(slot->name, sDefaultPlayerName);
    strcpy(slot->bikeName, sDefaultPlayerName + 9);
    slot->ownedBikes = 0xFFFFF;
    slot->character = 0;
    slot->unk48 = 3;
    slot->unk50 = 1;
    for (i = 0; i < 5; i++) {
        slot->parts[i] = -1;
    }
    slot->bikeParam[0] = 4;
    slot->bikeParam[1] = 4;
    slot->bikeParam[2] = 4;
    slot->bikeParam[3] = 0;
    slot->bikeParam[4] = 1;
    slot->unk234 = 15;
    slot->deck[26] = 15;
    slot->deck[27] = -1;
    slot->deck[28] = -1;
    slot->deck[1] = 1;
    slot->deck[2] = 2;
    slot->deck[3] = 2;
    slot->deck[4] = 43;
    slot->deck[5] = 44;
    slot->deck[6] = 45;
    slot->deck[7] = 45;
    slot->deck[8] = 45;
    slot->deck[9] = 50;
    slot->deck[10] = 68;
    slot->deck[11] = 68;
    slot->deck[12] = 106;
    slot->deck[13] = 114;
    slot->deck[14] = 114;
    slot->deck[15] = 114;
    slot->unk3A0 = 15;
    slot->used = 1;
    for (i = 0; i < 8; i++) {
        self->playerPad[i] = i;
    }
    for (i = 0; i < 10; i++) {
        slot->unk98C[i] = 0;
    }
    slot->unk9A0 = 0;
    slot->unk9A2 = 0;
    slot->unk87C = 0;
    self->playerCount = 1;
    self->unk353C = 1;
    for (i = 0; i < 4; i++) {
        self->menuCursor[i] = 0;
    }
    self->unk3550 = 0;
    for (i = 0; i < 4; i++) {
        self->flag7B34[i] = 0;
    }
    self->mainPad = 0;
    for (i = 0; i < 4; i++) {
        memcpy(self->profile[i], slot->name, sizeof(self->profile[0]));
    }
    self->unk7D4C = 0;
}
