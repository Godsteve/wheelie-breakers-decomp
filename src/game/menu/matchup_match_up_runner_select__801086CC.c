/* game/menu/matchup_match_up_runner_select__801086CC.c: CMatchUpRunnerSelect_WaitLoad. Belongs to game/menu/matchup_match_up_runner_select.c, kept apart because its declarations differ from its neighbours'. */
/* 801086CC size 0x778 proven: C2300 screen, Duel Runner names 17.1.x */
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
extern const char lbl_803B1730[4]; /* "ptr" */

typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1730);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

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

/* the constants of this file, strings first */
typedef struct RunnerSelectConst {
    char modelNames[0xA0];
    NameTable18 posNames;       /* 0x0A0 */
    NameTable18 models;         /* 0x0E8 */
    u8 unk130[0x10];
    TextIds texts;              /* 0x140 */
    ModelRows rows;             /* 0x248 */
    u8 unk288[0x40];
    NameTable4 characterPanes;  /* 0x2C8 */
    u8 unk2D8[0x90];
    NameTable4 readyPanes;      /* 0x368 */
} RunnerSelectConst;

extern const RunnerSelectConst lbl_8025B690;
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
void *CRidePreview_ctor(void *self);
void CRidePreview_Load(void *self);
void CRidePreview_SetViewCount(void *self, s32 count);
void CRidePreview_SetBike(void *self, s32 player, s16 character, s16 suit);
s32 GameData_GetPlayerCount(void *self);

typedef struct NamePair {
    const char *names[2];
} NamePair;

typedef struct AnimTypes {
    s32 types[2];
} AnimTypes;

typedef struct PlayerProfile {
    u8 unk0[0x20];
    char name[0x28];            /* 0x20 */
    u32 ownedBikes;         /* 0x48 one bit for each bike */
    u8 unk4C[0x356];
    s16 suit;                   /* 0x3A2 */
} PlayerProfile;

extern const char lbl_8025BA08[];
extern const NamePair lbl_803B4ED8;
extern const AnimTypes lbl_803B4EE0;
typedef struct NameSingle {
    const char *names[1];
} NameSingle;

typedef struct TypeSingle {
    s32 types[1];
} TypeSingle;

extern const NameSingle lbl_803B4EE8;
extern const TypeSingle lbl_803B4EEC;
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 pad);

/* names of the models in the file; the short ones stand in the tables themselves */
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

/* owner of the model file: frees it at the end of the function */
typedef struct ResourceHolder {
    void *resource;
} ResourceHolder;

typedef struct ModelHolder {
    void *model;
} ModelHolder;

static inline void *Resource_New(void *file) {
    void *resource = operator_new(4, 1);

    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    return resource;
}

/* Waits for the menu files, fonts and texts, then builds the Duel Runner choice of the match-up menus: pictures
 * for up to four players, the list of runners each player owns, texts and the 3D preview. Returns 0 while
 * loading, 1 when the screen is ready. */
s32 CMatchUpRunnerSelect_WaitLoad(RunnerSelect *self) {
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
    ModelHolder models;
    /* open the menu file; it is only needed while building */
    holder.resource = Resource_New(MenuData_GetFile(gMenuData, 0));
    models.model = operator_new(0x34, 1);
    if (models.model != NULL) {
        models.model = Model_ctorResByName(models.model, holder.resource, lbl_8025BA08);
    }
    ResNode node = NULL;
    /* 18 places with text panes from the layout model */
    self->textPanes = (CTextPaneSet *)__construct_new_array(operator_new_array(18 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor,
                                                           CTextPaneSet_dtor, sizeof(CTextPaneSet), 18);
    memset(self->textPanes, 0, 18 * sizeof(CTextPaneSet));

    NameTable18 posNames = s_posNames;
    for (s32 i = 0; i < 18; i++) {
        char name[0x20];

        memset(name, 0, sizeof(name));
        memcpy(name, posNames.names[i], sizeof(name));
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, holder.resource, lbl_8025BA08);
        }
        self->models2[i] = model;
        if (Model_FindNode(model, name, &node)) {
            ResNode_GetTranslate(&node, &self->pos[i]);
            if (self->isWide) {
                /* move towards the middle of the screen (x = 320) */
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

    /* 18 pictures; 0-3 get the cursor animations, 4-7 show the controller number */
    NameTable18 modelNames = s_models;
    NamePair cursorNames = lbl_803B4ED8;
    AnimTypes cursorTypes = lbl_803B4EE0;
    NameSingle arrowNames = lbl_803B4EE8;
    TypeSingle arrowTypes = lbl_803B4EEC;
    for (s32 i = 0; i < 18; i++) {
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, holder.resource, modelNames.names[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(model);
    }
    for (s32 i = 0; i < 4; i++) {
        for (s32 k = 0; k < 2; k++) {
            s32 index = k + i * 2;
            void *anm = operator_new(0x28, 1);
            if (anm != NULL) {
                /* two animations per player, one for each direction of the cursor */
                anm = Anm_ctorName(anm, holder.resource, self->models[i], cursorTypes.types[k], cursorNames.names[k], 1);
            }
            self->cursorAnims[index] = anm;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        void *anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, holder.resource, self->models[i + 4], arrowTypes.types[0], arrowNames.names[0], 0);
        }
        self->arrowAnims[i] = anm;
        /* the animation stands still; its frame is the number of the controller this player uses */
        Anm_SetFrame(self->arrowAnims[i], (f32)GameData_GetPlayerPad(gGameData, i));
        Model_SetAnim(self->models[i + 4], Anm_GetObj(self->arrowAnims[i]));
        Anm_SetRate(self->arrowAnims[i], 0.0f);
    }
    /* button help */
    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->guide = guide;
    CButtonGuide_SetPos(guide, &self->pos[9]);
    CButtonGuide_SetWide(self->guide, g_graphics->isWide);
    self->playerCount = GameData_GetPlayerCount(gGameData);

    /* texts: 0-14 are the names of runners 1-15, 15 is the title, 21 the "ready" text */
    TextIds texts = s_texts;
    for (s32 i = 0; i < 22; i++) {
        self->texts[i] = TextData_GetText(gTextData, texts.ids[i][0], texts.ids[i][1], texts.ids[i][2]);
    }
    for (s32 i = 0; i < self->playerCount; i++) {
        /* list of the owned runners (one bit each); runner 0 carries the name of the player */
        PlayerProfile *profile = GameData_GetPlayerProfile(gGameData, GameData_GetPlayerPad(gGameData, i));

        self->suits[i] = profile->suit;
        self->bikeCount[i] = 0;
        for (s32 k = 0; k < 16; k++) {
            if (profile->ownedBikes & (1 << k)) {
                self->bikes[i][self->bikeCount[i]] = k;
                if (k == 0) {
                    self->names[i][self->bikeCount[i]] = profile->name;
                } else {
                    self->names[i][self->bikeCount[i]] =
                        TextData_GetText(gTextData, texts.ids[k - 1][0], texts.ids[k - 1][1], texts.ids[k - 1][2]);
                }
                self->bikeCount[i]++;
            }
        }
    }

    /* 3D preview with four views */
    void *preview = operator_new(0x244, 0);
    if (preview != NULL) {
        preview = CRidePreview_ctor(preview);
    }
    self->preview = preview;
    CRidePreview_Load(preview);
    CRidePreview_SetViewCount(self->preview, 4);
    if (holder.resource != NULL) {
        G3dResource_dtor(holder.resource, 1);
    }
    if (models.model != NULL) {
        Model_dtor(models.model, 1);
    }
    /* start values: nobody is ready */
    memset(self->cursor, 0, 4 * sizeof(s32));
    self->readyCount = 0;
    self->unk200 = 0;
    self->isReady[0] = 0;
    self->isReady[1] = 0;
    self->isReady[2] = 0;
    self->isReady[3] = 0;
    MenuData_SetTitle(gMenuData, self->texts[15]);
    MenuData_SetHelpText(gMenuData, NULL);
    MenuData_SetHelpVisible(gMenuData, 0);
    for (s32 i = 0; i < self->playerCount; i++) {
        if (i < self->playerCount) {
            /* show the first runner of each player; the else part can never run, because the loop has the same limit */
            CRidePreview_SetBike(self->preview, i, self->bikes[i][self->cursor[i]], self->suits[i]);
        } else {
            CRidePreview_SetBike(self->preview, i, -1, 0);
        }
    }
    return 1;
}
}
#pragma cplusplus reset
