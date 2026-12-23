/* game/story/race_racemonsterhud__800BB454.c: RaceMonsterHud_Load. Belongs to game/story/race_racemonsterhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800BB454 size 0xBF4 tested: loads the plate model and digit textures | live: off: 0 model pointers */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode;
typedef struct MonsterHud {
    void *gaugeData;            /* 0x000 */
    void *frameData;            /* 0x004 */
    void *digitData[2][4];      /* 0x008 */
    void *frameRes;             /* 0x028 */
    void *digitRes;             /* 0x02C */
    void *frameModel;           /* 0x030 */
    void *gaugeModel;           /* 0x034 */
    void *digitModels[2][4];    /* 0x038 */
    void *frameAnims[4];        /* 0x058 */
    void *gaugeAnims[1];        /* 0x068 */
    void *digitAnims[2][8];     /* 0x06C */
    s32 isLoaded;               /* 0x0AC */
    s32 isVisible;              /* 0x0B0 */
    VEC3 framePos;              /* 0x0B4 */
    VEC3 digitPos[2][4];        /* 0x0C0 */
    VEC3 offset;                /* 0x120 */
    VEC3 scale;                 /* 0x12C */
    f32 gauge;                  /* 0x138 */
} MonsterHud;
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 screenCount;            /* 0x73C */
} RaceFiles;
/* nw4r::g3d::ResNode: one node of a model file */
struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate;             /* 0x38 */
};
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
extern Vec3f gRaceHudScale;
extern void *g_sceneManager;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1420[4]; /* "ref" */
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

static inline void *Layout_New(void *file) {
    void *model = operator_new(0x34, 1);

    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    return model;
}

/* Loads the frame, the gauge and the two rows of digits. */
void RaceMonsterHud_Load(MonsterHud *self, RaceFiles *files) {
    s32 j;
    u32 size;
    s32 k;
    s32 row;
    s32 index;
    void *layout;
    const s32 frameAnimKinds[4] = {2, 2, 2, 2};
    const s32 digitAnimKinds[2] = {4, 2};
    const char frameAnimNames[4][0x10] = {"g01_01", "g01_02", "g01_03", "g01_04"};
    const char gaugeAnimNames[1][0x10] = {"g02_01"};
    const char digitAnimNames[2][0x10] = {"b02_02", "e02_01"};
    const char frameNodeName[0x10] = "Model1";
    const char digitNodeNames[2][8][0x10] = {{"Model2", "Model3", "Model4", "Model5"}, {"Model6", "Model7", "Model8", "Model9"}};
    void *file;
    void *res;
    void *model;
    void *anm;

    file = RaceResource_GetRaceGuiFile(files, 0x29);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->frameRes = res;
    file = RaceResource_GetRaceGuiFile(files, 0xF);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->digitRes = res;
    if (files->screenCount <= 1) {
        file = RaceResource_GetRaceGuiFile(files, 0x4);
        size = RaceResource_GetRaceGuiFileSize(files, 0x4);
    } else {
        file = RaceResource_GetRaceGuiFile(files, 0x27);
        size = RaceResource_GetRaceGuiFileSize(files, 0x27);
    }
    self->frameData = operator_new_array(size, 1);
    memcpy(self->frameData, file, size);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, self->frameData, 0);
    }
    self->frameModel = model;
    Model_BindAllTextures(self->frameModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->frameModel);
    for (s32 i = 0; i < 4; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->frameRes, self->frameModel, frameAnimKinds[i], frameAnimNames[i], 1);
        }
        self->frameAnims[i] = anm;
    }

    file = RaceResource_GetRaceGuiFile(files, 0x28);
    size = RaceResource_GetRaceGuiFileSize(files, 0x28);
    self->gaugeData = operator_new_array(size, 1);
    memcpy(self->gaugeData, file, size);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, self->gaugeData, 0);
    }
    self->gaugeModel = model;
    Model_BindAllTextures(self->gaugeModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->gaugeModel);
    for (s32 i = 0; i < 1; i++) {
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->frameRes, self->gaugeModel, 0, gaugeAnimNames[i], 1);
        }
        self->gaugeAnims[i] = anm;
        if (i == 0) {
            Anm_SetRate(self->gaugeAnims[i], 0.0f);
        }
    }

    file = RaceResource_GetRaceGuiFile(files, 0x3);
    size = RaceResource_GetRaceGuiFileSize(files, 0x3);
    for (s32 i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            self->digitData[i][j] = operator_new_array(size, 1);
            memcpy(self->digitData[i][j], file, size);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, self->digitData[i][j], 0);
            }
            self->digitModels[i][j] = model;
            Model_BindAllTextures(self->digitModels[i][j], RaceResource_GetRaceGuiTexture(files));
            Model_ClearOutlineIds(self->digitModels[i][j]);
        }
    }
    for (row = 0; row < 2; row++) {
        for (s32 digit = 0; digit < 4; digit++) {
            for (k = 0; k < 2; k++) {
                index = k + digit * 2;

                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->digitRes, self->digitModels[row][digit], digitAnimKinds[k], digitAnimNames[k], 1);
                }
                self->digitAnims[row][index] = anm;
                if (k == 0 || k == 1) {
                    Anm_SetRate(self->digitAnims[row][index], 0.0f);
                }
            }
        }
    }
    Vec3f scale = gRaceHudScale;
    self->scale = *(VEC3 *)&scale;

    file = RaceResource_GetRaceGuiFile(files, 0x2A);
    layout = Layout_New(file);
    ResNode node = NULL;
    if (Model_FindNode(layout, frameNodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B1420)->translate;
        self->framePos.x = translate.x;
        self->framePos.y = translate.y;
        self->framePos.z = translate.z;
        self->framePos.x = self->framePos.x * self->scale.x;
    }
    for (s32 i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (Model_FindNode(layout, digitNodeNames[i][j], &node)) {
                const VEC3 &translate = ResNode_ref(&node, lbl_803B1420)->translate;
                self->digitPos[i][j].x = translate.x;
                self->digitPos[i][j].y = translate.y;
                self->digitPos[i][j].z = translate.z;
                self->digitPos[i][j].x = self->scale.x * self->digitPos[i][j].x;
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
}
}
#pragma cplusplus reset
