/* game/menu/matchup_match_up_recipe_select_4p_part2.c  0x8010AA10-0x8010B520. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 8010AA10 size 0xB10 proven: per player recipe cursor, decide, cancel */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
typedef struct PlayerRecipe {
    u8 unk0[0x40];
    s16 values[29];             /* 0x40, number 26 is the card count */
} PlayerRecipe;

typedef struct RecipeSelect4P {
    s32 unk0;
    CTextPaneSet *textPanes;    /* 0x004 */
    const char *texts[8];       /* 0x008 number 4 screen title, 5 help, 6 "select", 7 "wait" */
    u8 unk28[0xC];
    s32 unk34;
    s32 cursor[6];              /* 0x038 one for each player */
    void *models[22];           /* 0x050 */
    void *models2[62];          /* 0x0A8 */
    void *anims[64];            /* 0x1A0 16 for each player */
    void *arrowAnims[4];        /* 0x2A0 */
    void *thumbs[4][25];        /* 0x2B0 cards of the chosen recipe */
    u8 isCardOwned[4][25];      /* 0x440 */
    Vec3f pos[62];              /* 0x4A4 models, then ten cards for each player from 22 on */
    u8 isDecided;               /* 0x78C */
    s32 unk790;
    s32 readyCount;             /* 0x794 */
    u8 isReady[4];              /* 0x798 */
    u8 isCardListOpen[4];       /* 0x79C */
    s32 playerCount;            /* 0x7A0 */
    s32 page[4];                /* 0x7A4 */
    s32 ownCount[4];            /* 0x7B4 recipes made by the player and the one in use */
    s32 storyDecks[4][25];      /* 0x7C4 number of each unlocked deck of the game */
    s32 recipeCount[4];         /* 0x954 */
    s32 isCardMissing[4];       /* 0x964 */
    s32 isUsable[4][30];        /* 0x974 the player has all cards of the recipe */
    s32 ownRecipes[4][11];      /* 0xB54 number of each own recipe, -1 the one in use */
    PlayerRecipe *recipes[4][32]; /* 0xC04 */
    u8 isStoryDeck[4];          /* 0xE04 */
    s32 storyDeck[4];           /* 0xE08 place of the deck that belongs to the character */
    CButtonGuide *guide;        /* 0xE18 */
    u8 isWide;                  /* 0xE1C */
    f32 widthScale;             /* 0xE20 */
    s32 cardLeft[150];          /* 0xE24 cards of the player not yet used by the recipe */
} RecipeSelect4P;

typedef struct PlayerValues {
    s32 values[4];
} PlayerValues;

typedef struct PlayerProfile {
    u8 unk0[0x102];
    s16 cards[150];             /* 0x102 how many the player has of each card */
    u8 unk22E[0x16E];
    u32 storyDeckFlags;         /* 0x39C one bit for each unlocked deck */
    u8 unk3A0[4];
    PlayerRecipe recipes[10];   /* 0x3A4 */
} PlayerProfile;

extern const s32 sRecipeListTopLimits[4];  /* first card of each page */
extern PlayerValues lbl_80274DE0;          /* arrow model of each player */
extern PlayerValues lbl_80274DF0;          /* card list model of each player */
extern void *g_padManager;
extern void *gGameData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;  /* 1.0f, default volume */
s32 GameData_GetPlayerPad(void *self, s32 player);
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 pad);
void GameData_SetPlayerDeck(void *self, s32 player, s32 number, s32 isOwn);
void GameData_SetBikeFromDeckIndex(void *self, s32 player);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);
void *operator_new(u32 size, s32 heap);
void *CCardThumb_ctor(void *self);
void *CCardThumb_dtor(void *self, s32 mode);
void CCardThumb_SetCard(void *self, u8 card);
void CCardThumb_SetSize(void *self, s32 size);
void CMatchUpRecipeSelect4P_PlayPanelAnim(RecipeSelect4P *self, s32 anim, s32 player);
void CMatchUpRecipeSelect4P_PlayDecideAnim(RecipeSelect4P *self, s32 anim, s32 player);

static inline void PlayArrowAnim(RecipeSelect4P *self, s32 anim, s32 player) {
    PlayerValues models = lbl_80274DE0;
    void **anm = &self->anims[player * 16 + anim];

    Anm_Restart(*anm);
    Model_SetAnim(self->models[models.values[player]], Anm_GetObj(*anm));
}

static inline void PlayListAnim(RecipeSelect4P *self, s32 anim, s32 player) {
    PlayerValues models = lbl_80274DF0;
    void **anm = &self->anims[player * 16 + anim];

    Anm_Restart(*anm);
    Model_SetAnim(self->models[models.values[player]], Anm_GetObj(*anm));
}

/* what the player had before the keys of this frame */
typedef struct SelectState {
    s32 cursor;
} SelectState;

/* Runs one frame of the recipe choice for up to four players. Returns 1 while the screen stays open and 0 when
 * it is finished; isDecided then tells whether everybody has chosen (1) or the players went back (0). */
s32 CMatchUpRecipeSelect4P_Exec(RecipeSelect4P *self) {
    void *padManager = g_padManager;

    for (s32 player = 0; player < self->playerCount; player++) {
        SelectState old;
        s32 pad = GameData_GetPlayerPad(gGameData, player);
        old.cursor = self->cursor[player];

        /* B: go back if nobody is ready yet, otherwise take back the own choice */
        if (Pad_IsRepeat(padManager, pad, 0x400)) {
            if (!self->isCardListOpen[player]) {
                s32 waiting = 0;

                for (s32 i = 0; i < self->playerCount; i++) {
                    if (!self->isReady[i]) {
                        waiting++;
                    }
                }
                if (waiting == self->playerCount) {
                    self->isDecided = 0;
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    return 0;
                }
                if (self->isReady[player]) {
                    self->isReady[player] = 0;
                    self->readyCount--;
                    CMatchUpRecipeSelect4P_PlayPanelAnim(self, 0, player);
                    CMatchUpRecipeSelect4P_PlayDecideAnim(self, 10, player);
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                }
            }
        /* down: next page of the open card list; there are three pages of up to ten cards */
        } else if (Pad_IsRepeat(padManager, pad, 4)) {
            if (self->isCardListOpen[player]) {
                self->page[player]++;
                if (self->page[player] > 2) {
                    self->page[player] = 0;
                }
                /* skip a page that would be empty */
                if (self->recipes[player][self->cursor[player]]->values[26] <= sRecipeListTopLimits[self->page[player]]) {
                    self->page[player] = 0;
                }
                PlayListAnim(self, 15, player);
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* up: previous page */
        } else if (Pad_IsRepeat(padManager, pad, 8)) {
            if (self->isCardListOpen[player]) {
                self->page[player]--;
                if (self->page[player] < 0) {
                    self->page[player] = 2;
                }
                if (self->recipes[player][self->cursor[player]]->values[26] <= sRecipeListTopLimits[self->page[player]]) {
                    self->page[player] = 1;
                }
                PlayListAnim(self, 14, player);
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* left: previous recipe that can be used */
        } else if (Pad_IsRepeat(padManager, pad, 1)) {
            if (!self->isReady[player]) {
                self->cursor[player]--;
                self->page[player] = 0;
                if (self->cursor[player] < 0) {
                    self->cursor[player] = self->recipeCount[player] - 1;
                }
                for (s32 i = 0; i < self->recipeCount[player]; i++) {
                    if (self->isUsable[player][self->cursor[player]]) {
                        break;
                    }
                    self->cursor[player]--;
                    if (self->cursor[player] >= self->recipeCount[player]) {
                        self->cursor[player] = 0;
                    } else if (self->cursor[player] < 0) {
                        self->cursor[player] = self->recipeCount[player] - 1;
                    }
                }
                PlayArrowAnim(self, 6, player);
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* right: next recipe that can be used */
        } else if (Pad_IsRepeat(padManager, pad, 2)) {
            if (!self->isReady[player]) {
                self->cursor[player]++;
                self->page[player] = 0;
                for (s32 i = 0; i < self->recipeCount[player]; i++) {
                    if (self->isUsable[player][self->cursor[player]]) {
                        break;
                    }
                    self->cursor[player]++;
                    if (self->cursor[player] >= self->recipeCount[player]) {
                        self->cursor[player] = 0;
                    } else if (self->cursor[player] < 0) {
                        self->cursor[player] = self->recipeCount[player] - 1;
                    }
                }
                PlayArrowAnim(self, 7, player);
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* Z: open or close the card list */
        } else if (Pad_IsTrig(padManager, pad, 0x2000)) {
            if (!self->isReady[player]) {
                if (!self->isCardListOpen[player]) {
                    self->isCardListOpen[player] = 1;
                    CMatchUpRecipeSelect4P_PlayPanelAnim(self, 4, player);
                } else {
                    self->isCardListOpen[player] = 0;
                    CMatchUpRecipeSelect4P_PlayPanelAnim(self, 0, player);
                }
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* A: ready, or take it back; not possible while the card list is open */
        } else if (Pad_IsTrig(padManager, pad, 0x800)) {
            if (!self->isCardListOpen[player]) {
                if (!self->isReady[player]) {
                    /* a recipe with missing cards is refused with an error sound */
                    if (!self->isCardMissing[player]) {
                        self->isReady[player] = 1;
                        self->readyCount++;
                        CMatchUpRecipeSelect4P_PlayPanelAnim(self, 4, player);
                        CMatchUpRecipeSelect4P_PlayDecideAnim(self, 12, player);
                        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
                        /* remember whether the deck from the mask unk5970 was chosen */
                        if (self->storyDeck[player] == self->cursor[player]) {
                            self->isStoryDeck[player] = 1;
                        } else {
                            self->isStoryDeck[player] = 0;
                        }
                    } else {
                        SoundManager_Play(gSoundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                } else {
                    self->isReady[player] = 0;
                    self->readyCount--;
                    SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    CMatchUpRecipeSelect4P_PlayPanelAnim(self, 0, player);
                    CMatchUpRecipeSelect4P_PlayDecideAnim(self, 10, player);
                }
            }
        }

        /* everybody is ready: store the decks and leave */
        if (self->readyCount == self->playerCount) {
            for (s32 i = 0; i < self->playerCount; i++) {
                s32 cursor = self->cursor[i];
                s32 isOwn = 0;
                s32 number;

                /* own recipes come first in the list, ready-made decks after them */
                if (cursor < self->ownCount[i]) {
                    isOwn = 1;
                    number = self->ownRecipes[i][cursor];
                } else {
                    number = self->storyDecks[i][cursor - self->ownCount[i]];
                }
                GameData_SetPlayerDeck(gGameData, i, number, isOwn);
                if (self->isStoryDeck[i]) {
                    GameData_SetBikeFromDeckIndex(gGameData, i);
                }
            }
            self->isDecided = 1;
            return 0;
        }

        if (old.cursor != self->cursor[player]) {
            /* build the card pictures of the new recipe and mark the cards the player does not have */
            for (s32 i = 0; i < self->recipes[player][old.cursor]->values[26]; i++) {
                if (self->thumbs[player][i] != NULL) {
                    CCardThumb_dtor(self->thumbs[player][i], 1);
                    self->thumbs[player][i] = NULL;
                }
            }
            PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, GameData_GetPlayerPad(gGameData, player));
            /* count down the owned cards (150 kinds) while going through the recipe */
            for (s32 i = 0; i < 150; i++) {
                self->cardLeft[i] = 0;
                self->cardLeft[i] = profile->cards[i];
            }
            for (s32 i = 0; i < 25; i++) {
                self->isCardOwned[player][i] = 1;
            }
            self->isCardMissing[player] = 0;
            for (s32 i = 0; i < self->recipes[player][self->cursor[player]]->values[26]; i++) {
                void *thumb = operator_new(0x30, 1);
                if (thumb != NULL) {
                    thumb = CCardThumb_ctor(thumb);
                }
                self->thumbs[player][i] = thumb;
                CCardThumb_SetCard(thumb, self->recipes[player][self->cursor[player]]->values[i + 1]);
                CCardThumb_SetSize(self->thumbs[player][i], 0);
                s32 card = self->recipes[player][self->cursor[player]]->values[i + 1];
                self->cardLeft[card]--;
                /* more copies than the player has: mark the card as missing */
                if (self->cardLeft[card] < 0 && self->storyDeck[player] != self->cursor[player]) {
                    self->isCardOwned[player][i] = 0;
                    self->isCardMissing[player] = 1;
                }
            }
        }
    }
    return 1;
}
}
#pragma cplusplus reset
#pragma pop
