/* game/menu/race_race_hud_map__800E2800.c: CRaceMapHud_Create. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E2800 size 0xCB0 tested: b02_02 textures, Model1..7 map models | live: off while the race loads: lap counter and map are missing in the race, all else normal */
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
    /* 0x000 */ u8 unk0[0x730];
    /* 0x730 */ u8 unk730[0xC];
    /* 0x73C */ s32 screenCount;
} RaceResource;

typedef struct RaceMapHud {
    /* 0x000 */ void *roadData[4];
    /* 0x010 */ void *numberData[4][2];
    /* 0x030 */ void *res;
    /* 0x034 */ void *mapModels[7];
    /* 0x050 */ void *numberModels[4][2];
    /* 0x070 */ void *roadModels[4];
    /* 0x080 */ void *iconModels[11];  /* 0 to 3 one per racer, 4 to 10 free ones */
    /* 0x0AC */ void *numberAnims[4][2];
    /* 0x0CC */ s32 visible;
    /* 0x0D0 */ s32 ready;
    /* 0x0D4 */ s32 mapIndex;
    /* 0x0D8 */ s32 rotation;  /* quarter turns */
    /* 0x0DC */ f32 mapScale;
    /* 0x0E0 */ Vec3f mapOffset;
    /* 0x0EC */ s32 roads[5];
    /* 0x100 */ void *icons[8];
    /* 0x120 */ Vec3f iconPos[8];
    /* 0x180 */ Vec3f pos;
    /* 0x18C */ Vec3f numberPos[4][2];
    /* 0x1EC */ Vec3f roadPos[4];
    /* 0x21C */ u8 unk21C[0x30];
    /* 0x24C */ Vec3f scale;
} RaceMapHud;

extern void *g_sceneManager;
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B15C8[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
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
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *self, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B15C8);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void *NewModel(void *file, s32 number, s32 heap) {
    void *model = operator_new(0x34, heap);

    if (model != NULL) {
        model = Model_ctorFile(model, file, number);
    }
    return model;
}

static inline void *NewResource(void *file) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    return res;
}

/* Loads the maps, the lap display of each player (plate and two numbers) and the marks of the racers for the small
 * map. */
void CRaceMapHud_Create(RaceMapHud *self, RaceResource *resource) {
    s32 screenCount = resource->screenCount;
    char anmNames[1][16] = {"b02_02"};
    char mapNode[16] = "Model1";
    s32 anmKinds[1] = {4};
    char numberNodes[4][2][16] = {
        {"Model2", "Model3"},
        {"Model6", "Model7"},
        {"Model9", "Model10"},
        {"Model12", "Model13"},
    };
    char roadNodes[4][16] = {"Model4", "Model8", "Model11", "Model14"};

    if (screenCount < 1) {
        screenCount = 1;
    }
    self->res = NewResource(RaceResource_GetRaceGuiFile(resource, 15));

    void *file;
    u32 size;
    if (resource->screenCount < 2) {
        file = RaceResource_GetRaceGuiFile(resource, 1);
        size = RaceResource_GetRaceGuiFileSize(resource, 1);
    } else {
        file = RaceResource_GetRaceGuiFile(resource, 2);
        size = RaceResource_GetRaceGuiFileSize(resource, 2);
    }
    for (s32 i = 0; i < screenCount; i++) {
        for (s32 k = 0; k < 2; k++) {
            self->numberData[i][k] = operator_new_array(size, 1);
            memcpy(self->numberData[i][k], file, size);
            void *model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, self->numberData[i][k], 0);
            }
            self->numberModels[i][k] = model;
            Model_BindAllTextures(self->numberModels[i][k], RaceResource_GetRaceGuiTexture(resource));
            Model_ClearOutlineIds(self->numberModels[i][k]);
        }
    }
    for (s32 i = 0; i < screenCount; i++) {
        s32 n;

        for (s32 k = 0; k < 2; k++) {
            for (n = 0; n < 1; n++) {
                s32 index = k + n;
                void *anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, self->numberModels[i][k], anmKinds[n], anmNames[n], 1);
                }
                self->numberAnims[i][index] = anm;
                if (n == 0) {
                    Anm_SetRate(self->numberAnims[i][index], 0.0f);
                }
            }
        }
    }

    file = RaceResource_GetRaceGuiFile(resource, 4);
    size = RaceResource_GetRaceGuiFileSize(resource, 4);
    for (s32 i = 0; i < screenCount; i++) {
        self->roadData[i] = operator_new_array(size, 1);
        memcpy(self->roadData[i], file, size);
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->roadData[i], 0);
        }
        self->roadModels[i] = model;
        Model_BindAllTextures(self->roadModels[i], RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->roadModels[i]);
    }

    /* the maps of the courses, then the marks of the racers */
    file = RaceResource_GetRaceGuiFile(resource, 68);
    for (s32 i = 0; i < 7; i++) {
        self->mapModels[i] = NewModel(file, i, 0);
        Model_BindAllTextures(self->mapModels[i], RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->mapModels[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        self->iconModels[i] = NewModel(file, i + 7, 1);
        Model_BindAllTextures(self->iconModels[i], RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->iconModels[i]);
    }
    for (s32 i = 4; i < 11; i++) {
        self->iconModels[i] = NewModel(file, 11, 1);
        Model_BindAllTextures(self->iconModels[i], RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->iconModels[i]);
    }

    Vec3f scale = gRaceHudScale;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;

    s32 side = resource->screenCount <= 1;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
    s32 center = (x + width) / 2;

    void *layout[1];
    layout[0] = NewModel(RaceResource_GetRaceGuiFile(resource, 69), 0, 1);
    ResNode node = NULL;
    if (Model_FindNode(layout[0], mapNode, &node)) {
        ResNode_GetTranslate(&node, &self->pos);
        self->pos.x = self->scale.x * (self->pos.x - (f32)center) + (f32)(center + side * gRaceHudWideOffset);
    }
    for (s32 i = 0; i < screenCount; i++) {
        s32 k;
        s32 center;

        if (resource->screenCount < 2) {
            center = (x + width) / 2;
        } else {
            switch (i) {
            case 1:
            case 3:
                center = (x + width) * 3 / 4;
                break;
            case 2:
            default:
                center = (x + width) / 4;
                break;
            }
        }
        for (k = 0; k < 2; k++) {
            if (Model_FindNode(layout[0], numberNodes[i][k], &node)) {
                ResNode_GetTranslate(&node, &self->numberPos[i][k]);
                self->numberPos[i][k].x =
                    self->scale.x * (self->numberPos[i][k].x - (f32)center) + (f32)(center + side * gRaceHudWideOffset);
            }
        }
    }
    for (s32 i = 0; i < screenCount; i++) {
        s32 center;

        if (resource->screenCount < 2) {
            center = (x + width) / 2;
        } else {
            switch (i) {
            case 1:
            case 3:
                center = (x + width) * 3 / 4;
                break;
            case 2:
            default:
                center = (x + width) / 4;
                break;
            }
        }
        if (Model_FindNode(layout[0], roadNodes[i], &node)) {
            ResNode_GetTranslate(&node, &self->roadPos[i]);
            self->roadPos[i].x =
                self->scale.x * (self->roadPos[i].x - (f32)center) + (f32)(center + side * gRaceHudWideOffset);
        }
    }
    if (layout[0] != NULL) {
        Model_dtor(layout[0], 1);
    }
}
}
#pragma cplusplus reset
