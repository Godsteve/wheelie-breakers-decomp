/* game/menu/matchup_match_up_runner_select__801093B8.c: CMatchUpRunnerSelect_Draw. Belongs to game/menu/matchup_match_up_runner_select.c, kept apart because its declarations differ from its neighbours'. */
/* 801093B8 size 0x370 proven: panels per player and preview */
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

typedef struct RunnerSelect {
    u8 unk0[8];
    CTextPaneSet *textPanes;    /* 0x08 */
    const char *texts[22];      /* 0x0C 15 title, 21 "ready" */
    u8 unk64[4];
    const char *names[4][16];   /* 0x68 names of the bikes below */
    s16 bikes[4][16];      /* 0x168 bikes each player can take */
    s32 bikeCount[4];      /* 0x1E8 */
    u8 unk1F8[8];
    s32 unk200;
    s32 cursor[6];              /* 0x204 */
    void *models[18];           /* 0x21C */
    void *models2[18];          /* 0x264 */
    void *cursorAnims[8];       /* 0x2AC next and previous of each player */
    void *arrowAnims[4];        /* 0x2CC */
    Vec3f pos[18];              /* 0x2DC */
    u8 isDecided;               /* 0x3B4 */
    u8 unk3B5[7];
    s32 playerCount;            /* 0x3BC */
    s32 readyCount;             /* 0x3C0 */
    u8 isReady[4];              /* 0x3C4 */
    u8 isAltColour[4];          /* 0x3C8 A was pressed with Z and C held */
    void *preview;              /* 0x3CC */
    s16 suits[4];               /* 0x3D0 */
    CButtonGuide *guide;        /* 0x3D8 */
    u8 isWide;                  /* 0x3DC */
    f32 widthScale;             /* 0x3E0 */
} RunnerSelect;

typedef struct NameTable4 {
    const char *names[4];
} NameTable4;

typedef struct NameTable18 {
    const char *names[18];
} NameTable18;

typedef struct ModelRows {
    s32 rows[4][4];             /* models of each player: panel, free, ready, arrow */
} ModelRows;

typedef struct TextIds {
    s32 ids[22][3];             /* file, group, number */
} TextIds;

/* the first tables are used by WaitLoad; names of the models in the file; the short ones stand in the tables themselves */
static char s_modelNames[13][12] = {
    "Model240", "Model250", "Model260", "Model270", "Model243", "Model253",
    "Model263", "Model273", "Model229", "Model2445", "Model2545", "Model2645",
    "Model2745",
};
static NameTable18 s_posNames = {{
    s_modelNames[0], s_modelNames[1], s_modelNames[2], s_modelNames[3], s_modelNames[4], s_modelNames[5],
    s_modelNames[6], s_modelNames[7], s_modelNames[8], "BtnHelp", s_modelNames[9], s_modelNames[10],
    s_modelNames[11], s_modelNames[12], s_modelNames[0], s_modelNames[1], s_modelNames[2], s_modelNames[3],
}};
static NameTable18 s_models = {{
    "C_m35", "C_m35", "C_m35", "C_m35", "C_m36", "C_m37",
    "C_m38", "C_m39", "C_4L", "Btn3A", "C_m04", "C_m04",
    "C_m04", "C_m04", "e_m14", "e_m14", "e_m14", "e_m14",
}};
static char s_arrowAnim[16] = "c_m36_01";
static TextIds s_texts = {{
    {17, 1, 115}, {17, 1, 116}, {17, 1, 118}, {17, 1, 117},
    {17, 1, 121}, {17, 1, 122}, {17, 1, 123}, {17, 1, 124},
    {17, 1, 119}, {17, 1, 120}, {17, 0, 1490}, {17, 1, 126},
    {17, 1, 127}, {17, 1, 128}, {17, 1, 129}, {15, 0, 1290},
    {15, 0, 1295}, {15, 0, 1277}, {15, 0, 1278}, {15, 0, 1279},
    {15, 0, 1280}, {15, 0, 1694},
}};

static ModelRows s_rows = {{{0, 4, 10, 14}, {1, 5, 11, 15}, {2, 6, 12, 16}, {3, 7, 13, 17}}};
static char s_characterPane1[16] = "font_18_C_a_1";
static char s_characterPane2[16] = "font_18_C_a_2";
static char s_characterPane3[12] = "font_18_C_a";
static char s_characterPane4[20] = "font_18_C_a_3";
static NameTable4 s_characterPanes = {{s_characterPane1, s_characterPane2, s_characterPane3, s_characterPane4}};
static char s_selectedPane1[16] = "font_18_L_a_1";
static char s_selectedPane2[16] = "font_18_L_a_4";
static char s_selectedPane3[16] = "font_18_L_a_2";
static char s_selectedPane4[16] = "font_18_L_a_5";
static NameTable4 s_selectedPanes = {{s_selectedPane1, s_selectedPane2, s_selectedPane3, s_selectedPane4}};
static char s_readyPane1[16] = "font_18_C_a1";
static char s_readyPane2[16] = "font_18_C_a2";
static char s_readyPane3[16] = "font_18_C_a3";
static char s_readyPane4[16] = "font_18_C_a4";
static NameTable4 s_readyPanes = {{s_readyPane1, s_readyPane2, s_readyPane3, s_readyPane4}};

extern void *g_sceneManager;
extern void *gMenuData;
void *SceneManager_GetLayer(void *self, s32 layer);
void MenuData_Draw(void *self);
void Mtx34_ctor(Mtx34 *self);
void dtor_8001DA74(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, void *pass);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);
void CRidePreview_Draw(void *self);

static inline void ScaleWidth(Mtx34 *mtx, f32 width) {
    Vec3f scale;

    scale.x = width;
    scale.y = 1.0f;
    scale.z = 1.0f;
    Mtx34_Scale(mtx, &scale);
}

/* Draws the Duel Runner choice: common background, the pictures of each player, names of the runners, "ready"
 * texts, the 3D preview and the button help. */
void CMatchUpRunnerSelect_Draw(RunnerSelect *self) {
    MenuData_Draw(gMenuData);
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Mtx34_ctor(&mtx);
    /* four picture numbers for each player */
    ModelRows rows = s_rows;

    Mtx34_SetTrans(&mtx, &self->pos[8]);
    ScaleWidth(&mtx, self->widthScale);
    Model_DrawMtx(self->models[8], layer, &mtx, 0);
    for (s32 i = 0; i < self->playerCount; i++) {
        for (s32 k = 0; k < 4; k++) {
            Mtx34_SetTrans(&mtx, &self->pos[rows.rows[i][k]]);
            ScaleWidth(&mtx, self->widthScale);
            /* pictures 0 and 3 are shown while choosing, 2 when ready, 1 always */
            if (k == 0) {
                if (!self->isReady[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else if (k == 2) {
                if (self->isReady[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else if (k == 3) {
                if (!self->isReady[i]) {
                    Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
                }
            } else {
                Model_DrawMtx(self->models[rows.rows[i][k]], layer, &mtx, 0);
            }
        }
    }

    /* name of the runner at the cursor and the text for "ready" */
    NameTable4 characterPanes = s_characterPanes;
    NameTable4 readyPanes = s_readyPanes;
    for (s32 i = 0; i < self->playerCount; i++) {
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[i], characterPanes.names[i]), self->names[i][self->cursor[i]], 0, -1);
        if (self->isReady[i]) {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[i + 10], readyPanes.names[i]), self->texts[21], 0, -1);
        }
    }
    CRidePreview_Draw(self->preview);
    CButtonGuide_Draw(self->guide);
    dtor_8001DA74(&mtx, -1);
}
}
#pragma cplusplus reset
