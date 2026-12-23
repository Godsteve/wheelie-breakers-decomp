/* game/menu/race_race_pause_menu__800E85EC.c: CRacePauseMenu_Create. Belongs to game/menu/race_race_pause_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800E85EC size 0x1748 tested: builds two menu variants with 4 item texts each, m32_01/02 textures | live: off while the race loads: pausing stops the race but no menu appears */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0x38];
    /* 0x38 */ Vec3f translate;
} ResNodeData;
typedef ResNodeData *ResNode;

typedef struct RaceResource {
    /* 0x000 */ u8 unk0[0x72C];
    /* 0x72C */ s32 pauseKind;
    /* 0x730 */ s32 raceKind;
} RaceResource;

/* the texts of one of the two uses of the menu */
typedef struct PauseTexts {
    /* 0x00 */ const char *title;
    /* 0x04 */ const char *infos[4];    /* one for each button */
    /* 0x14 */ const char *buttons[4];
} PauseTexts;

/* the menu of the pause and the one after the race */
typedef struct PauseMenu {
    /* 0x000 */ void *fileData[5];      /* own copies of the model files */
    /* 0x014 */ void *buttonData[4];
    /* 0x024 */ void *res;
    /* 0x028 */ void *baseModels[2];
    /* 0x030 */ void *models[4];        /* two of them for the second kind of pages only */
    /* 0x040 */ void *classicModels[4]; /* the same for the classic controller */
    /* 0x050 */ void *infoModel;
    /* 0x054 */ void *titleModel;
    /* 0x058 */ void *noteModel;
    /* 0x05C */ void *buttonModels[4];
    /* 0x06C */ void *infoAnms[1];
    /* 0x070 */ void *buttonAnms[4][6];
    /* 0x0D0 */ s32 pauseType;
    /* 0x0D4 */ s32 resultType;
    /* 0x0D8 */ u8 unkD8[4];
    /* 0x0DC */ s32 visible;
    /* 0x0E0 */ s32 state;
    /* 0x0E4 */ s32 cursor;
    /* 0x0E8 */ s32 buttonCount;
    /* 0x0EC */ s32 pauseButtonCount;
    /* 0x0F0 */ s32 resultButtonCount;
    /* 0x0F4 */ s32 result;
    /* 0x0F8 */ Vec3f basePos;
    /* 0x104 */ Vec3f helpPos;
    /* 0x110 */ Vec3f infoPos;
    /* 0x11C */ Vec3f titlePos;
    /* 0x128 */ Vec3f notePos;
    /* 0x134 */ Vec3f buttonPos[4];
    /* 0x164 */ Vec3f scale;
    /* 0x170 */ u8 unk170[0x34];
    /* 0x1A4 */ PauseTexts pauseTexts;
    /* 0x1C8 */ PauseTexts resultTexts;
    /* 0x1EC */ CTextPaneSet *titlePanes;
    /* 0x1F0 */ CTextPaneSet *infoPanes;
    /* 0x1F4 */ CTextPaneSet *buttonPanes[4];
    /* 0x204 */ CTextPaneSet *notePanes;
    /* 0x208 */ s32 pad;
} PauseMenu;

typedef struct TextId {
    s32 file;
    s32 group;
    s32 index;
} TextId;

extern void *g_sceneManager;
extern void *gTextData;
extern Vec3f gRaceHudScale;
extern const char lbl_80258FE0[]; /* "BtnHelp", at 8 "Model1" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B15F8[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void LayoutText_CreateInstance(void);
void *RaceResource_GetRaceGuiFile(RaceResource *self, s32 index);
u32 RaceResource_GetRaceGuiFileSize(RaceResource *self, s32 index);
void *RaceResource_GetRaceGuiTexture(RaceResource *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *res);
void Model_ClearOutlineIds(void *self);
void Model_SetZTest(void *self, s32 enable);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B15F8);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void *NewModel(void *file, s32 heap) {
    void *model = operator_new(0x34, heap);

    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    return model;
}

static inline CTextPaneSet *NewPaneSet(void) {
    CTextPaneSet *panes = (CTextPaneSet *)operator_new(sizeof(CTextPaneSet), 1);

    if (panes != NULL) {
        panes = CTextPaneSet_ctor(panes);
    }
    return panes;
}

static inline void *NewResource(void *file) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    return res;
}

/* gives the model its own copy of the file */
static inline void LoadModel(void *&data, void *&model, RaceResource *resource, s32 number) {
    u32 size;
    void *file;

    file = RaceResource_GetRaceGuiFile(resource, number);
    size = RaceResource_GetRaceGuiFileSize(resource, number);

    data = operator_new_array(size, 1);
    memcpy(data, file, size);
    void *newModel = operator_new(0x34, 0);
    if (newModel != NULL) {
        newModel = Model_ctorFile(newModel, data, 0);
    }
    model = newModel;
    Model_BindAllTextures(model, RaceResource_GetRaceGuiTexture(resource));
    Model_ClearOutlineIds(model);
    Model_SetZTest(model, 1);
}

static inline void LoadSharedModel(void *&model, RaceResource *resource, void *file) {
    model = NewModel(file, 0);
    Model_BindAllTextures(model, RaceResource_GetRaceGuiTexture(resource));
    Model_ClearOutlineIds(model);
    Model_SetZTest(model, 1);
}

/* Loads the models, the places and the texts of the menu. */
void CRacePauseMenu_Create(PauseMenu *self, RaceResource *resource) {
    s32 buttonAnmKinds[6] = {0, 2, 0, 2, 0, 2};
    char infoAnmNames[1][16] = {"j01_02"};
    char buttonAnmNames[6][16] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
    char baseNode[16] = "BtnHelp";
    char infoNode[16] = "Model0";
    char titleNode[16] = "Model1";
    char buttonNodes[4][16] = {"Model2", "Model3", "Model4", "Model5"};
    TextId pauseTitleIds[3] = {{19, 1, 1511}, {19, 1, 1511}, {19, 1, 1511}};
    TextId resultTitleIds[3] = {{19, 1, 1511}, {19, 1, 1511}, {19, 1, 1511}};
    TextId pauseButtonIds[3][4] = {
        {{19, 1, 1512}, {19, 1, 1513}, {19, 0, 1254}, {-1, 0, 0}},
        {{19, 1, 1512}, {19, 1, 1513}, {19, 0, 1254}, {-1, 0, 0}},
        {{20, 0, 1512}, {20, 0, 3030}, {20, 0, 1513}, {15, 0, 1254}},
    };
    TextId resultButtonIds[3][4] = {
        {{20, 0, 1766}, {20, 0, 1735}, {-1, 0, 0}, {-1, 0, 0}},
        {{20, 1, 1766}, {20, 0, 1771}, {20, 0, 1772}, {20, 0, 1254}},
        {{20, 0, 1766}, {20, 0, 1759}, {19, 0, 1254}, {-1, 0, 0}},
    };
    TextId pauseInfoIds[3][4] = {
        {{19, 0, 1730}, {19, 0, 1731}, {19, 0, 1732}, {-1, 0, 0}},
        {{19, 0, 1779}, {19, 0, 1731}, {19, 0, 1478}, {-1, 0, 0}},
        {{20, 0, 3093}, {20, 0, 3050}, {20, 0, 3049}, {20, 0, 3021}},
    };
    TextId resultInfoIds[3][4] = {
        {{20, 0, 1768}, {20, 0, 1769}, {-1, 0, 0}, {-1, 0, 0}},
        {{20, 0, 1774}, {20, 0, 1775}, {20, 0, 1776}, {20, 0, 1777}},
        {{17, 0, 1515}, {17, 0, 1516}, {17, 0, 1517}, {-1, 0, 0}},
    };
    s32 pauseButtonCounts[3] = {3, 3, 4};
    s32 resultButtonCounts[3] = {2, 4, 3};

    switch (resource->pauseKind) {
    case 2:
        self->pauseType = 2;
        break;
    case 3:
    case 4:
        self->pauseType = 1;
        break;
    default:
        self->pauseType = 0;
        break;
    }
    switch (self->pauseType) {
    case 1:
        self->resultType = 2;
        break;
    default:
        switch (resource->raceKind) {
        case 2:
            self->resultType = 1;
            break;
        default:
            self->resultType = 0;
            break;
        }
        break;
    }
    self->pauseButtonCount = pauseButtonCounts[self->pauseType];
    self->resultButtonCount = resultButtonCounts[self->resultType];

    self->res = NewResource(RaceResource_GetRaceGuiFile(resource, 15));
    LayoutText_CreateInstance();
    LoadModel(self->fileData[0], self->models[0], resource, 6);
    LoadModel(self->fileData[1], self->models[1], resource, 7);
    LoadModel(self->fileData[2], self->classicModels[0], resource, 8);
    LoadModel(self->fileData[3], self->classicModels[1], resource, 9);
    if (self->pauseType == 2) {
        LoadSharedModel(self->models[2], resource, RaceResource_GetRaceGuiFile(resource, 88));
        LoadSharedModel(self->models[3], resource, RaceResource_GetRaceGuiFile(resource, 87));
        LoadSharedModel(self->classicModels[2], resource, RaceResource_GetRaceGuiFile(resource, 90));
        LoadSharedModel(self->classicModels[3], resource, RaceResource_GetRaceGuiFile(resource, 89));
    }
    LoadModel(self->fileData[4], self->infoModel, resource, 10);
    for (s32 i = 0; i < 1; i++) {
        void *anm = operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->infoModel, 0, infoAnmNames[i], 1);
        }
        self->infoAnms[i] = anm;
    }
    void *titleFile = RaceResource_GetRaceGuiFile(resource, 86);
    LoadSharedModel(self->titleModel, resource, titleFile);
    if (self->pauseType == 2) {
        LoadSharedModel(self->noteModel, resource, titleFile);
    }

    void *file = RaceResource_GetRaceGuiFile(resource, 13);
    u32 size = RaceResource_GetRaceGuiFileSize(resource, 13);
    for (s32 i = 0; i < 4; i++) {
        self->buttonData[i] = operator_new_array(size, 1);
        memcpy(self->buttonData[i], file, size);
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->buttonData[i], 0);
        }
        self->buttonModels[i] = model;
        Model_BindAllTextures(self->buttonModels[i], RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->buttonModels[i]);
        Model_SetZTest(self->buttonModels[i], 1);
    }
    s32 k;
    s32 index;
    for (s32 i = 0; i < 4; i++) {
        for (k = 0; k < 6; k++) {
            index = k + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->buttonModels[i], buttonAnmKinds[k], buttonAnmNames[k], 1);
            }
            self->buttonAnms[0][index] = anm;
        }
    }

    self->titlePanes = NewPaneSet();
    self->infoPanes = NewPaneSet();
    for (s32 i = 0; i < 4; i++) {
        self->buttonPanes[i] = NewPaneSet();
    }
    if (self->pauseType == 2) {
        self->notePanes = NewPaneSet();
    }

    Vec3f scale = gRaceHudScale;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
    void *layout;
    s32 center = (x + width) / 2;

    layout = NewModel(RaceResource_GetRaceGuiFile(resource, 91), 1);
    ResNode node = NULL;
    if (Model_FindNode(layout, baseNode, &node)) {
        ResNode_GetTranslate(&node, &self->basePos);
        self->basePos.x = self->scale.x * (self->basePos.x - (f32)center) + (f32)center;
    }
    if (Model_FindNode(layout, infoNode, &node)) {
        ResNode_GetTranslate(&node, &self->infoPos);
        CTextPaneSet_CreateFromNode(self->infoPanes, &node);
    }
    if (Model_FindNode(layout, titleNode, &node)) {
        ResNode_GetTranslate(&node, &self->titlePos);
        CTextPaneSet_CreateFromNode(self->titlePanes, &node);
        self->titlePanes->pos.x = self->scale.x * (self->titlePanes->pos.x - (f32)center) + (f32)center;
        for (u32 i = 0; i < self->titlePanes->count; i++) {
            CTextPaneSet_GetPane(self->titlePanes, i)->pos.x =
                self->scale.x * (CTextPaneSet_GetPane(self->titlePanes, i)->pos.x - (f32)center) + (f32)center;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (Model_FindNode(layout, buttonNodes[i], &node)) {
            ResNodeData *data = ResNode_ref(&node);

            self->buttonPos[i].x = data->translate.x;
            self->buttonPos[i].y = data->translate.y;
            self->buttonPos[i].z = data->translate.z;
            self->buttonPos[i].x = self->scale.x * (self->buttonPos[i].x - (f32)center) + (f32)center;
            CTextPaneSet_CreateFromNode(self->buttonPanes[i], &node);
            self->buttonPanes[i]->pos.x = self->scale.x * (self->buttonPanes[i]->pos.x - (f32)center) + (f32)center;
            for (u32 k = 0; k < self->buttonPanes[i]->count; k++) {
                CTextPaneSet_GetPane(self->buttonPanes[i], k)->pos.x =
                    self->scale.x * (CTextPaneSet_GetPane(self->buttonPanes[i], k)->pos.x - (f32)center) + (f32)center;
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }

    /* places of the help picture and of its text, used by both help pages */
    if (self->pauseType == 2) {
        void *helpLayout = NewModel(RaceResource_GetRaceGuiFile(resource, 92), 1);

        if (Model_FindNode(helpLayout, lbl_80258FE0, &node)) {
            ResNode_GetTranslate(&node, &self->helpPos);
            self->helpPos.x = self->scale.x * (self->helpPos.x - (f32)center) + (f32)center;
        }
        if (Model_FindNode(helpLayout, lbl_80258FE0 + 8, &node)) {
            ResNode_GetTranslate(&node, &self->notePos);
            CTextPaneSet_CreateFromNode(self->notePanes, &node);
            self->notePanes->pos.x = self->scale.x * (self->notePanes->pos.x - (f32)center) + (f32)center;
            for (u32 i = 0; i < self->notePanes->count; i++) {
                CTextPaneSet_GetPane(self->notePanes, i)->pos.x =
                    self->scale.x * (CTextPaneSet_GetPane(self->notePanes, i)->pos.x - (f32)center) + (f32)center;
                CTextPaneSet_GetPane(self->notePanes, i)->scale.x *= self->scale.x;
            }
        }
        if (helpLayout != NULL) {
            Model_dtor(helpLayout, 1);
        }
    }

    self->pauseTexts.title = TextData_GetText(gTextData, pauseTitleIds[self->pauseType].file,
                                              pauseTitleIds[self->pauseType].group, pauseTitleIds[self->pauseType].index);
    self->resultTexts.title = TextData_GetText(gTextData, resultTitleIds[self->resultType].file,
                                               resultTitleIds[self->resultType].group, resultTitleIds[self->resultType].index);
    for (s32 i = 0; i < 4; i++) {
        self->pauseTexts.buttons[i] =
            TextData_GetText(gTextData, pauseButtonIds[self->pauseType][i].file, pauseButtonIds[self->pauseType][i].group,
                             pauseButtonIds[self->pauseType][i].index);
        self->pauseTexts.infos[i] =
            TextData_GetText(gTextData, pauseInfoIds[self->pauseType][i].file, pauseInfoIds[self->pauseType][i].group,
                             pauseInfoIds[self->pauseType][i].index);
        self->resultTexts.buttons[i] =
            TextData_GetText(gTextData, resultButtonIds[self->resultType][i].file, resultButtonIds[self->resultType][i].group,
                             resultButtonIds[self->resultType][i].index);
        self->resultTexts.infos[i] =
            TextData_GetText(gTextData, resultInfoIds[self->resultType][i].file, resultInfoIds[self->resultType][i].group,
                             resultInfoIds[self->resultType][i].index);
    }
}
}
#pragma cplusplus reset
