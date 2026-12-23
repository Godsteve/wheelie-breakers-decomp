/* game/race2/race_hud_race_result_hud__8008CD8C.c: RaceResultHud_Load. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008CD8C size 0x1B8C proven: i_m03 models, retry/next buttons */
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
typedef struct TextId {
    s32 group;                  /* 0x0 */
    s32 sub;                    /* 0x4 */
    s32 id;                     /* 0x8 */
} TextId;
typedef struct ResultHud {
    void *titleBackData;        /* 0x0 */
    void *data4;                /* 0x4 */
    void *data8;                /* 0x8 */
    void *buttonData[4];        /* 0xC */
    void *rowData[2][8];        /* 0x1C */
    void *res;                  /* 0x5C */
    void *titleModel[3];        /* 0x60 */
    void *rowModel[2][8];       /* 0x6C */
    void *modelAC;              /* 0xAC */
    void *modelB0;              /* 0xB0 */
    void *modelB4;              /* 0xB4 */
    void *buttonModel[4];       /* 0xB8 */
    void *rewardModel;          /* 0xC8 */
    void *rowAnm[2][8][8];      /* 0xCC */
    void *anm2CC[1];            /* 0x2CC */
    void *buttonAnm[4][6];      /* 0x2D0 */
    void *rowBlend[2][8];       /* 0x330 */
    u8 unk370[0x410];
    s32 mode;                   /* 0x780 0 story, 1 Grand Prix, 2 no ranking, 3 other races */
    s32 visible;                /* 0x784 */
    s32 cursor;                 /* 0x788 */
    s32 buttonCount;            /* 0x78C */
    s32 rowCount;               /* 0x790 */
    s32 hasReward;              /* 0x794 */
    VEC3 pos798;                /* 0x798 */
    VEC3 rowPos[8];             /* 0x7A4 */
    VEC3 pos804;                /* 0x804 */
    VEC3 pos810;                /* 0x810 */
    VEC3 buttonPos[4];          /* 0x81C */
    VEC3 scale;                 /* 0x84C */
    const char *text858;        /* 0x858 */
    const char *text85C;        /* 0x85C */
    const char *text860;        /* 0x860 */
    const char *racerNames[16]; /* 0x864 */
    const char *helpText[4];    /* 0x8A4 */
    const char *buttonText[4];  /* 0x8B4 */
    const char *rewardTitle;    /* 0x8C4 */
    const char *rewardLabel[9]; /* 0x8C8 */
    const char *unitText;       /* 0x8EC */
    char rewardText[9][0x10];   /* 0x8F0 */
    TextPaneSet *rowLayout[8];  /* 0x980 */
    TextPaneSet *layout9A0;     /* 0x9A0 */
    TextPaneSet *buttonLayout[4]; /* 0x9A4 */
    TextPaneSet *rewardLayout;  /* 0x9B4 */
} ResultHud;
typedef struct RaceFiles {
    u8 unk0[0x72C];
    s32 mode;                   /* 0x72C */
    s32 raceMode;               /* 0x730 */
    u8 unk734[0x8];
    s32 playerCount;            /* 0x73C */
} RaceFiles;
/* nw4r::g3d::ResNode: one node of a model file */
struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate;             /* 0x38 */
};
extern Vec3f gRaceHudScale;
extern void *g_sceneManager;
extern void *gTextData;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1288[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *data);
void LayoutText_CreateInstance(void);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
void Model_SetZTest(void *self, s32 enable);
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
const char *TextData_GetText(void *self, s32 group, s32 sub, s32 id);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}

static inline void *Layout_New(void *file) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    return model;
}

static inline Vec3f GetScale(void) { return gRaceHudScale; }

/* Loads the result list of a race: title, rows of the racers, menu buttons, the list of won points and all texts. */
void RaceResultHud_Load(ResultHud *self, RaceFiles *files) {
    const s32 rowAnmKinds[8] = {0, 4, 2, 2, 2, 2, 2, 4};
    const s32 buttonAnmKinds[6] = {0, 2, 0, 2, 0, 2};
    const char rowAnmNames[8][0x10] = {"i_m03_IN", "i_m03_Num", "Stwin_1P", "Stwin_2P", "Stwin_3P", "Stwin_4P", "Stwin_com", "Stwin_fp"};
    const char names2CC[1][0x10] = {"j01_02"};
    const char buttonAnmNames[6][0x10] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
    const char titleNodeName[0x10] = "Model1";
    const char rowNodeNames[8][0x10] = {"Model1", "Model2", "Model3", "Model4", "Model5", "Model6", "Model7", "Model8"};
    const char helpNodeName[0x10] = "BtnHelp";
    const char nodeName810[0x10] = "Model0";
    const char buttonNodeNames2[2][0x10] = {"Model3", "Model4"};
    const char buttonNodeNames4[4][0x10] = {"Model2", "Model3", "Model4", "Model5"};
    const char rewardNodeName[0x10] = "Model1";
    const TextId racerNameIds[16] = {
        {23, 0, 0xFA0}, {1, 0, 0x64}, {1, 0, 0x65}, {1, 0, 0x67}, {1, 0, 0x66}, {1, 0, 0x6A}, {1, 0, 0x6B}, {1, 0, 0x6C},
        {1, 0, 0x6D}, {1, 0, 0x68}, {1, 0, 0x69}, {1, 0, 0x6E}, {1, 0, 0x6F}, {1, 0, 0x70}, {1, 0, 0x71}, {1, 0, 0x72},
    };
    const TextId buttonTextIds[4][4] = {
        {{20, 0, 0x6E6}, {20, 0, 0x6C7}, {-1, 0, 0}, {-1, 0, 0}},
        {{20, 0, 0x6E6}, {20, 0, 0x6C7}, {-1, 0, 0}, {-1, 0, 0}},
        {{20, 0, 0x6E6}, {20, 0, 0x6DF}, {19, 0, 0x4E6}, {-1, 0, 0}},
        {{20, 1, 0x6E6}, {20, 0, 0x6EB}, {20, 0, 0x6EC}, {20, 0, 0x4E6}},
    };
    const TextId helpTextIds[4][4] = {
        {{20, 0, 0x6E8}, {20, 0, 0x6E9}, {-1, 0, 0}, {-1, 0, 0}},
        {{20, 0, 0x6E8}, {20, 0, 0x6E9}, {-1, 0, 0}, {-1, 0, 0}},
        {{17, 0, 0x5EB}, {17, 0, 0x5EC}, {17, 0, 0x5ED}, {-1, 0, 0}},
        {{20, 0, 0x6EE}, {20, 0, 0x6EF}, {20, 0, 0x6F0}, {20, 0, 0x6F1}},
    };
    const s32 buttonCounts[4] = {2, 2, 3, 4};
    const s32 rowCounts[4] = {2, 8, 8, 8};
    void *file;
    u32 size;
    void *model;
    void *anm;
    s32 i;
    s32 j;

    switch (files->mode) {
    case 3:
    case 4:
        self->mode = 2;
        break;
    default:
        switch (files->raceMode) {
        case 0:
            self->mode = 0;
            break;
        case 1:
            self->mode = 1;
            break;
        default:
            self->mode = 3;
            break;
        }
        break;
    }
    self->buttonCount = buttonCounts[self->mode];
    self->rowCount = rowCounts[self->mode];

    file = RaceResource_GetRaceGuiFile(files, 0xF);
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    LayoutText_CreateInstance();

    file = RaceResource_GetRaceGuiFile(files, 0x50);
    for (s32 i = 0; i < 3; i++) {
        model = operator_new(0x34, 0);
        if (model != NULL) {
            model = Model_ctorFile(model, file, i);
        }
        self->titleModel[i] = model;
        Model_BindAllTextures(self->titleModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->titleModel[i]);
        Model_SetZTest(self->titleModel[i], 1);
    }

    file = RaceResource_GetRaceGuiFile(files, 0xB);
    size = RaceResource_GetRaceGuiFileSize(files, 0xB);
    for (s32 i = 0; i < 8; i++) {
        self->rowData[0][i] = operator_new_array(size, 1);
        memcpy(self->rowData[0][i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->rowData[0][i], 0);
        }
        self->rowModel[0][i] = model;
        Model_BindAllTextures(self->rowModel[0][i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->rowModel[0][i]);
        Model_SetZTest(self->rowModel[0][i], 1);
    }
    file = RaceResource_GetRaceGuiFile(files, 0xC);
    size = RaceResource_GetRaceGuiFileSize(files, 0xC);
    for (s32 i = 0; i < 8; i++) {
        self->rowData[1][i] = operator_new_array(size, 1);
        memcpy(self->rowData[1][i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->rowData[1][i], 0);
        }
        self->rowModel[1][i] = model;
        Model_BindAllTextures(self->rowModel[1][i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->rowModel[1][i]);
        Model_SetZTest(self->rowModel[1][i], 1);
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 8; j++) {
            s32 index;
            s32 loop;
            for (s32 k = 0; k < 8; k++) {
                index = k + j * 8;
                loop = 1;

                if (k == 1 || k == 7) {
                    loop = 0;
                }
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->rowModel[i][j], rowAnmKinds[k], rowAnmNames[k], loop);
                }
                self->rowAnm[i][0][index] = anm;
                if (k == 1 || k == 7) {
                    Anm_SetRate(self->rowAnm[i][0][index], 0.0f);
                }
            }
            void *blend = operator_new(0x24, 1);
            if (blend != NULL) {
                blend = AnmBlend_ctor(blend, self->rowModel[i][j], 4, 2);
            }
            self->rowBlend[i][j] = blend;
            AnmBlend_Add(self->rowBlend[i][j], Anm_GetObj(self->rowAnm[i][j][1]));
            AnmBlend_Add(self->rowBlend[i][j], Anm_GetObj(self->rowAnm[i][j][7]));
            Model_SetAnim(self->rowModel[i][j], AnmBlend_GetObj(self->rowBlend[i][j]));
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 7);
    size = RaceResource_GetRaceGuiFileSize(files, 7);
    self->titleBackData = operator_new_array(size, 1);
    memcpy(self->titleBackData, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->titleBackData, 0);
    }
    self->modelAC = model;
    Model_BindAllTextures(self->modelAC, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->modelAC);
    Model_SetZTest(self->modelAC, 1);

    file = RaceResource_GetRaceGuiFile(files, 9);
    size = RaceResource_GetRaceGuiFileSize(files, 9);
    self->data4 = operator_new_array(size, 1);
    memcpy(self->data4, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->data4, 0);
    }
    self->modelB0 = model;
    Model_BindAllTextures(self->modelB0, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->modelB0);
    Model_SetZTest(self->modelB0, 1);

    file = RaceResource_GetRaceGuiFile(files, 0xA);
    size = RaceResource_GetRaceGuiFileSize(files, 0xA);
    self->data8 = operator_new_array(size, 1);
    memcpy(self->data8, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->data8, 0);
    }
    self->modelB4 = model;
    Model_BindAllTextures(self->modelB4, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->modelB4);
    Model_SetZTest(self->modelB4, 1);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->modelB4, 0, names2CC[i], 1);
        }
        self->anm2CC[i] = anm;
    }

    file = RaceResource_GetRaceGuiFile(files, 0xD);
    size = RaceResource_GetRaceGuiFileSize(files, 0xD);
    for (s32 i = 0; i < self->buttonCount; i++) {
        self->buttonData[i] = operator_new_array(size, 1);
        memcpy(self->buttonData[i], file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->buttonData[i], 0);
        }
        self->buttonModel[i] = model;
        Model_BindAllTextures(self->buttonModel[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->buttonModel[i]);
        Model_SetZTest(self->buttonModel[i], 1);
    }
    for (s32 i = 0; i < self->buttonCount; i++) {
        for (j = 0; j < 6; j++) {
            s32 index = j + i * 6;

            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->buttonModel[i], buttonAnmKinds[j], buttonAnmNames[j], 1);
            }
            self->buttonAnm[0][index] = anm;
        }
    }

    if (files->mode != 2 && (self->mode == 0 || self->mode == 1 || (self->mode == 3 && files->playerCount <= 1))) {
        self->hasReward = 1;
        file = RaceResource_GetRaceGuiFile(files, 0x54);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->rewardModel = model;
        Model_BindAllTextures(self->rewardModel, RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->rewardModel);
        Model_SetZTest(self->rewardModel, 1);
    } else {
        self->hasReward = 0;
    }

    TextPaneSet *panes;
    for (s32 i = 0; i < 8; i++) {
        panes = (TextPaneSet *)operator_new(0x14, 1);
        if (panes != NULL) {
            panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
        }
        self->rowLayout[i] = panes;
    }
    panes = (TextPaneSet *)operator_new(0x14, 1);
    if (panes != NULL) {
        panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
    }
    self->layout9A0 = panes;
    for (s32 i = 0; i < 4; i++) {
        panes = (TextPaneSet *)operator_new(0x14, 1);
        if (panes != NULL) {
            panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
        }
        self->buttonLayout[i] = panes;
    }
    if (self->hasReward != 0) {
        panes = (TextPaneSet *)operator_new(0x14, 1);
        if (panes != NULL) {
            panes = (TextPaneSet *)CTextPaneSet_ctor(panes);
        }
        self->rewardLayout = panes;
    }

    self->scale = *(VEC3 *)&(const Vec3f &)GetScale();

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre = (x + width) / 2;

    /* the places come from the nodes of models that are only needed here */
    file = RaceResource_GetRaceGuiFile(files, 0x51);
    void *layout = Layout_New(file);
    ResNode node = NULL;
    if (Model_FindNode(layout, titleNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
        self->pos798.x = translate.x;
        self->pos798.y = translate.y;
        self->pos798.z = translate.z;
        self->pos798.x = self->scale.x * (self->pos798.x - centre) + centre;
    }
    for (i = 0; i < 8; i++) {
        if (Model_FindNode(layout, rowNodeNames[i], &node)) {
            const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
            self->rowPos[i].x = translate.x;
            self->rowPos[i].y = translate.y;
            self->rowPos[i].z = translate.z;
            self->rowPos[i].x = self->scale.x * (self->rowPos[i].x - centre) + centre;
            CTextPaneSet_CreateFromNode(self->rowLayout[i], &node);
            self->rowLayout[i]->pos.x = self->scale.x * (self->rowLayout[i]->pos.x - centre) + centre;
            for (u32 j = 0; j < self->rowLayout[i]->count; j++) {
                CTextPaneSet_GetPane(self->rowLayout[i], j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->rowLayout[i], j)->pos.x - centre) + centre;
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }

    file = RaceResource_GetRaceGuiFile(files, 0x52);
    layout = Layout_New(file);
    if (Model_FindNode(layout, helpNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
        self->pos804.x = translate.x;
        self->pos804.y = translate.y;
        self->pos804.z = translate.z;
        self->pos804.x = self->scale.x * (self->pos804.x - centre) + centre;
    }
    if (Model_FindNode(layout, nodeName810, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
        self->pos810.x = translate.x;
        self->pos810.y = translate.y;
        self->pos810.z = translate.z;
        CTextPaneSet_CreateFromNode(self->layout9A0, &node);
    }
    if (self->mode == 0 || self->mode == 1) {
        for (i = 0; i < self->buttonCount; i++) {
            if (Model_FindNode(layout, buttonNodeNames2[i], &node)) {
                const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
                self->buttonPos[i].x = translate.x;
                self->buttonPos[i].y = translate.y;
                self->buttonPos[i].z = translate.z;
                self->buttonPos[i].x = self->scale.x * (self->buttonPos[i].x - centre) + centre;
                CTextPaneSet_CreateFromNode(self->buttonLayout[i], &node);
                self->buttonLayout[i]->pos.x = self->scale.x * (self->buttonLayout[i]->pos.x - centre) + centre;
                for (u32 j = 0; j < self->buttonLayout[i]->count; j++) {
                    CTextPaneSet_GetPane(self->buttonLayout[i], j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->buttonLayout[i], j)->pos.x - centre) + centre;
                }
            }
        }
    } else {
        for (i = 0; i < self->buttonCount; i++) {
            if (Model_FindNode(layout, buttonNodeNames4[i], &node)) {
                const VEC3 &translate = ResNode_ref(&node, lbl_803B1288)->translate;
                self->buttonPos[i].x = translate.x;
                self->buttonPos[i].y = translate.y;
                self->buttonPos[i].z = translate.z;
                self->buttonPos[i].x = self->scale.x * (self->buttonPos[i].x - centre) + centre;
                CTextPaneSet_CreateFromNode(self->buttonLayout[i], &node);
                self->buttonLayout[i]->pos.x = self->scale.x * (self->buttonLayout[i]->pos.x - centre) + centre;
                for (u32 j = 0; j < self->buttonLayout[i]->count; j++) {
                    CTextPaneSet_GetPane(self->buttonLayout[i], j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->buttonLayout[i], j)->pos.x - centre) + centre;
                }
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }

    if (self->hasReward != 0) {
        file = RaceResource_GetRaceGuiFile(files, 0x55);
        layout = Layout_New(file);
        if (Model_FindNode(layout, rewardNodeName, &node)) {
            CTextPaneSet_CreateFromNode(self->rewardLayout, &node);
            for (u32 i = 0; i < self->rewardLayout->count; i++) {
                CTextPaneSet_GetPane(self->rewardLayout, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(self->rewardLayout, i)->pos.x - centre) + centre;
            }
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
    }

    self->text858 = TextData_GetText(gTextData, 0x14, 2, 0x613);
    self->text85C = TextData_GetText(gTextData, 0x14, 2, 0x614);
    self->text860 = TextData_GetText(gTextData, 0x14, 0, 0x1F12);
    for (i = 0; i < 16; i++) {
        self->racerNames[i] = TextData_GetText(gTextData, racerNameIds[i].group, racerNameIds[i].sub, racerNameIds[i].id);
    }
    for (i = 0; i < 4; i++) {
        self->buttonText[i] = TextData_GetText(gTextData, buttonTextIds[self->mode][i].group, buttonTextIds[self->mode][i].sub, buttonTextIds[self->mode][i].id);
        self->helpText[i] = TextData_GetText(gTextData, helpTextIds[self->mode][i].group, helpTextIds[self->mode][i].sub, helpTextIds[self->mode][i].id);
    }
    if (self->hasReward != 0) {
        const s32 titleId[3] = {20, 0, 0x1F10};
        const TextId labelIds[9] = {{20, 0, 0x6F5}, {20, 0, 0x6F6}, {20, 0, 0x6F7}, {20, 0, 0x6F8}, {20, 0, 0x6F9}, {20, 0, 0x6FA}, {20, 0, 0x6FB}, {20, 0, 0x6FC}, {20, 0, 0x6FD}};
        const s32 unitId[3] = {20, 10, 0x590};

        self->rewardTitle = TextData_GetText(gTextData, titleId[0], titleId[1], titleId[2]);
        for (i = 0; i < 9; i++) {
            self->rewardLabel[i] = TextData_GetText(gTextData, labelIds[i].group, labelIds[i].sub, labelIds[i].id);
        }
        self->unitText = TextData_GetText(gTextData, unitId[0], unitId[1], unitId[2]);
    }
}
}
#pragma cplusplus reset
