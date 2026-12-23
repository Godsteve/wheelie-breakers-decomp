/* game/menu/menu_ride_preview__8010DCBC.c: CRidePreview_SetupCamera. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010DCBC size 0x378 proven: AnmScn camera of w00_Select_Cam */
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
};

/* nw4r::g3d */
typedef struct ResAnmCamera {
    void *data;
} ResAnmCamera;
typedef struct CameraAnmResult {
    u32 flags;
    s32 projType;
    _VEC3 pos;                  /* 0x08 */
    f32 aspect;
    f32 near;
    f32 far;
    _VEC3 target;               /* 0x20 */
    f32 twist;
    f32 fovy;                   /* 0x30 */
} CameraAnmResult;
extern "C" {
ResAnmScn G3dResource_GetResAnmScnByIndex(void *self, s32 index);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
ResAnmCamera nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
s32 HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmLight_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(const ResAnmLight *self, LightAnmResult *result, f32 frame);
VEC3 Vec3_Normalize(VEC3 v);
extern const char lbl_80268170[]; /* "%s::%s: Object not valid." */
extern const char lbl_8026818C[]; /* "g3d_resanmscn_ac.h" */
extern const char lbl_80268164[]; /* "ResAnmScn" */
extern const char lbl_803B1744[4]; /* "ref" */

typedef struct CRidePreview {
    u8 unk0[8];
    void *cameraFile;           /* 0x08: w00_Select_Cam */
    void *cameraRes;            /* 0x0C */
} CRidePreview;

extern void *g_sceneManager;
void *File_GetData(void *file);
void *operator_new(u32 size, s32 fromTail);
void *G3dResource_ctor(void *self, void *data);
s32 G3dResource_GetResAnmScnNumEntries(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);
FogData *SceneManager_GetLayerFog(void *self, s32 layer, s32 fogId);
void SceneLayer_SetCameraPos(void *self, VEC3 pos);
void SceneLayer_SetCameraTarget(void *self, VEC3 target);
void SceneLayer_SetFovy(void *self, f32 fovy);
void SceneLayer_SetLightColor(void *self, const Color *color);
void SceneLayer_SetLightPos(void *self, const VEC3 *pos);

static inline s32 ResAnmScn_HasCamera(ResAnmScn *self) {
    if (self->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_8026818C, 0x28, lbl_80268170, lbl_80268164, lbl_803B1744);
    }
    return nw4r_g3d_ResAnmScn_HasResAnmCamera(self);
}

/* the previews stand 100 units above each other: every view gets its own camera height */
void CRidePreview_SetupCamera(CRidePreview *self) {
    void *data = File_GetData(self->cameraFile);
    void *res = operator_new(4, 0);

    if (res != NULL) {
        res = G3dResource_ctor(res, data);
    }
    self->cameraRes = res;

    s32 count = G3dResource_GetResAnmScnNumEntries(self->cameraRes);

    for (s32 i = 0; i < count; i++) {
        ResAnmScn scene = G3dResource_GetResAnmScnByIndex(self->cameraRes, i);

        if (scene.data == NULL) {
            continue;
        }
        if (ResAnmScn_HasCamera(&scene)) {
            ResAnmCamera camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
            CameraAnmResult result;

            f32 frame = 0.0f;
            GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, frame);
            VEC3 pos = *(VEC3 *)&result.pos;
            VEC3 target = result.target;
            f32 fovy = result.fovy;

            for (s32 view = 0; view < 4; view++) {
                void *layer = SceneManager_GetLayer(g_sceneManager, view + 10);
                void *frontLayer = SceneManager_GetLayer(g_sceneManager, view + 20);

                SceneLayer_SetCameraPos(layer, pos);
                SceneLayer_SetCameraTarget(layer, target);
                SceneLayer_SetFovy(layer, fovy);
                SceneLayer_SetCameraPos(frontLayer, pos);
                SceneLayer_SetCameraTarget(frontLayer, target);
                SceneLayer_SetFovy(frontLayer, fovy);
                for (s32 fogId = 0; fogId < 32; fogId++) {
                    Fog fog(SceneManager_GetLayerFog(g_sceneManager, 10, fogId));

                    fog.SetFogType(0);
                }
                pos.y += 100.0f;
                target.y += 100.0f;
            }
        }
        if (HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(&scene)) {
            ResAnmLight light;

            light.data = nw4r_g3d_ResAnmScn_GetResAnmLight_idx(&scene, 0);

            LightAnmResult result;

            GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(&light, &result, 0.0f);

            Color ambient = result.color;
            VEC3 direction = Vec3_Normalize(result.pos - result.aim);

            for (s32 view = 0; view < 4; view++) {
                void *layer = SceneManager_GetLayer(g_sceneManager, view + 10);
                void *frontLayer = SceneManager_GetLayer(g_sceneManager, view + 20);

                SceneLayer_SetLightColor(layer, &ambient);
                SceneLayer_SetLightPos(layer, &direction);
                SceneLayer_SetLightColor(frontLayer, &ambient);
                SceneLayer_SetLightPos(frontLayer, &direction);
            }
        }
        break;
    }
}
}
#pragma cplusplus reset
