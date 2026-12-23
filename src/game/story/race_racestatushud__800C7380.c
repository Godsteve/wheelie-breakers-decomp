/* game/story/race_racestatushud__800C7380.c: RaceStatusHud_Load. Belongs to game/story/race_racestatushud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C7380 size 0x700 tested: loads l01_01..l04_01 | live: off: 0 model pointers */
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
typedef struct StatusHud {
    void *resource;             /* 0x00 */
    void *models[4];            /* 0x04 */
    void *anims[4];             /* 0x14 */
    s32 isVisible;              /* 0x24 */
    s32 iconState[4];           /* 0x28 */
    VEC3 pos;                   /* 0x38 */
    VEC3 scale;                 /* 0x44 */
} StatusHud;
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
extern const char lbl_803B14C0[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *data);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}

/* Loads the four status icons; the position depends on the part of the screen. */
void RaceStatusHud_Load(StatusHud *self, RaceFiles *files, s32 screen) {
    void *layout; void *layoutFile;
    const s32 animKinds[4] = {2, 2, 2, 2};
    const char animNames[4][0x10] = {"l01_01", "l02_01", "l03_01", "l04_01"};
    const char nodeName[0x10] = "Model0";

    void *file = RaceResource_GetRaceGuiFile(files, 0x49);
    void *resource = operator_new(4, 1);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    self->resource = resource;
    void *modelFile = RaceResource_GetRaceGuiFile(files, 0x48);
    for (s32 i = 0; i < 4; i++) {
        void *model = operator_new(0x34, 0);
        if (model != NULL) {
            model = Model_ctorFile(model, modelFile, i);
        }
        self->models[i] = model;
        Model_BindAllTextures(self->models[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->models[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        void *anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->resource, self->models[i], animKinds[i], animNames[i], 1);
        }
        self->anims[i] = anm;
    }
    Vec3f scale = gRaceHudScale;
    self->scale = *(VEC3 *)&scale;

    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre;
    if (files->screenCount < 2) {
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

    layoutFile = RaceResource_GetRaceGuiFile(files, 0x3D);
    layout = operator_new(0x34, 1);
    if (layout != NULL) {
        layout = Model_ctorFile(layout, layoutFile, screen);
    }
    ResNode node = NULL;
    if (Model_FindNode(layout, nodeName, &node)) {
        const VEC3 &translate = ResNode_ref(&node, lbl_803B14C0)->translate;
        self->pos.x = translate.x;
        self->pos.y = translate.y;
        self->pos.z = translate.z;
        self->pos.x = self->scale.x * (self->pos.x - centre) + centre;
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
}
}
#pragma cplusplus reset
