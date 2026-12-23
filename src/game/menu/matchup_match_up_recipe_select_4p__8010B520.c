/* game/menu/matchup_match_up_recipe_select_4p__8010B520.c: CMatchUpRecipeSelect4P_Draw. Belongs to game/menu/matchup_match_up_recipe_select_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010B520 size 0x558 proven: four player panels */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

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

extern const s32 sRecipeListTopLimits[4];  /* first card of each page */
extern void *g_sceneManager;
extern void *gMenuData;
void *SceneManager_GetLayer(void *self, s32 layer);
void MenuData_Draw(void *self);
void Mtx34_ctor(Mtx34 *self);
void dtor_8001DA74(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, void *pass);
void CCardThumb_SetPos(void *self, const Vec3f *pos);
void CCardThumb_Draw(void *self);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);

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
static PlayerValues s_playerModels[4] = {
    {{3, 7, 11, 15}},
    {{3, 7, 11, 15}},
    {{1, 5, 9, 13}},
    {{1, 5, 9, 13}},
}; /* used by Exec */
static ModelRows s_rows = {{{0, 1, 2, 3, 18}, {4, 5, 6, 7, 19}, {8, 9, 10, 11, 20}, {12, 13, 14, 15, 21}}};
static PlayerValues s_firstCardPos = {{22, 32, 42, 52}};
static char s_waitPane1[16] = "font_18_C_a_6";
static char s_waitPane2[16] = "font_18_C_a_4";
static char s_waitPane3[16] = "font_18_C_a_2";
static char s_waitPane4[16] = "font_18_C_a";
static NameTable4 s_waitPanes = {{s_waitPane1, s_waitPane2, s_waitPane3, s_waitPane4}};
static struct {
    char pane1[12];
    char pane2[16];
    char pane3[16];
    char pane4[20];
} s_titlePaneNames = {"font_18_L_a", "font_18_L_a_1", "font_18_L_a_2", "font_18_L_a_3"};
static NameTable4 s_titlePanes = {{s_titlePaneNames.pane1, s_titlePaneNames.pane2, s_titlePaneNames.pane3, s_titlePaneNames.pane4}};
static PlayerValues s_waitPaneSets = {{2, 6, 10, 14}};
static char s_namePane3[16] = "font_18_C_a_1";
static char s_namePane4[16] = "font_18_C_a_3";
static NameTable4 s_namePanes = {{s_waitPane4, s_waitPane3, s_namePane3, s_namePane4}};
static PlayerValues s_namePaneSets = {{0, 4, 8, 12}};

static inline void ScaleWidth(Mtx34 *mtx, f32 width) {
    Vec3f scale;

    scale.x = width;
    scale.y = 1.0f;
    scale.z = 1.0f;
    Mtx34_Scale(mtx, &scale);
}

/* Draws the recipe choice for up to four players. Each player sees the name of the recipe and either a message
 * or the cards of the recipe, ten at a time. */
void CMatchUpRecipeSelect4P_Draw(RecipeSelect4P *self) {
    MenuData_Draw(gMenuData);
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Mtx34_ctor(&mtx);
    /* common background */
    Mtx34_SetTrans(&mtx, &self->pos[16]);
    ScaleWidth(&mtx, self->widthScale);
    Model_DrawMtx(self->models[16], layer, &mtx, 0);

    /* five picture numbers for each player */
    ModelRows rows = s_rows;
    for (s32 i = 0; i < self->playerCount; i++) {
        for (s32 k = 0; k < 5; k++) {
            Mtx34_SetTrans(&mtx, &self->pos[rows.rows[i][k]]);
            ScaleWidth(&mtx, self->widthScale);
            /* picture 1 while choosing, 2 while the card list is closed, 3 while it is open, the others always */
            if (k == 1) {
                if (!self->isReady[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else if (k == 2) {
                if (!self->isCardListOpen[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else if (k == 3) {
                if (self->isCardListOpen[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else {
                Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
            }
        }
    }

    PlayerValues firstCardPos = s_firstCardPos;
    for (s32 i = 0; i < self->playerCount; i++) {
        if (self->isCardListOpen[i]) {
            /* cards left from the current page on, at most 10 */
            s32 count = self->recipes[i][self->cursor[i]]->values[26] - sRecipeListTopLimits[self->page[i]];

            if (count > 10) {
                count = 10;
            }
            for (s32 k = 0; k < count; k++) {
                /* a missing card is drawn 2 units lower. The check uses the place on the page, not the number of the card, so pages 2 and 3 look at the wrong entries */
                if (self->isCardOwned[i][k]) {
                    CCardThumb_SetPos(self->thumbs[i][k + sRecipeListTopLimits[self->page[i]]], &self->pos[k + firstCardPos.values[i]]);
                    CCardThumb_Draw(self->thumbs[i][k + sRecipeListTopLimits[self->page[i]]]);
                } else {
                    Vec3f pos = self->pos[k + firstCardPos.values[i]];

                    pos.y -= 2.0f;
                    CCardThumb_SetPos(self->thumbs[i][k + sRecipeListTopLimits[self->page[i]]], &pos);
                    CCardThumb_Draw(self->thumbs[i][k + sRecipeListTopLimits[self->page[i]]]);
                }
            }
        }
    }

    /* message while the card list is closed: still choosing (text 6) or ready (text 7) */
    NameTable4 waitPanes = s_waitPanes;
    PlayerValues waitPaneSets = s_waitPaneSets;
    for (s32 i = 0; i < self->playerCount; i++) {
        if (!self->isCardListOpen[i]) {
            if (!self->isReady[i]) {
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[waitPaneSets.values[i]], waitPanes.names[i]), self->texts[6], 0, -1);
            } else {
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[waitPaneSets.values[i]], waitPanes.names[i]), self->texts[7], 0, -1);
            }
        }
    }

    /* name of the recipe (a recipe starts with its name) */
    NameTable4 namePanes = s_namePanes;
    PlayerValues namePaneSets = s_namePaneSets;
    for (s32 i = 0; i < self->playerCount; i++) {
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[namePaneSets.values[i]], namePanes.names[i]),
                           (const char *)self->recipes[i][self->cursor[i]], 0, -1);
    }
    CButtonGuide_Draw(self->guide);
    dtor_8001DA74(&mtx, -1);
}
}
#pragma cplusplus reset
