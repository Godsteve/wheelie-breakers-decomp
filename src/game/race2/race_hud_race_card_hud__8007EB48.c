/* game/race2/race_hud_race_card_hud__8007EB48.c: RaceCardHud_Load. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8007EB48 size 0x3458 proven: creates hand/set/notice card models and a01..a06 anims */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode;
typedef struct TextPane {
    VEC3 pos;                   /* 0x0 */
} TextPane;
typedef struct TextPaneSet {
    VEC3 pos;                   /* 0x0 */
    void *panes;                /* 0xC */
    u32 count;                  /* 0x10 */
} TextPaneSet;
typedef struct CardHud {
    void *handData[6];          /* 0x0 */
    void *setData[3];           /* 0x18 */
    void *noticeData[1];          /* 0x24 */
    void *data28[3];            /* 0x28 */
    void *data34[3];            /* 0x34 */
    void *data40[3];            /* 0x40 */
    void *data4C[6];            /* 0x4C */
    void *data64[3];            /* 0x64 */
    void *data70;               /* 0x70 */
    void *res;                  /* 0x74 */
    void *cardRes;              /* 0x78 the pictures of the cards */
    void *handModel[6];         /* 0x7C */
    void *setModel[3];          /* 0x94 */
    void *noticeModel[1];         /* 0xA0 */
    void *modelA4[3];           /* 0xA4 */
    void *modelB0[3];           /* 0xB0 */
    void *modelBC[3];           /* 0xBC */
    void *modelC8[6];           /* 0xC8 */
    void *modelE0[3];           /* 0xE0 */
    void *handOverlayModel[6];  /* 0xEC */
    void *model104[3];          /* 0x104 */
    void *model110;             /* 0x110 */
    void *model114;             /* 0x114 */
    void *handAnm[6][25];       /* 0x118 */
    void *setAnm[3][7];         /* 0x370 */
    void *noticeAnm[1][5];        /* 0x3C4 */
    void *anm3D8[3][2];         /* 0x3D8 */
    void *anm3F0[3][2];         /* 0x3F0 */
    void *anm408[3][1];           /* 0x408 */
    void *anm414[6][2];         /* 0x414 */
    void *anm444[3][2];         /* 0x444 */
    void *handBlend[6];         /* 0x45C */
    s32 layoutKind;             /* 0x474 0 1P, 1 2P, 2 3-4P */
    s32 visible;                /* 0x478 */
    s32 handState[6];           /* 0x47C */
    s32 setState[3];            /* 0x494 */
    s32 noticeState;            /* 0x4A0 */
    s32 handAnmIndex[6];        /* 0x4A4 */
    u8 unk4BC[0x6C];
    VEC3 handPos[6];            /* 0x528 */
    VEC3 handBasePos[6];        /* 0x570 */
    VEC3 setPos[3];             /* 0x5B8 */
    VEC3 noticePos[1];            /* 0x5DC */
    VEC3 scale;                 /* 0x5E8 */
    VEC3 handStep;              /* 0x5F4 a small part of the way between two cards */
    s32 textState;              /* 0x600 */
    s32 textCard;               /* 0x604 */
    s32 left;                   /* 0x608 */
    s32 right;                  /* 0x60C */
    u8 unk610[0x218];
    TextPaneSet *descriptionPanes; /* 0x828 */
    TextPaneSet *panes82C;      /* 0x82C */
    TextPaneSet *namePanes;     /* 0x830 */
} CardHud;
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 screenCount;            /* 0x73C */
} RaceFiles;
/* nw4r::g3d::ResNode: one node of a model file */
struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate;             /* 0x38 */
};
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern s32 lbl_803B1244;
extern void *g_sceneManager;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1240[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *data);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
void Model_SetAnim(void *self, void *anm);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *self, f32 rate);
void *Anm_GetObj(void *self);
void *AnmBlend_ctor(void *self, void *model, s32 count, s32 mode);
s32 AnmBlend_Add(void *self, void *anm);
void *AnmBlend_GetObj(void *self);
void *CTextPaneSet_ctor(void *self);
void CTextPaneSet_CreateFromNode(TextPaneSet *self, ResNode *node);
TextPane *CTextPaneSet_GetPane(TextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}

static inline void *Layout_New(void *file, s32 screen) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, file, screen);
    }
    return model;
}

static inline void *Layout_NewFor(RaceFiles *files, s32 file) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, RaceResource_GetRaceGuiFile(files, file), 0);
    }
    return model;
}

static inline void *GetHandAnm(CardHud *self, u32 index) { return self->handAnm[0][index]; }

static inline Vec3f GetScale(void) { return gRaceHudScale; }

/* Loads the cards of one player: the hand, the set cards, the notice card (a card that hit the player) and the places of
 * the texts. */
void RaceCardHud_Load(CardHud *self, RaceFiles *files, s32 screen) {
    const s32 handAnmKinds[25] = {0, 2, 0, 2, 0, 0, 4, 0, 2, 2, 2, 2, 2, 0, 2, 0, 2, 0, 2, 0, 2, 4, 4, 4, 4};
    const s32 setAnmKinds[7] = {0, 2, 0, 2, 0, 2, 4};
    const s32 noticeAnmKinds[5] = {0, 2, 0, 2, 4};
    const s32 kinds3D8[2] = {2, 4};
    const s32 kinds3F0[2] = {2, 4};
    const s32 kinds408[1] = {2};
    const s32 kinds414[2] = {0, 2};
    const char handAnmNames[2][25][0x10] = {
        {"a01_01", "a01_01", "a01_02", "a01_02", "a01_03", "a01_04", "a01_05", "a01_13", "a01_13", "a01_08", "a01_09", "a01_10", "a01_11", "a01_12", "a01_12", "a01_16", "a01_16", "a01_17", "a01_17", "a01_18", "a01_18", "a01_19", "a01_20", "a01_21", "a01_22"},
        {"", "a01_06", "", "a01_07", "a01s_03", "a01s_04", "a01_05", "", "", "a01_08", "a01_09", "a01_10", "a01_11", "", "", "", "", "", "", "", "", "", "", "", ""},
    };
    const char setAnmNames[2][7][0x10] = {
        {"a01_02", "a01_02", "a01_06", "a01_06", "a01_07", "a01_07", "a01_05"},
        {"", "", "", "a01_14", "", "a01_15", "a01_05"},
    };
    const char noticeAnmNames[2][5][0x10] = {
        {"a01_14", "a01_14", "a01_15", "a01_15", "a01_05"},
        {"a01s_14", "a01_14", "a01s_15", "a01_15", "a01_05"},
    };
    const char names3D8[2][2][0x10] = {
        {"a02_01", "a02_01"},
        {"a02_01", "a02_01"},
    };
    const char names3F0[2][2][0x10] = {
        {"a03_01", "a03_01"},
        {"a03_01", "a03_01"},
    };
    const char names408[2][1][0x10] = {
        {"a05_01"},
        {"a05_01"},
    };
    const char names414[2][2][0x10] = {
        {"a06_01", "a06_01"},
        {"a06s_01", "a06_01"},
    };
    const char handNodeNames[6][0x10] = {"Model6", "Model5", "Model4", "Model3", "Model2", "Model1"};
    const char setNodeNames[3][0x10] = {"Model7", "Model8", "Model9"};
    const char noticeNodeNames[1][0x10] = {"Model10"};
    /* which side of the picture a card moves to on a wide screen: [screen][layout][card] */
    const s32 handSide[4][3][6] = {
        {{1, 1, 1, 1, 1, 1}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}},
        {{1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1}},
        {{1, 1, 1, 1, 1, 1}, {0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}},
        {{1, 1, 1, 1, 1, 1}, {0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1}},
    };
    const s32 setSide[4][3][3] = {
        {{-1, -1, -1}, {-1, -1, -1}, {-1, -1, -1}},
        {{-1, -1, -1}, {0, 0, 0}, {0, 0, 0}},
        {{-1, -1, -1}, {-1, -1, -1}, {-1, -1, -1}},
        {{-1, -1, -1}, {0, 0, 0}, {0, 0, 0}},
    };
    void *file;
    u32 size;
    void *res;
    void *model;
    void *anm;
    s32 i;

    if (files->screenCount <= 1) {
        self->layoutKind = 0;
    } else if (files->screenCount <= 2) {
        self->layoutKind = 1;
    } else {
        self->layoutKind = 2;
    }
    const s32 nameSet[3] = {0, 1, 1};

    file = RaceResource_GetRaceGuiFile(files, 0x17);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    file = RaceResource_GetRaceGuiFile(files, 0xF);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->cardRes = res;

    if (self->layoutKind == 0) {
        file = RaceResource_GetRaceGuiFile(files, 5);
        size = RaceResource_GetRaceGuiFileSize(files, 5);
    } else {
        file = RaceResource_GetRaceGuiFile(files, 0x10);
        size = RaceResource_GetRaceGuiFileSize(files, 0x10);
    }
    for (i = 0; i < 6; i++) {
        self->handData[i] = operator_new_array(size, 1);
        memcpy(self->handData[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->handData[i], 0);
        }
        self->handModel[i] = model;
        Model_BindAllTextures(self->handModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->handModel[i]);
    }
    for (i = 0; i < 3; i++) {
        self->setData[i] = operator_new_array(size, 1);
        memcpy(self->setData[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->setData[i], 0);
        }
        self->setModel[i] = model;
        Model_BindAllTextures(self->setModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->setModel[i]);
    }
    for (i = 0; i < 1; i++) {
        self->noticeData[i] = operator_new_array(size, 1);
        memcpy(self->noticeData[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->noticeData[i], 0);
        }
        self->noticeModel[i] = model;
        Model_BindAllTextures(self->noticeModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->noticeModel[i]);
    }

    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 25; j++) {
            if (handAnmNames[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 25;
                s32 loop = 1;

                if (j == 6 || j == 21 || j == 22 || j == 23 || j == 24) {
                    loop = 0;
                }
                if (j == 6) {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->cardRes, self->handModel[i], handAnmKinds[j], handAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->handAnm[0][index] = anm;
                } else {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, self->handModel[i], handAnmKinds[j], handAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->handAnm[0][index] = anm;
                }
                if (j == 6 || j == 21 || j == 22 || j == 23 || j == 24) {
                    Anm_SetRate(self->handAnm[0][index], 0.0f);
                }
            }
        }
        void *blend = operator_new(0x24, 1);
        if (blend != NULL) {
            blend = AnmBlend_ctor(blend, self->handModel[i], 4, 5);
        }
        self->handBlend[i] = blend;
        AnmBlend_Add(self->handBlend[i], Anm_GetObj(GetHandAnm(self, 6 + i * 25)));
        if (GetHandAnm(self, 21 + i * 25) != NULL) {
            AnmBlend_Add(self->handBlend[i], Anm_GetObj(GetHandAnm(self, 21 + i * 25)));
            AnmBlend_Add(self->handBlend[i], Anm_GetObj(GetHandAnm(self, 22 + i * 25)));
            AnmBlend_Add(self->handBlend[i], Anm_GetObj(GetHandAnm(self, 23 + i * 25)));
            AnmBlend_Add(self->handBlend[i], Anm_GetObj(GetHandAnm(self, 24 + i * 25)));
        }
        Model_SetAnim(self->handModel[i], AnmBlend_GetObj(self->handBlend[i]));
    }
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 7; j++) {
            if (setAnmNames[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 7;
                s32 loop = 1;

                if (j == 6) {
                    loop = 0;
                }
                if (j == 6) {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->cardRes, self->setModel[i], setAnmKinds[j], setAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->setAnm[0][index] = anm;
                } else {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, self->setModel[i], setAnmKinds[j], setAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->setAnm[0][index] = anm;
                }
                if (j == 6) {
                    Anm_SetRate(self->setAnm[0][index], 0.0f);
                }
            }
        }
    }
    for (s32 i = 0; i < 1; i++) {
        for (s32 j = 0; j < 5; j++) {
            if (noticeAnmNames[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 5;
                s32 loop = 1;

                if (j == 4) {
                    loop = 0;
                }
                if (j == 4) {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->cardRes, self->noticeModel[i], noticeAnmKinds[j], noticeAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->noticeAnm[0][index] = anm;
                } else {
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, self->noticeModel[i], noticeAnmKinds[j], noticeAnmNames[nameSet[self->layoutKind]][j], loop);
                    }
                    self->noticeAnm[0][index] = anm;
                }
                if (j == 4) {
                    Anm_SetRate(self->noticeAnm[0][index], 0.0f);
                }
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x11);
    size = RaceResource_GetRaceGuiFileSize(files, 0x11);
    for (s32 i = 0; i < 3; i++) {
        self->data28[i] = operator_new_array(size, 1);
        memcpy(self->data28[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->data28[i], 0);
        }
        self->modelA4[i] = model;
        Model_BindAllTextures(self->modelA4[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->modelA4[i]);
    }
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (names3D8[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 2;
                s32 loop = 1;

                if (j == 1) {
                    loop = 0;
                }
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->modelA4[i], kinds3D8[j], names3D8[nameSet[self->layoutKind]][j], loop);
                }
                self->anm3D8[0][index] = anm;
                if (j == 1) {
                    Anm_SetRate(self->anm3D8[0][index], 0.0f);
                }
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x12);
    size = RaceResource_GetRaceGuiFileSize(files, 0x12);
    for (s32 i = 0; i < 3; i++) {
        self->data34[i] = operator_new_array(size, 1);
        memcpy(self->data34[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->data34[i], 0);
        }
        self->modelB0[i] = model;
        Model_BindAllTextures(self->modelB0[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->modelB0[i]);
    }
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (names3F0[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 2;
                s32 loop = 1;

                if (j == 1) {
                    loop = 0;
                }
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->modelB0[i], kinds3F0[j], names3F0[nameSet[self->layoutKind]][j], loop);
                }
                self->anm3F0[0][index] = anm;
                if (j == 1) {
                    Anm_SetRate(self->anm3F0[0][index], 0.0f);
                }
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x14);
    size = RaceResource_GetRaceGuiFileSize(files, 0x14);
    for (s32 i = 0; i < 3; i++) {
        self->data40[i] = operator_new_array(size, 1);
        memcpy(self->data40[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->data40[i], 0);
        }
        self->modelBC[i] = model;
        Model_BindAllTextures(self->modelBC[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->modelBC[i]);
    }
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 1; j++) {
            if (names408[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i;

                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->modelBC[i], kinds408[j], names408[nameSet[self->layoutKind]][j], 1);
                }
                self->anm408[0][index] = anm;
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x15);
    size = RaceResource_GetRaceGuiFileSize(files, 0x15);
    for (s32 i = 0; i < 6; i++) {
        self->data4C[i] = operator_new_array(size, 1);
        memcpy(self->data4C[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->data4C[i], 0);
        }
        self->modelC8[i] = model;
        Model_BindAllTextures(self->modelC8[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->modelC8[i]);
    }
    for (s32 i = 0; i < 3; i++) {
        self->data64[i] = operator_new_array(size, 1);
        memcpy(self->data64[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->data64[i], 0);
        }
        self->modelE0[i] = model;
        Model_BindAllTextures(self->modelE0[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->modelE0[i]);
    }
    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (names414[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 2;

                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->modelC8[i], kinds414[j], names414[nameSet[self->layoutKind]][j], 1);
                }
                self->anm414[0][index] = anm;
            }
        }
    }
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (names414[nameSet[self->layoutKind]][j][0] != '\0') {
                s32 index = j + i * 2;

                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->modelE0[i], kinds414[j], names414[nameSet[self->layoutKind]][j], 1);
                }
                self->anm444[0][index] = anm;
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x15);
    for (s32 i = 0; i < 6; i++) {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->handOverlayModel[i] = model;
        Model_BindAllTextures(self->handOverlayModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->handOverlayModel[i]);
    }
    file = RaceResource_GetRaceGuiFile(files, 0x16);
    for (s32 i = 0; i < 3; i++) {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->model104[i] = model;
        Model_BindAllTextures(self->model104[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->model104[i]);
    }
    file = RaceResource_GetRaceGuiFile(files, 0xA);
    size = RaceResource_GetRaceGuiFileSize(files, 0xA);
    self->data70 = operator_new_array(size, 1);
    memcpy(self->data70, file, size);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->data70, 0);
    }
    self->model110 = model;
    Model_BindAllTextures(self->model110, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model110);
    file = RaceResource_GetRaceGuiFile(files, 0x46);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->model114 = model;
    Model_BindAllTextures(self->model114, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model114);

    self->scale = *(VEC3 *)&(const Vec3f &)GetScale();

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre;
    if (files->screenCount < 2) {
        centre = (x + width) / 2;
        self->left = x;
        self->right = x + width;
    } else {
        switch (screen) {
        case 1:
        case 3:
            centre = (x + width) * 3 / 4;
            self->left = (x + width) / 2;
            self->right = x + width;
            break;
        case 2:
        default:
            centre = (x + width) / 4;
            self->left = x;
            self->right = (x + width) / 2;
            break;
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x18);
    void *layout = Layout_New(file, screen);

    ResNode node = NULL;
    for (s32 i = 0; i < 6; i++) {
        if (Model_FindNode(layout, handNodeNames[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B1240)->translate;
            self->handBasePos[i].x = translate.x;
            self->handBasePos[i].y = translate.y;
            self->handBasePos[i].z = translate.z;
            s32 side = handSide[screen][self->layoutKind][i];
            self->handBasePos[i].x = self->scale.x * (self->handBasePos[i].x - centre) + (centre + side * gRaceHudWideOffset);
            self->handPos[i] = self->handBasePos[i];
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (Model_FindNode(layout, setNodeNames[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B1240)->translate;
            self->setPos[i].x = translate.x;
            self->setPos[i].y = translate.y;
            self->setPos[i].z = translate.z;
            s32 side = setSide[screen][self->layoutKind][i];
            self->setPos[i].x = self->scale.x * (self->setPos[i].x - centre) + (centre + side * gRaceHudWideOffset);
        }
    }
    for (s32 i = 0; i < 1; i++) {
        if (Model_FindNode(layout, noticeNodeNames[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B1240)->translate;
            self->noticePos[i].x = translate.x;
            self->noticePos[i].y = translate.y;
            self->noticePos[i].z = translate.z;
            self->noticePos[i].x = self->scale.x * (self->noticePos[i].x - centre) + centre;
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }

    file = RaceResource_GetRaceGuiFile(files, 0x47);
    void *textLayout = Layout_New(file, 0);
    TextPaneSet *panes;
    if (self->layoutKind == 0) {
        const char nameNode[0x10] = "Model1";
        const char descriptionNode[0x10] = "Model2";
        const char node82C[0x10] = "Model1";

        if (Model_FindNode(textLayout, nameNode, &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->namePanes = panes;
            CTextPaneSet_CreateFromNode(self->namePanes, &node);
            CTextPaneSet_GetPane(self->namePanes, 0)->pos.z += 5.0f;
        }
        if (Model_FindNode(textLayout, descriptionNode, &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->descriptionPanes = panes;
            CTextPaneSet_CreateFromNode(self->descriptionPanes, &node);
            self->descriptionPanes->pos.x = self->scale.x * (self->descriptionPanes->pos.x - centre) + centre;
            for (u32 i = 0; i < self->descriptionPanes->count; i++) {
                CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.x - centre) + centre;
                CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.z += 5.0f;
            }
        }
        layout = Layout_NewFor(files, 0x63);
        if (Model_FindNode(layout, node82C, &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->panes82C = panes;
            CTextPaneSet_CreateFromNode(self->panes82C, &node);
            self->panes82C->pos.x = self->scale.x * (self->panes82C->pos.x - centre) + centre;
            for (u32 i = 0; i < self->panes82C->count; i++) {
                CTextPaneSet_GetPane(self->panes82C, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->panes82C, i)->pos.x - centre) + centre;
                CTextPaneSet_GetPane(self->panes82C, i)->pos.z += 5.0f;
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
    } else if (self->layoutKind == 1) {
        const char nameNodes[2][0x10] = {"Model1", "Model3"};
        const char descriptionNodes[2][0x10] = {"Model2", "Model4"};
        const char nodes82C[2][0x10] = {"Model2", "Model1"};

        if (Model_FindNode(textLayout, nameNodes[screen], &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->namePanes = panes;
            CTextPaneSet_CreateFromNode(self->namePanes, &node);
            CTextPaneSet_GetPane(self->namePanes, 0)->pos.z += 5.0f;
        }
        if (Model_FindNode(textLayout, descriptionNodes[screen], &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->descriptionPanes = panes;
            CTextPaneSet_CreateFromNode(self->descriptionPanes, &node);
            self->descriptionPanes->pos.x = self->scale.x * (self->descriptionPanes->pos.x - centre) + centre;
            for (u32 i = 0; i < self->descriptionPanes->count; i++) {
                CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.x - centre) + centre;
                CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.z += 5.0f;
            }
        }
        layout = Layout_NewFor(files, 0x63);
        if (Model_FindNode(layout, nodes82C[screen], &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->panes82C = panes;
            CTextPaneSet_CreateFromNode(self->panes82C, &node);
            self->panes82C->pos.x = self->scale.x * (self->panes82C->pos.x - centre) + centre;
            for (u32 i = 0; i < self->panes82C->count; i++) {
                CTextPaneSet_GetPane(self->panes82C, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->panes82C, i)->pos.x - centre) + centre;
                CTextPaneSet_GetPane(self->panes82C, i)->pos.z += 5.0f;
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
    } else {
        const char descriptionNodes[4][0x10] = {"Model1", "Model2", "Model3", "Model4"};

        if (Model_FindNode(textLayout, descriptionNodes[screen], &node)) {
            panes = (TextPaneSet *)operator_new(0x14, 1);
            if (panes != NULL) {
                panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
            }
            self->descriptionPanes = panes;
            CTextPaneSet_CreateFromNode(self->descriptionPanes, &node);
            for (u32 i = 0; i < self->descriptionPanes->count; i++) {
                CTextPaneSet_GetPane(self->descriptionPanes, i)->pos.z += 5.0f;
            }
        }
    }
    if (textLayout != NULL) {
        Model_dtor(textLayout, 1);
    }
    f32 steps = lbl_803B1244;
    self->handStep = (self->handBasePos[1] - self->handBasePos[0]) / steps;
}
}
#pragma cplusplus reset
