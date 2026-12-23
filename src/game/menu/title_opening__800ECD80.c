/* game/menu/title_opening__800ECD80.c: COpening_SetupScene. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800ECD80 size 0x3C0 proven: nw4r AnmScn: light, fog and camera of the cut */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

/* nw4r::ut::Color */
struct GXColor {
    u8 r, g, b, a;
};

struct Color : GXColor {
    Color() {
        *(u32 *)this = 0xFFFFFFFF;
    }
};

typedef struct ResAnmScn {
    void *data;
} ResAnmScn;

typedef struct ResAnmLight {
    void *data;
} ResAnmLight;

typedef struct ResAnmFog {
    void *data;
} ResAnmFog;

/* nw4r::g3d::LightAnmResult */
struct LightAnmResult {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 specLightObjIdx;
    /* 0x08 */ VEC3 pos;
    /* 0x14 */ VEC3 aim;
    /* 0x20 */ Color color;
    /* 0x24 */ f32 distAttn[5];
    /* 0x38 */ Color specColor;
    /* 0x3C */ f32 shininess;
};

/* nw4r::g3d::FogAnmResult */
struct FogAnmResult {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 startZ;
    /* 0x08 */ f32 endZ;
    /* 0x0C */ Color color;
};

/* nw4r::g3d::FogData */
struct FogData {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 startZ;
    /* 0x08 */ f32 endZ;
    /* 0x0C */ f32 nearZ;
    /* 0x10 */ f32 farZ;
    /* 0x14 */ GXColor color;
};

extern "C" {
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80268208[]; /* "g3d_fog.h" */
extern const char lbl_802681E8[]; /* "NW4R:Failed assertion IsValid()" */
extern const char lbl_80268238[];
extern const char lbl_80268218[];
extern const char lbl_80268268[];
extern const char lbl_80268248[];
}

/* nw4r::g3d::Fog, with the assertions of the library build the game used */
struct Fog {
    FogData *data;

    Fog(FogData *p) : data(p) {}

    bool IsValid() const {
        return data != NULL;
    }

    void SetFogType(s32 type) {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268208, 0x41, lbl_802681E8);
        }
        if (IsValid()) {
            data->type = type;
        }
    }

    void SetZ(f32 startZ, f32 endZ) {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268238, 0x4B, lbl_80268218);
        }
        if (IsValid()) {
            data->startZ = startZ;
            data->endZ = endZ;
        }
    }

    void SetFogColor(GXColor color) {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268268, 0x63, lbl_80268248);
        }
        if (IsValid()) {
            data->color = color;
        }
    }
};

typedef struct OpeningCut {
    /* 0x0000 */ s32 cutNo;
    /* 0x0004 */ s32 lastFrame;
    /* 0x0008 */ const char *cameraName;
    /* 0x000C */ u8 unkC[0x1914];
} OpeningCut; /* size 0x1920 */

typedef struct Opening {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ OpeningCut *cuts;
    /* 0x24 */ s32 cutIndex;
    /* 0x28 */ s32 cutCount;
    /* 0x2C */ s32 frame;
    /* 0x30 */ void *sceneRes;
} Opening;

extern "C" {
extern void *g_sceneManager;

void *G3dResource_GetResAnmScnByName(void *self, const char *name);
s32 HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmLight_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(const ResAnmLight *self, LightAnmResult *result, f32 frame);
s32 nw4r_g3d_ResAnmScn_HasResAnmFog(const ResAnmScn *self);
s32 GetResLightSetNumEntries__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self); /* same code as the count of the fogs */
void *nw4r_g3d_ResAnmScn_GetResAnmFog_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d9ResAnmFogCFPQ34nw4r3g3d12FogAnmResultf(const ResAnmFog *self, FogAnmResult *result, f32 frame);
VEC3 Vec3_Normalize(VEC3 v);
void *SceneManager_GetLayer(void *self, s32 layer);
FogData *SceneManager_GetLayerFog(void *self, s32 layer, s32 fogId);
void SceneLayer_SetLightColor(void *self, const Color *color);
void SceneLayer_SetLightPos(void *self, const VEC3 *pos);

/* light and fog of a cut come from its scene animation */
void COpening_SetupScene(Opening *self, s32 cut) {
    ResAnmScn scene;

    scene.data = G3dResource_GetResAnmScnByName(self->sceneRes, self->cuts[cut].cameraName);
    if (scene.data == NULL) {
        return;
    }
    if (HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(&scene)) {
        ResAnmLight light;

        light.data = nw4r_g3d_ResAnmScn_GetResAnmLight_idx(&scene, 0);

        LightAnmResult result;

        GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(&light, &result, 0.0f);

        Color ambient = result.color;
        VEC3 direction = Vec3_Normalize(result.pos - result.aim);
        void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        void *backLayer = SceneManager_GetLayer(g_sceneManager, 6);
        void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        void *frontLayer = SceneManager_GetLayer(g_sceneManager, 20);

        SceneLayer_SetLightColor(mainLayer, &ambient);
        SceneLayer_SetLightPos(mainLayer, &direction);
        SceneLayer_SetLightColor(backLayer, &ambient);
        SceneLayer_SetLightPos(backLayer, &direction);
        SceneLayer_SetLightColor(skyLayer, &ambient);
        SceneLayer_SetLightPos(skyLayer, &direction);
        SceneLayer_SetLightColor(frontLayer, &ambient);
        SceneLayer_SetLightPos(frontLayer, &direction);
    }
    if (nw4r_g3d_ResAnmScn_HasResAnmFog(&scene)) {
        void *manager = g_sceneManager;
        s32 count = GetResLightSetNumEntries__Q34nw4r3g3d9ResAnmScnCFv(&scene);

        for (s32 i = 0; i < count; i++) {
            ResAnmFog fogAnm;

            fogAnm.data = nw4r_g3d_ResAnmScn_GetResAnmFog_idx(&scene, i);

            FogAnmResult result;

            GetAnmResult__Q34nw4r3g3d9ResAnmFogCFPQ34nw4r3g3d12FogAnmResultf(&fogAnm, &result, 0.0f);
            {
                Fog fog(SceneManager_GetLayerFog(manager, 10, i));

                fog.SetFogType(result.type);
                fog.SetZ(result.startZ, result.endZ);
                fog.SetFogColor(result.color);
            }
            {
                Fog fog(SceneManager_GetLayerFog(manager, 6, i));

                fog.SetFogType(result.type);
                fog.SetZ(result.startZ, result.endZ);
                fog.SetFogColor(result.color);
            }
        }
    }
}
}
#pragma cplusplus reset
