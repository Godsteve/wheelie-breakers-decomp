/* game/menu/matchup_match_up_recipe_select_2p__80107254.c: CMatchUpRecipeSelect2P_WaitLoad. Belongs to game/menu/matchup_match_up_recipe_select_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 80107254 size 0x9A4 proven: C3210/C3200 screen, texts 1P, 2P, Select Recipe */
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
extern const char lbl_803B1728[4]; /* "ptr" */

typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1728);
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

typedef struct RecipeSelect2P {
    u8 unk0[8];
    CTextPaneSet *textPanes;    /* 0x08 */
    const char *texts[6];       /* 0x0C two titles of the lists, screen title, help, "select", "wait" */
    u8 unk24[0xC];
    s32 unk30;
    s32 cursor[2];              /* 0x34 */
    u8 unk3C[8];
    void *models[10];           /* 0x44 */
    void *models2[32];          /* 0x6C */
    void *anims[16];            /* 0xEC pressed and released */
    void *thumbs[2][25];        /* 0x12C cards of the chosen recipe */
    Vec3f pos[32];              /* 0x1F4 models, then ten cards from 12 and ten from 22 */
    u8 unk374[8];
    s32 unk37C;
    u8 isDecided[2];            /* 0x380 */
    u8 isCardListOpen[2];       /* 0x382 */
    s32 page[2];                /* 0x384 */
    s32 ownCount[2];            /* 0x38C recipes made by the player */
    s32 storyDecks[2][25];      /* 0x394 number of each unlocked deck of the game */
    s32 recipeCount[2];         /* 0x45C */
    PlayerRecipe *recipes[2][25]; /* 0x464 */
    CButtonGuide *guide;        /* 0x52C */
    u8 isWide;                  /* 0x530 */
    f32 widthScale;             /* 0x534 */
} RecipeSelect2P;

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

typedef struct NameTable32 {
    const char *names[32];
} NameTable32;

typedef struct NameTable10 {
    const char *names[10];
} NameTable10;

typedef struct TextIds {
    s32 ids[6][3];              /* file, group, number */
} TextIds;

typedef struct NamePair {
    const char *names[2];
} NamePair;

typedef struct AnimTypes {
    s32 types[2];
} AnimTypes;

typedef struct PlayerProfile {
    u8 unk0[0x39C];
    u32 storyDeckFlags;         /* 0x39C one bit for each unlocked deck */
    u8 unk3A0[4];
    PlayerRecipe recipes[10];   /* 0x3A4 */
} PlayerProfile;

extern const char lbl_8025B650[]; /* "C3210", then "C3200" at 6, "main01_06" at 0xC, "main01_08" at 0x16 */
extern const NamePair lbl_803B4E00;
extern const NamePair lbl_803B4E18;
extern const NamePair lbl_803B4E30;
extern const AnimTypes lbl_803B4E38;
extern void *gMenuData;
extern void *gCardInfo;
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 pad);
PlayerRecipe *CardInfo_GetPlayerDeck(void *self, s32 index);
void *G3dResource_GetResTexByName(void *self, const char *name);
void Model_BindTexture(void *self, void **texture);
void *CCardThumb_ctor(void *self);
void CCardThumb_SetCard(void *self, u8 card);
void CCardThumb_SetSize(void *self, s32 size);

/* names of the models in the file; the short ones stand in the tables themselves */
static char s_modelNames[27][12] = {
    "Model320", "Model321", "Model330", "Model331", "Model229", "Model322",
    "Model332", "Model3231", "Model3232", "Model3233", "Model3234", "Model3235",
    "Model3236", "Model3237", "Model3238", "Model3239", "Model3240", "Model3331",
    "Model3332", "Model3333", "Model3334", "Model3335", "Model3336", "Model3337",
    "Model3338", "Model3339", "Model3340",
};
static NameTable32 s_posNames = {{
    s_modelNames[0], s_modelNames[0], s_modelNames[1], s_modelNames[1], s_modelNames[2], s_modelNames[2],
    s_modelNames[3], s_modelNames[3], s_modelNames[4], "BtnHelp", s_modelNames[5], s_modelNames[6],
    s_modelNames[7], s_modelNames[8], s_modelNames[9], s_modelNames[10], s_modelNames[11], s_modelNames[12],
    s_modelNames[13], s_modelNames[14], s_modelNames[15], s_modelNames[16], s_modelNames[17], s_modelNames[18],
    s_modelNames[19], s_modelNames[20], s_modelNames[21], s_modelNames[22], s_modelNames[23], s_modelNames[24],
    s_modelNames[25], s_modelNames[26],
}};
static NameTable10 s_models = {{
    "C_m04", "C_m05", "C_m01", "C_m09", "C_m04", "C_m05",
    "C_m01", "C_m09", "C_2L", "btn4D",
}};
static TextIds s_texts = {{
    {15, 0, 1277}, {15, 0, 1278}, {15, 0, 1306}, {15, 0, 1307},
    {15, 0, 1201}, {15, 0, 1694},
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

/* Waits for the menu files, fonts and texts, then builds the recipe select screen for two players: panels, card
 * pictures, lists of recipes and texts. Returns 0 while loading, 1 when the screen is ready. */
s32 CMatchUpRecipeSelect2P_WaitLoad(RecipeSelect2P *self) {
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

    ResourceHolder holder;
    holder.resource = Resource_New(MenuData_GetFile(gMenuData, 0));
    ResNode node = NULL;
    /* 32 places from two layout models */
    self->textPanes = (CTextPaneSet *)__construct_new_array(operator_new_array(32 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor,
                                                           CTextPaneSet_dtor, sizeof(CTextPaneSet), 32);
    memset(self->textPanes, 0, 32 * sizeof(CTextPaneSet));

    NameTable32 posNames = s_posNames;
    for (s32 i = 0; i < 32; i++) {
        char name[0x20];

        memset(name, 0, sizeof(name));
        memcpy(name, posNames.names[i], sizeof(name));
        /* these three places come from the second layout model */
        if (i != 8 && i != 2 && i != 6) {
            void *model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, holder.resource, lbl_8025B650);
            }
            self->models2[i] = model;
        } else {
            void *model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, holder.resource, lbl_8025B650 + 6);
            }
            self->models2[i] = model;
        }
        if (Model_FindNode(self->models2[i], name, &node)) {
            ResNode_GetTranslate(&node, &self->pos[i]);
            /* move towards the middle of the screen (x = 320); the later places are for the card pictures */
            if (self->isWide && i < 10) {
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

    /* pictures: 0-3 belong to player 1, 4-7 to player 2, 9 is the button help */
    NameTable10 modelNames = s_models;
    NamePair cursorNames = lbl_803B4E00;
    NamePair panelNames = lbl_803B4E18;
    NamePair arrowNames = lbl_803B4E30;
    AnimTypes types = lbl_803B4E38;
    for (s32 i = 0; i < 10; i++) {
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, holder.resource, modelNames.names[i]);
        }
        self->models[i] = model;
        if (i < 9) {
            void *texture = G3dResource_GetResTexByName(holder.resource, lbl_8025B650 + 0xC);

            Model_BindTexture(self->models[i], &texture);
        } else if (i == 9) {
            void *texture = G3dResource_GetResTexByName(holder.resource, lbl_8025B650 + 0xC);

            Model_BindTexture(self->models[i], &texture);
            texture = G3dResource_GetResTexByName(holder.resource, lbl_8025B650 + 0x16);
            Model_BindTexture(self->models[i], &texture);
        }
        Model_ClearOutlineIds(self->models[i]);
    }
    for (s32 i = 0; i < 8; i++) {
        for (s32 k = 0; k < 2; k++) {
            s32 index = k + i * 2;

            /* two animations for each of the first eight pictures; the names depend on the picture */
            if (i == 0 || i == 2 || i == 4 || i == 6) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], types.types[k], panelNames.names[k], 1);
                }
                self->anims[index] = anm;
            }
            if (i == 1 || i == 5) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], types.types[k], cursorNames.names[k], 1);
                }
                self->anims[index] = anm;
            }
            if (i == 3 || i == 7) {
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, holder.resource, self->models[i], types.types[k], arrowNames.names[k], 1);
                }
                self->anims[index] = anm;
            }
        }
    }
    /* button help */
    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 16, gMenuData);
    }
    self->guide = guide;
    CButtonGuide_SetPos(guide, &self->pos[9]);
    CButtonGuide_SetWide(self->guide, g_graphics->isWide);

    /* the list of each player: his own recipes, then the unlocked decks of the game */
    for (s32 player = 0; player < 2; player++) {
        PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, GameData_GetPlayerPad(gGameData, player));
        s32 number = 0;
        s32 count = 0;

        for (s32 i = 0; i < 10; i++) {
            /* own recipes; entry 26 is the number of cards, 0 means an empty place */
            if (profile->recipes[i].values[26] > 0) {
                self->recipes[player][count] = &profile->recipes[i];
                number++;
                count++;
            }
        }
        /* ids of the ready-made decks that are unlocked (one bit each), then the decks themselves */
        s32 first = number;
        self->ownCount[player] = number;
        for (s32 i = 0; i < 18; i++) {
            if (profile->storyDeckFlags & (1 << i)) {
                self->storyDecks[player][number - first] = i;
                number++;
            }
        }
        for (s32 i = 0; i < 18; i++) {
            if (profile->storyDeckFlags & (1 << i)) {
                self->recipes[player][count] = CardInfo_GetPlayerDeck(gCardInfo, i);
                count++;
            }
        }
        self->recipeCount[player] = count;
    }
    for (s32 player = 0; player < 2; player++) {
        /* small card pictures for the first recipe in each list */
        for (s32 i = 0; i < self->recipes[player][0]->values[26]; i++) {
            void *thumb = operator_new(0x30, 1);
            if (thumb != NULL) {
                thumb = CCardThumb_ctor(thumb);
            }
            self->thumbs[player][i] = thumb;
            CCardThumb_SetCard(thumb, self->recipes[player][0]->values[i + 1]);
            CCardThumb_SetSize(self->thumbs[player][i], 0);
        }
    }
    self->page[0] = 0;
    self->page[1] = 0;

    /* texts, start values and the title of the screen */
    TextIds texts = s_texts;
    for (s32 i = 0; i < 6; i++) {
        self->texts[i] = TextData_GetText(gTextData, texts.ids[i][0], texts.ids[i][1], texts.ids[i][2]);
    }
    if (holder.resource != NULL) {
        G3dResource_dtor(holder.resource, 1);
    }
    memset(self->cursor, 0, sizeof(self->cursor));
    self->unk37C = 0;
    self->unk30 = 0;
    self->isDecided[0] = 0;
    self->isCardListOpen[0] = 0;
    self->isDecided[1] = 0;
    self->isCardListOpen[1] = 0;
    MenuData_SetTitle(gMenuData, self->texts[2]);
    MenuData_SetHelpText(gMenuData, self->texts[3]);
    return 1;
}
}
#pragma cplusplus reset
