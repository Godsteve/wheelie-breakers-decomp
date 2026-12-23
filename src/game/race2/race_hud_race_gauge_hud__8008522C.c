/* game/race2/race_hud_race_gauge_hud__8008522C.c: RaceGaugeHud_Load. Belongs to game/race2/race_hud_race_gauge_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008522C size 0x2238 proven: creates c01..c08 models and anims */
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
typedef struct GaugeHud {
    void *baseData;             /* 0x0 */
    void *counterData[12];      /* 0x4 */
    void *data34;               /* 0x34 */
    void *res;                  /* 0x38 */
    void *baseModel;            /* 0x3C */
    void *model40;              /* 0x40 */
    void *counterModel[12];     /* 0x44 */
    void *chargeModel;          /* 0x74 */
    void *model78;              /* 0x78 */
    void *flagLampModel;        /* 0x7C */
    void *model80;              /* 0x80 */
    void *model84;              /* 0x84 */
    void *baseAnm[2];           /* 0x88 */
    void *anm90[1];             /* 0x90 */
    void *counterAnm[12][2];    /* 0x94 */
    void *chargeAnm[1];         /* 0xF4 */
    void *anmF8[1];             /* 0xF8 */
    void *flagLampAnm[1];       /* 0xFC */
    void *anm100[1];            /* 0x100 */
    void *anm104[2];            /* 0x104 */
    s32 layoutKind;             /* 0x10C 0 1P, 1 2P, 2 3-4P */
    u8 unk110[0x50];
    VEC3 basePos;               /* 0x160 */
    VEC3 pos16C;                /* 0x16C */
    VEC3 counterPos[12];        /* 0x178 */
    VEC3 counterRot[12];        /* 0x208 */
    VEC3 scale;                 /* 0x298 */
} GaugeHud;
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 playerCount;            /* 0x73C */
} RaceFiles;
/* nw4r::g3d::ResNode: one node of a model file */
struct ResNodeData {
    u8 unk0[0x2C];
    VEC3 rotate;                /* 0x2C degrees */
    VEC3 translate;             /* 0x38 */
};
extern Vec3f gRaceHudScale;
extern void *g_sceneManager;
extern s32 gRaceHudWideOffset;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1248[4]; /* "ref" */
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
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *self, f32 rate);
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

static inline Vec3f GetScale(void) { return gRaceHudScale; }

static inline f32 DegToRad(f32 degree) { return 3.1415927f * degree / 180.0f; }
/* Loads the speed gauge of one player: the base, the D counter lamps, the counter charge, the flag lamp and their places. */
void RaceGaugeHud_Load(GaugeHud *self, RaceFiles *files, s32 screen) {
    const s32 baseAnmKinds[2] = {0, 4};
    const s32 kinds90[1] = {4};
    const s32 counterAnmKinds[2] = {2, 2};
    const s32 chargeAnmKinds[1] = {4};
    const s32 kindsF8[1] = {2};
    const s32 flagLampAnmKinds[1] = {2};
    const s32 kinds100[1] = {2};
    const s32 kinds104[2] = {0, 4};
    const char baseAnmNames[2][2][0x10] = {{"c01_03", "c01_03"}, {"c01s_03", "c01_03"}};
    const char names90[2][1][0x10] = {{"c02_03"}, {"c02_03"}};
    const char counterAnmNames[2][2][0x10] = {{"c03_01", "c03_02"}, {"", ""}};
    const char chargeAnmNames[2][1][0x10] = {{"c04_01"}, {"c04_01"}};
    const char namesF8[2][1][0x10] = {{"c05_01"}, {"c05_01"}};
    const char flagLampAnmNames[2][1][0x10] = {{"c06_01"}, {"c06_01"}};
    const char names100[2][1][0x10] = {{"c05_01"}, {"c05_01"}};
    const char names104[2][2][0x10] = {{"c08_01", "c08_01"}, {"c08s_01", "c08_01"}};
    const char baseNodeName[0x10] = "Model1";
    const char nodeName16C[0x10] = "Model2";
    const char counterNodeNames[12][0x10] = {"Model3", "Model4", "Model5", "Model6", "Model7", "Model8", "Model9", "Model10", "Model11", "Model12", "Model13", "Model14"};
    const s32 wideSide[4][3] = {{1, -1, -1}, {1, 1, 1}, {1, -1, -1}, {1, 1, 1}};
    void *file;
    u32 size;
    void *model;
    void *anm;
    s32 i;
    s32 j;

    if (files->playerCount <= 1) {
        self->layoutKind = 0;
    } else if (files->playerCount <= 2) {
        self->layoutKind = 1;
    } else {
        self->layoutKind = 2;
    }
    const s32 nameSet[3] = {0, 1, 1};

    file = RaceResource_GetRaceGuiFile(files, 0x25);
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;

    file = RaceResource_GetRaceGuiFile(files, 0x1D);
    size = RaceResource_GetRaceGuiFileSize(files, 0x1D);
    self->baseData = operator_new_array(size, 1);
    memcpy(self->baseData, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->baseData, 0);
    }
    self->baseModel = model;
    Model_BindAllTextures(self->baseModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->baseModel);
    for (s32 i = 0; i < 2; i++) {
        if (baseAnmNames[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->baseModel, baseAnmKinds[i], baseAnmNames[nameSet[self->layoutKind]][i], 1);
            }
            self->baseAnm[i] = anm;
            if (i == 0 || i == 1) {
                Anm_SetRate(self->baseAnm[i], 0.0f);
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x1E);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->model40 = model;
    Model_BindAllTextures(self->model40, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model40);
    for (s32 i = 0; i < 1; i++) {
        if (names90[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model40, kinds90[i], names90[nameSet[self->layoutKind]][i], 1);
            }
            self->anm90[i] = anm;
            if (i == 0) {
                Anm_SetRate(self->anm90[i], 0.0f);
            }
        }
    }

    if (self->layoutKind == 0) {
        file = RaceResource_GetRaceGuiFile(files, 0x1F);
        size = RaceResource_GetRaceGuiFileSize(files, 0x1F);
        for (s32 i = 0; i < 12; i++) {
            self->counterData[i] = operator_new_array(size, 1);
            memcpy(self->counterData[i], file, size);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, self->counterData[i], 0);
            }
            self->counterModel[i] = model;
            Model_BindAllTextures(self->counterModel[i], RaceResource_GetRaceGuiTexture(files));
            Model_ClearOutlineIds(self->counterModel[i]);
        }
        for (s32 i = 0; i < 12; i++) {
            for (j = 0; j < 2; j++) {
                if (counterAnmNames[nameSet[self->layoutKind]][j][0] != '\0') {
                    s32 index = j + i * 2;

                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, self->counterModel[i], counterAnmKinds[j], counterAnmNames[nameSet[self->layoutKind]][j], 1);
                    }
                    self->counterAnm[0][index] = anm;
                }
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x20);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->chargeModel = model;
    Model_BindAllTextures(self->chargeModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->chargeModel);
    for (s32 i = 0; i < 1; i++) {
        if (chargeAnmNames[nameSet[self->layoutKind]][i][0] != '\0') {
            s32 loop = 1;

            if (i == 0) {
                loop = 0;
            }
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->chargeModel, chargeAnmKinds[i], chargeAnmNames[nameSet[self->layoutKind]][i], loop);
            }
            self->chargeAnm[i] = anm;
            if (i == 0) {
                Anm_SetRate(self->chargeAnm[i], 0.0f);
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x21);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->model78 = model;
    Model_BindAllTextures(self->model78, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model78);
    for (s32 i = 0; i < 1; i++) {
        if (namesF8[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model78, kindsF8[i], namesF8[nameSet[self->layoutKind]][i], 1);
            }
            self->anmF8[i] = anm;
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x22);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->flagLampModel = model;
    Model_BindAllTextures(self->flagLampModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->flagLampModel);
    for (s32 i = 0; i < 1; i++) {
        if (flagLampAnmNames[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->flagLampModel, flagLampAnmKinds[i], flagLampAnmNames[nameSet[self->layoutKind]][i], 1);
            }
            self->flagLampAnm[i] = anm;
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x23);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->model80 = model;
    Model_BindAllTextures(self->model80, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model80);
    for (s32 i = 0; i < 1; i++) {
        if (names100[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model80, kinds100[i], names100[nameSet[self->layoutKind]][i], 1);
            }
            self->anm100[i] = anm;
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x24);
    size = RaceResource_GetRaceGuiFileSize(files, 0x24);
    self->data34 = operator_new_array(size, 1);
    memcpy(self->data34, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->data34, 0);
    }
    self->model84 = model;
    Model_BindAllTextures(self->model84, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->model84);
    for (s32 i = 0; i < 2; i++) {
        if (names104[nameSet[self->layoutKind]][i][0] != '\0') {
            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model84, kinds104[i], names104[nameSet[self->layoutKind]][i], 1);
            }
            self->anm104[i] = anm;
            if (i == 0 || i == 1) {
                Anm_SetRate(self->anm104[i], 0.0f);
            }
        }
    }

    self->scale = *(VEC3 *)&(const Vec3f &)GetScale();

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre;
    if (files->playerCount < 2) {
        centre = (x + width) / 2;
    } else {
        switch (screen) {
        case 1:
        case 3:
            centre = (x + width) * 3 / 4;
            break;
        case 2:
        default:
            centre = (x + width) / 4;
            break;
        }
    }

    /* the places come from the nodes of a model that is only needed here */
    file = RaceResource_GetRaceGuiFile(files, 0x26);
    void *layout = Layout_New(file, screen);
    ResNode node = NULL;
    if (Model_FindNode(layout, baseNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1248)->translate;
        self->basePos.x = translate.x;
        self->basePos.y = translate.y;
        self->basePos.z = translate.z;
        s32 side = wideSide[screen][self->layoutKind];
        self->basePos.x = self->scale.x * (self->basePos.x - centre) + (centre + side * gRaceHudWideOffset);
    }
    if (Model_FindNode(layout, nodeName16C, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1248)->translate;
        self->pos16C.x = translate.x;
        self->pos16C.y = translate.y;
        self->pos16C.z = translate.z;
        s32 side = wideSide[screen][self->layoutKind];
        self->pos16C.x = self->scale.x * (self->pos16C.x - centre) + (centre + side * gRaceHudWideOffset);
    }
    if (self->layoutKind == 0) {
        for (i = 0; i < 12; i++) {
            if (Model_FindNode(layout, counterNodeNames[i], &node)) {
                const VEC3 &translate = ResNode_ref(&node, lbl_803B1248)->translate;
                self->counterPos[i].x = translate.x;
                self->counterPos[i].y = translate.y;
                self->counterPos[i].z = translate.z;
                s32 side = wideSide[screen][self->layoutKind];
                self->counterPos[i].x = self->scale.x * (self->counterPos[i].x - centre) + (centre + side * gRaceHudWideOffset);
                const VEC3 &rotate = ResNode_ref(&node, lbl_803B1248)->rotate;
                self->counterRot[i].x = rotate.x;
                self->counterRot[i].y = rotate.y;
                self->counterRot[i].z = rotate.z;
                self->counterRot[i].x = DegToRad(self->counterRot[i].x);
                self->counterRot[i].y = DegToRad(self->counterRot[i].y);
                self->counterRot[i].z = DegToRad(self->counterRot[i].z);
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
}
}
#pragma cplusplus reset
