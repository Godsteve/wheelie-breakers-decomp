/* game/menu/matchup_match_up_recipe_select_4p__801097DC.c: CMatchUpRecipeSelect4P_WaitLoad. Belongs to game/menu/matchup_match_up_recipe_select_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 801097DC size 0x1084 proven: C3310/C3300 screen, texts 1P to 4P, Select Recipe */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ Vec3f scale;
    /* 0x2C */ Vec3f rotate;
    /* 0x38 */ Vec3f translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1738[4]; /* "ptr" */

typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1738);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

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

typedef struct NameTable62 {
    const char *names[62];
} NameTable62;

typedef struct NameTable22 {
    const char *names[22];
} NameTable22;

typedef struct NameTable6 {
    const char *names[6];
} NameTable6;

typedef struct NameTable4 {
    const char *names[4];
} NameTable4;

typedef struct AnimTypes6 {
    s32 types[6];
} AnimTypes6;

typedef struct AnimCounts {
    s32 counts[16];
} AnimCounts;

typedef struct TextIds {
    s32 ids[8][3];              /* file, group, number */
} TextIds;

typedef struct PlayerValues {
    s32 values[4];
} PlayerValues;

typedef struct ModelRows {
    s32 rows[4][5];             /* models of each player: panel, arrow, two forms of the list, name */
} ModelRows;

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;
} Graphics;

extern Graphics *g_graphics;
extern void *gGameData;
extern void *gFontMgr;
extern void *gTextData;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void *MenuData_GetFile(void *self, s32 index);
void MenuData_SetTitle(void *self, const char *text);
void MenuData_SetHelpText(void *self, const char *text);
void MenuData_SetHelpVisible(void *self, s32 visible);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
s32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *(*ctor)(CTextPaneSet *), void *(*dtor)(CTextPaneSet *, s32), u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_dtor(void *self, s32 mode);
void *Model_ctorResByName(void *self, void *resource, const char *name);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *name, ResNode *out);
void Model_ClearOutlineIds(void *self);
void Model_SetAnim(void *self, void *obj);
void *Anm_ctorName(void *self, void *resource, void *model, s32 type, const char *name, s32 loop);
void Anm_SetFrame(void *self, f32 frame);
void Anm_SetRate(void *self, f32 rate);
void *Anm_GetObj(void *self);
void *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);
s32 GameData_GetPlayerPad(void *self, s32 player);
typedef struct NamePair {
    const char *names[2];
} NamePair;

typedef struct AnimTypes {
    s32 types[2];
} AnimTypes;

typedef struct PlayerProfile {
    u8 unk0[0x102];
    s16 cards[150];             /* 0x102 how many the player has of each card */
    u8 unk22E[0x16E];
    u32 storyDeckFlags;         /* 0x39C one bit for each unlocked deck */
    u8 unk3A0[4];
    PlayerRecipe recipes[10];   /* 0x3A4 */
} PlayerProfile;

typedef struct NameSingle {
    const char *names[1];
} NameSingle;

typedef struct TypeSingle {
    s32 types[1];
} TypeSingle;

extern const char lbl_8025C088[]; /* "C3310", then "C3300" at 6 */
extern const NamePair lbl_803B4F88;
extern const NamePair lbl_803B4FA0;
extern const AnimTypes lbl_803B4FA8;
extern const NameSingle lbl_803B4FB0;
extern const TypeSingle lbl_803B4FB4;
extern void *gMenuData;
s32 GameData_GetPlayerCount(void *self);
u32 GameData_GetUnk5970(void *self, s32 player); /* the deck of the character the player chose, one bit */
PlayerRecipe *GameData_GetPlayerDeck(void *self, s32 pad);
void CMatchUpRecipeSelect4P_PlayPanelAnim(RecipeSelect4P *self, s32 anim, s32 player);
void CMatchUpRecipeSelect4P_PlayDecideAnim(RecipeSelect4P *self, s32 anim, s32 player);
extern void *gCardInfo;
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 pad);
PlayerRecipe *CardInfo_GetPlayerDeck(void *self, s32 index);
void *G3dResource_GetResTexByName(void *self, const char *name);
void Model_BindTexture(void *self, void **texture);
void *CCardThumb_ctor(void *self);
void CCardThumb_SetCard(void *self, u8 card);
void CCardThumb_SetSize(void *self, s32 size);

/* names of the models in the file; the short ones stand in the tables themselves */
static char s_modelNames[53][12] = {
    "Model340", "Model341", "Model350", "Model351", "Model360", "Model361",
    "Model370", "Model371", "Model229", "Model342", "Model352", "Model362",
    "Model372", "Model3431", "Model3432", "Model3433", "Model3434", "Model3435",
    "Model3436", "Model3437", "Model3438", "Model3439", "Model3440", "Model3531",
    "Model3532", "Model3533", "Model3534", "Model3535", "Model3536", "Model3537",
    "Model3538", "Model3539", "Model3540", "Model3631", "Model3632", "Model3633",
    "Model3634", "Model3635", "Model3636", "Model3637", "Model3638", "Model3639",
    "Model3640", "Model3731", "Model3732", "Model3733", "Model3734", "Model3735",
    "Model3736", "Model3737", "Model3738", "Model3739", "Model3740",
};
static NameTable62 s_posNames = {{
    s_modelNames[0], s_modelNames[0], s_modelNames[1], s_modelNames[1], s_modelNames[2], s_modelNames[2],
    s_modelNames[3], s_modelNames[3], s_modelNames[4], s_modelNames[4], s_modelNames[5], s_modelNames[5],
    s_modelNames[6], s_modelNames[6], s_modelNames[7], s_modelNames[7], s_modelNames[8], "BtnHelp",
    s_modelNames[9], s_modelNames[10], s_modelNames[11], s_modelNames[12], s_modelNames[13], s_modelNames[14],
    s_modelNames[15], s_modelNames[16], s_modelNames[17], s_modelNames[18], s_modelNames[19], s_modelNames[20],
    s_modelNames[21], s_modelNames[22], s_modelNames[23], s_modelNames[24], s_modelNames[25], s_modelNames[26],
    s_modelNames[27], s_modelNames[28], s_modelNames[29], s_modelNames[30], s_modelNames[31], s_modelNames[32],
    s_modelNames[33], s_modelNames[34], s_modelNames[35], s_modelNames[36], s_modelNames[37], s_modelNames[38],
    s_modelNames[39], s_modelNames[40], s_modelNames[41], s_modelNames[42], s_modelNames[43], s_modelNames[44],
    s_modelNames[45], s_modelNames[46], s_modelNames[47], s_modelNames[48], s_modelNames[49], s_modelNames[50],
    s_modelNames[51], s_modelNames[52],
}};
static NameTable22 s_models = {{
    "C_m04", "C_m05", "C_m04", "C_m10", "C_m04", "C_m05",
    "C_m04", "C_m10", "C_m04", "C_m05", "C_m04", "C_m10",
    "C_m04", "C_m05", "C_m04", "C_m10", "C_4L", "btn4D",
    "C_m36", "C_m37", "C_m38", "C_m39",
}};
static NameTable6 s_panelAnims = {{"m32_01", "m32_01", "m32_02", "m32_02", "m32_04", "m32_04"}};
static NameTable6 s_listAnims = {{"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"}};
static AnimTypes6 s_panelTypes = {{2, 0, 2, 0, 2, 0}};
static char s_arrowAnim[16] = "c_m36_01";
static AnimCounts s_animCounts = {{6, 2, 6, 2, 6, 2, 6, 2, 6, 2, 6, 2, 6, 2, 6, 2}};
static TextIds s_texts = {{
    {15, 0, 1277}, {15, 0, 1278}, {15, 0, 1279}, {15, 0, 1280},
    {15, 0, 1306}, {15, 0, 1307}, {15, 0, 1201}, {15, 0, 1694},
}};
/* owner of the model file: frees it at the end of the function */
typedef struct ResourceHolder {
    void *resource;
} ResourceHolder;

static inline void *Resource_New(void *file) {
    void *resource = operator_new(4, 1);

    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    return resource;
}

/* Waits for the menu files, fonts and texts, then builds the recipe select screen for up to four players:
 * pictures, animations, a list of recipes for each player and the card pictures. Returns 0 while loading, 1
 * when the screen is ready. */
s32 CMatchUpRecipeSelect4P_WaitLoad(RecipeSelect4P *self) {
    MenuData_Update(gMenuData);
    if (!MenuData_IsReady(gMenuData)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 1)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 2)) {
        return 0;
    }
    if (!TextData_IsReady(gTextData)) {
        return 0;
    }
    /* on a wide screen everything is made narrower by 3/4 */
    self->isWide = 0;
    self->widthScale = 1.0f;
    if (g_graphics->isWide) {
        self->isWide = 1;
        self->widthScale = 0.75f;
    }

    self->playerCount = GameData_GetPlayerCount(gGameData);

    ResourceHolder holder;
    /* open the menu file; it is only needed while building */
    holder.resource = Resource_New(MenuData_GetFile(gMenuData, 0));
    ResNode node = NULL;
    /* 62 places from two layout models */
    self->textPanes = (CTextPaneSet *)__construct_new_array(operator_new_array(62 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor,
                                                           CTextPaneSet_dtor, sizeof(CTextPaneSet), 62);
    memset(self->textPanes, 0, 62 * sizeof(CTextPaneSet));

    NameTable62 posNames = s_posNames;
    for (s32 i = 0; i < 62; i++) {
        char name[0x20];

        memset(name, 0, sizeof(name));
        memcpy(name, posNames.names[i], sizeof(name));
        /* the message picture of each player comes from the second layout model */
        if (i != 2 && i != 6 && i != 10 && i != 14) {
            void *model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, holder.resource, lbl_8025C088);
            }
            self->models2[i] = model;
        } else {
            void *model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, holder.resource, lbl_8025C088 + 6);
            }
            self->models2[i] = model;
        }
        if (Model_FindNode(self->models2[i], name, &node)) {
            ResNode_GetTranslate(&node, &self->pos[i]);
            /* move towards the middle of the screen (x = 320); places from 22 on are for card pictures */
            if (self->isWide && i < 22) {
                self->pos[i].x = self->widthScale * (self->pos[i].x - 320.0f) + 320.0f;
            }
        }
        CTextPaneSet_CreateFromNode(&self->textPanes[i], &node);
        if (self->isWide) {
            s32 count = self->textPanes[i].count;

            for (s32 k = 0; k < count; k++) {
                CTextPane *pane = CTextPaneSet_GetPane(&self->textPanes[i], k);

                /* text panes are moved and narrowed the same way */
                pane->pos.x = (pane->pos.x - 320.0f) * self->widthScale + 320.0f;
                pane->scale.x *= self->widthScale;
            }
        }
    }

    /* pictures: four for each player (0-15), then shared ones; 18-21 are the controller numbers */
    NameTable22 modelNames = s_models;
    NameTable6 panelNames = s_panelAnims;
    NameTable6 listNames = s_listAnims;
    NamePair cursorNames = lbl_803B4F88;
    NamePair arrowNames = lbl_803B4FA0;
    AnimTypes6 panelTypes = s_panelTypes;
    AnimTypes cursorTypes = lbl_803B4FA8;
    NameSingle padNames = lbl_803B4FB0;
    TypeSingle padTypes = lbl_803B4FB4;
    for (s32 i = 0; i < 22; i++) {
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, holder.resource, modelNames.names[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(model);
    }

    /* animations of the 16 player pictures, stored one after another */
    AnimCounts animCounts = s_animCounts;
    s32 number = 0;
    for (s32 i = 0; i < 16; i++) {
        for (s32 k = 0; k < animCounts.counts[i]; k++) {
            /* each group of pictures has its own set of animation names */
            if (i == 0 || i == 4 || i == 8 || i == 12) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], panelTypes.types[k], panelNames.names[k], 1);
                }
                self->anims[number] = anm;
            } else if (i == 2 || i == 6 || i == 10 || i == 14) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], panelTypes.types[k], listNames.names[k], 1);
                }
                self->anims[number] = anm;
            } else if (i == 1 || i == 5 || i == 9 || i == 13) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], cursorTypes.types[k], cursorNames.names[k], 1);
                }
                self->anims[number] = anm;
            } else if (i == 3 || i == 7 || i == 11 || i == 15) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], cursorTypes.types[k], arrowNames.names[k], 1);
                }
                self->anims[number] = anm;
            }
            number++;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        void *anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, holder.resource, self->models[i + 18], padTypes.types[0], padNames.names[0], 0);
        }
        self->arrowAnims[i] = anm;
        /* the frame is the number of the controller this player uses */
        Anm_SetFrame(self->arrowAnims[i], (f32)GameData_GetPlayerPad(gGameData, i));
        Model_SetAnim(self->models[i + 18], Anm_GetObj(self->arrowAnims[i]));
        Anm_SetRate(self->arrowAnims[i], 0.0f);
    }
    /* button help */
    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 16, gMenuData);
    }
    self->guide = guide;
    CButtonGuide_SetPos(guide, &self->pos[17]);
    CButtonGuide_SetWide(self->guide, g_graphics->isWide);
    memset(self->cursor, 0, 4 * sizeof(s32));

    /* the list of each player: the recipe in use, his own ones, then the unlocked decks of the game */
    for (s32 player = 0; player < self->playerCount; player++) {
        s32 pad = GameData_GetPlayerPad(gGameData, player);
        PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, pad);

        /* first entry: the recipe in use, which has no number (-1) */
        self->recipes[player][0] = GameData_GetPlayerDeck(gGameData, pad);
        self->ownRecipes[player][0] = -1;
        s32 i = 0;
        s32 ownCount;
        s32 count = 1;
        ownCount = 1;
        for (; i < 10; i++) {
            /* own recipes; entry 26 is the number of cards, 0 means an empty place */
            if (profile->recipes[i].values[26] > 0) {
                self->recipes[player][count] = &profile->recipes[i];
                self->ownRecipes[player][ownCount] = i;
                ownCount++;
                count++;
            }
        }
        /* ids of the ready-made decks: unlocked ones and those in the mask unk5970 of this player */
        s32 first = ownCount;
        self->ownCount[player] = ownCount;
        for (s32 i = 0; i < 18; i++) {
            u32 bit = 1 << i;

            if (profile->storyDeckFlags & bit) {
                self->storyDecks[player][ownCount - first] = i;
                ownCount++;
            } else if (bit & GameData_GetUnk5970(gGameData, player)) {
                self->storyDecks[player][ownCount - first] = i;
                ownCount++;
            }
        }
        for (s32 i = 0; i < 18; i++) {
            u32 bit = 1 << i;

            if (profile->storyDeckFlags & bit) {
                /* the decks themselves; a deck from the mask unk5970 is chosen at the start */
                self->recipes[player][count] = CardInfo_GetPlayerDeck(gCardInfo, i);
                if (bit & GameData_GetUnk5970(gGameData, player)) {
                    self->cursor[player] = count;
                    self->storyDeck[player] = count;
                }
                count++;
            } else if (bit & GameData_GetUnk5970(gGameData, player)) {
                self->recipes[player][count] = CardInfo_GetPlayerDeck(gCardInfo, i);
                self->cursor[player] = count;
                self->storyDeck[player] = count;
                count++;
            }
        }
        self->recipeCount[player] = count;
    }

    self->playerCount = GameData_GetPlayerCount(gGameData);
    for (s32 player = 0; player < self->playerCount; player++) {
        for (s32 i = 0; i < 30; i++) {
            /* find out which recipes the player can use */
            self->isUsable[player][i] = 0;
        }
    }
    for (s32 player = 0; player < self->playerCount; player++) {
        for (s32 k = 0; k < self->recipeCount[player]; k++) {
            self->isUsable[player][k] = 1;
            PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, GameData_GetPlayerPad(gGameData, player));
            for (s32 i = 0; i < 150; i++) {
                self->cardLeft[i] = 0;
                /* copy the number of owned cards (150 kinds) and take away the cards of the recipe */
                self->cardLeft[i] = profile->cards[i];
            }
            for (s32 i = 0; i < self->recipes[player][k]->values[26]; i++) {
                s32 card = self->recipes[player][k]->values[i + 1];

                self->cardLeft[card]--;
                /* not enough copies: the recipe cannot be chosen */
                if (self->cardLeft[card] < 0 && k != self->cursor[player]) {
                    self->isUsable[player][k] = 0;
                }
            }
        }
    }
    for (s32 player = 0; player < self->playerCount; player++) {
        PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, GameData_GetPlayerPad(gGameData, player));
        for (s32 i = 0; i < 150; i++) {
            self->cardLeft[i] = 0;
            self->cardLeft[i] = profile->cards[i];
        }
        for (s32 i = 0; i < 25; i++) {
            /* card pictures of the recipe at the cursor; none is marked as missing */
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
            self->cardLeft[self->recipes[player][self->cursor[player]]->values[i + 1]]--;
        }
        self->page[player] = 0;
    }

    /* texts, start animations and the title of the screen */
    TextIds texts = s_texts;
    for (s32 i = 0; i < 8; i++) {
        self->texts[i] = TextData_GetText(gTextData, texts.ids[i][0], texts.ids[i][1], texts.ids[i][2]);
    }
    if (holder.resource != NULL) {
        G3dResource_dtor(holder.resource, 1);
    }
    self->readyCount = 0;
    self->unk34 = 0;
    for (s32 player = 0; player < self->playerCount; player++) {
        CMatchUpRecipeSelect4P_PlayPanelAnim(self, 0, player);
        CMatchUpRecipeSelect4P_PlayDecideAnim(self, 10, player);
        self->isReady[player] = 0;
        self->isCardListOpen[player] = 0;
    }
    MenuData_SetTitle(gMenuData, self->texts[4]);
    MenuData_SetHelpText(gMenuData, self->texts[5]);
    return 1;
}
}
#pragma cplusplus reset
