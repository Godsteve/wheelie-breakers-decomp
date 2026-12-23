/* game/menu/matchup_match_up_recipe_select_2p__80107D48.c: CMatchUpRecipeSelect2P_Draw. Belongs to game/menu/matchup_match_up_recipe_select_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 80107D48 size 0x410 proven: two player panels */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct DeckRecipe {
    u8 unk0[0x40];
    s16 values[29];             /* 0x40, number 26 is the card count */
} DeckRecipe;

typedef struct RecipeSelect2P {
    u8 unk0[8];
    CTextPaneSet *textPanes;    /* 0x08 */
    const char *titleText;      /* 0x0C */
    const char *guideText;      /* 0x10 */
    u8 unk14[8];
    const char *selectText;     /* 0x1C */
    const char *waitText;       /* 0x20 */
    u8 unk24[0x10];
    s32 cursor[2];              /* 0x34 */
    u8 unk3C[8];
    void *models[10];           /* 0x44 */
    u8 unk6C[0xC0];
    void *thumbs[2][25];        /* 0x12C cards of the chosen recipe */
    Vec3f pos[33];              /* 0x1F4 models, then ten cards from 12 and ten from 22 */
    u8 isDecided[2];            /* 0x380 */
    u8 isCardListOpen[2];       /* 0x382 */
    s32 page[2];                /* 0x384 */
    u8 unk38C[0xD8];
    DeckRecipe *recipes[2][25]; /* 0x464 */
    CButtonGuide *guide;        /* 0x52C */
    s32 unk530;
    f32 widthScale;             /* 0x534 */
} RecipeSelect2P;

typedef struct PaneNames3 {
    const char *names[3];
} PaneNames3;

typedef struct PaneNames2 {
    const char *names[2];
} PaneNames2;

extern const s32 lbl_80274DC0[4];         /* first card of each page */
extern const PaneNames3 lbl_8025B628;
extern const PaneNames2 lbl_803B4E50;
extern const PaneNames2 lbl_803B4E58;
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

static inline void ScaleWidth(Mtx34 *mtx, f32 width) {
    Vec3f scale;

    scale.x = width;
    scale.y = 1.0f;
    scale.z = 1.0f;
    Mtx34_Scale(mtx, &scale);
}

/* Draws the recipe select screen for two players. Each player sees either a message or the cards of the chosen
 * recipe, ten at a time. */
void CMatchUpRecipeSelect2P_Draw(RecipeSelect2P *self) {
    MenuData_Draw(gMenuData);
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Mtx34_ctor(&mtx);
    for (s32 i = 0; i < 10; i++) {
        Mtx34_SetTrans(&mtx, &self->pos[i]);
        ScaleWidth(&mtx, self->widthScale);
        /* pictures 3 and 7 are shown while the card list of player 1 or 2 is open, 2 and 6 while it is closed */
        if (i == 3) {
            if (self->isCardListOpen[0]) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
        } else if (i == 2) {
            if (!self->isCardListOpen[0]) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
        } else if (i == 7) {
            if (self->isCardListOpen[1]) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
        } else if (i == 6) {
            if (!self->isCardListOpen[1]) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
        } else if (i != 9) {
            Model_DrawMtx(self->models[i], layer, &mtx, 0);
        }
    }
    for (s32 player = 0; player < 2; player++) {
        if (self->isCardListOpen[player]) {
            /* cards left from the current page on, at most 10 */
            s32 count = self->recipes[player][self->cursor[player]]->values[26] - lbl_80274DC0[self->page[player]];

            if (count > 10) {
                count = 10;
            }
            for (s32 i = 0; i < count; i++) {
                /* places 12-21 are for player 1, 22-31 for player 2 */
                if (player == 0) {
                    CCardThumb_SetPos(self->thumbs[player][i + lbl_80274DC0[self->page[player]]], &self->pos[i + 12]);
                }
                if (player == 1) {
                    CCardThumb_SetPos(self->thumbs[player][i + lbl_80274DC0[self->page[player]]], &self->pos[i + 22]);
                }
                CCardThumb_Draw(self->thumbs[player][i + lbl_80274DC0[self->page[player]]]);
            }
        }
    }

    /* message while the card list is closed: still choosing, or waiting for the other player */
    PaneNames3 lists = lbl_8025B628;
    if (!self->isCardListOpen[0]) {
        if (!self->isDecided[0]) {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[2], lists.names[0]), self->selectText, 0, -1);
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[2], lists.names[0]), self->waitText, 0, -1);
        }
    }
    if (!self->isCardListOpen[1]) {
        if (!self->isDecided[1]) {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[6], lists.names[1]), self->selectText, 0, -1);
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[6], lists.names[1]), self->waitText, 0, -1);
        }
    }

    /* titles */
    PaneNames2 titles = lbl_803B4E50;
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[10], titles.names[0]), self->titleText, 0, -1);
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[11], titles.names[1]), self->guideText, 0, -1);

    /* names of the chosen recipes (a recipe starts with its name) */
    PaneNames2 recipes = lbl_803B4E58;
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[0], recipes.names[0]), (const char *)self->recipes[0][self->cursor[0]], 0, -1);
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[4], recipes.names[1]), (const char *)self->recipes[1][self->cursor[1]], 0, -1);
    CButtonGuide_Draw(self->guide);
    dtor_8001DA74(&mtx, -1);
}
}
#pragma cplusplus reset
