/* game/race1/race_stage__800511F4.c: Stage_ApplySceneAnim. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 800511F4 size 0x684 likely: light, fog and camera from the scene animation, g3d_fog.h asserts | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}
/* a line that is tested against the course; same layout as HitRay */
typedef struct CourseRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38 */
    u32 hitAttr; /* 0x3C */
    u8 hit; /* 0x40 */
    void *lastVertex; /* 0x44 */
} CourseRay; /* size 0x48 */
/* visibility box of an area */
typedef struct StageArea {
    s32 nodeId; /* 0x0 */
    VEC3 center; /* 0x4 */
    VEC3 min; /* 0x10 */
    VEC3 max; /* 0x1C */
    VEC3 rot; /* 0x28 */
} StageArea; /* size 0x34 */
/* Stage with the fields found so far */
typedef struct StageEx {
    void *res; /* 0x0 RaceResource */
    void **areaModels; /* 0x4 */
    void **cullers; /* 0x8 */
    void **areaAnims; /* 0xC */
    s32 modelCount; /* 0x10 */
    s32 areaCount; /* 0x14 */
    u8 hasBase; /* 0x18 */
    void *skyModel; /* 0x1C */
    void *posModel; /* 0x20 */
    void *drawPointModel[30]; /* 0x24 */
    void *drawPointAnim[30]; /* 0x9C */
    void *drawPointGlow[30]; /* 0x114 */
    void *drawPointGlowAnim[30]; /* 0x18C */
    void *actionPointRes; /* 0x204 */
    void *actionPointModel[30]; /* 0x208 */
    void *actionPointAnim[30]; /* 0x280 */
    void *actionPointGlow[30]; /* 0x2F8 */
    void *actionPointGlowAnim[30]; /* 0x370 */
    void *unk3E8[3]; /* 0x3E8 */
    void *goalModel; /* 0x3F4 */
    Mtx34 goalMtx; /* 0x3F8 */
    void *unk428; /* 0x428 */
    StageHit *hit; /* 0x42C */
    HitGroup *hitGroup; /* 0x430 */
    StagePath *path; /* 0x434 */
    StagePath *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
    VEC3 goalPostLeft; /* 0x444 */
    VEC3 goalPostRight; /* 0x450 */
    f32 goalCoursePos; /* 0x45C */
    u8 reversed; /* 0x460 */
    s32 drawPointCount; /* 0x464 */
    VEC3 drawPointPos[30]; /* 0x468 */
    Mtx34 drawPointMtx[30]; /* 0x5D0 */
    s16 drawPointFlags[30]; /* 0xB70 1 = taken */
    s16 drawPointTimer[30]; /* 0xBAC frames until it comes back */
    s32 actionPointCount; /* 0xBE8 */
    VEC3 actionPointPos[20]; /* 0xBEC */
    Mtx34 actionPointMtx[20]; /* 0xCDC */
    s16 actionPointFlags[20]; /* 0x109C 1 = taken */
    s16 actionPointTimer[20]; /* 0x10C4 */
    s16 visibleListA[30][30]; /* 0x10EC */
    s16 visibleListB[30][30]; /* 0x17F4 */
    StageArea areas[30]; /* 0x1EFC */
    u8 areaVisible[30]; /* 0x2514 */
    u8 hasLightColor; /* 0x2532 */
    u8 ambientColor[3]; /* 0x2533 */
    u8 unk2536[0x3C2]; /* 0x2536 */
    s32 stageNo; /* 0x28F8 */
    u32 flags; /* 0x28FC */
    f32 courseLength; /* 0x2900 */
    f32 *segmentLength; /* 0x2904 */
    f32 goalDistance; /* 0x2908 */
    u8 bikeColor[3][3]; /* 0x290C */
    void *lensFlare; /* 0x2918 */
    s32 viewCount; /* 0x291C */
    u8 unk2920[0x4]; /* 0x2920 */
} StageEx; /* size 0x2924 */
typedef struct ResAnmAmbLight {
    void *data;
} ResAnmAmbLight;
typedef struct ResAnmFog {
    void *data;
} ResAnmFog;
/* nw4r::g3d::AmbLightAnmResult */
struct AmbLightAnmResult {
    u32 flags; /* 0x0 */
    u32 color; /* 0x4 RGBA */
};
/* nw4r::ut::Color */
struct GXColor {
    u8 r, g, b, a;
};
struct Color : GXColor {
    Color() {
        *(u32 *)this = 0xFFFFFFFF;
    }
};
/* resource wrappers of nw4r::g3d: one pointer each */
typedef struct ResAnmScn {
    void *data;
} ResAnmScn;
typedef struct ResAnmCamera {
    void *data;
} ResAnmCamera;
typedef struct ResAnmLight {
    void *data;
} ResAnmLight;
/* nw4r::g3d::CameraAnmResult */
struct CameraAnmResult {
    u32 flags; /* 0x0 */
    s32 projType; /* 0x4 */
    VEC3 pos; /* 0x8 */
    f32 aspect; /* 0x14 */
    f32 nearZ; /* 0x18 */
    f32 farZ; /* 0x1C */
    _VEC3 target; /* 0x20 */
    f32 twist; /* 0x2C */
    f32 fovy; /* 0x30 */
};
/* nw4r::g3d::LightAnmResult */
struct LightAnmResult {
    u32 flags; /* 0x0 */
    u32 specLightObjIdx; /* 0x4 */
    VEC3 pos; /* 0x8 */
    VEC3 aim; /* 0x14 */
    Color color; /* 0x20 */
    f32 distAttn[5]; /* 0x24 */
    Color specColor; /* 0x38 */
    f32 shininess; /* 0x3C */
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

extern "C" {
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
FogData *SceneManager_GetLayerFog(void *self, s32 layer, s32 fogId);
void SceneLayer_SetFovy(void *self, f32 fovy);
void SceneLayer_SetNear(void *self, f32 nearZ);
void SceneLayer_SetFar(void *self, f32 farZ);
void SceneLayer_SetAmbientColor(void *self, const GXColor *color);
void SceneLayer_SetLightColor(void *self, const Color *color);
void SceneLayer_SetLightPos(void *self, const VEC3 *pos);
void *G3dResource_GetResAnmScnByName(G3dResource *self, const char *name);
void *G3dResource_GetResAnmScnByIndex(void *self, s32 index);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(ResAnmScn *self, ResAnmScn target);
s32 HasResAnmAmbLight__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmAmbLight_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d14ResAnmAmbLightCFPQ34nw4r3g3d17AmbLightAnmResultf(const ResAnmAmbLight *self, AmbLightAnmResult *result, f32 frame);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
s32 HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmLight_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(const ResAnmLight *self, LightAnmResult *result, f32 frame);
s32 nw4r_g3d_ResAnmScn_HasResAnmFog(const ResAnmScn *self);
s32 GetResLightSetNumEntries__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self); /* same code as the count of the fogs */
void *nw4r_g3d_ResAnmScn_GetResAnmFog_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d9ResAnmFogCFPQ34nw4r3g3d12FogAnmResultf(const ResAnmFog *self, FogAnmResult *result, f32 frame);
}
static inline void BindToSelf(ResAnmScn *scene) {
    Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(scene, *scene);
}

extern "C" {
/* light, camera range and fog of the stage come from its first scene animation */
void Stage_ApplySceneAnim(StageEx *self) {
    void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
    void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
    void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
    void *shadowLayer = SceneManager_GetLayer(g_sceneManager, 14);
    ResAnmScn scene;

    scene.data = G3dResource_GetResAnmScnByIndex(self->res, 0);
    if (scene.data != NULL) {
        BindToSelf(&scene);
        if (HasResAnmAmbLight__Q34nw4r3g3d9ResAnmScnCFv(&scene)) {
            ResAnmAmbLight light;
            AmbLightAnmResult result;
            GXColor color;

            light.data = nw4r_g3d_ResAnmScn_GetResAnmAmbLight_idx(&scene, 0);
            GetAnmResult__Q34nw4r3g3d14ResAnmAmbLightCFPQ34nw4r3g3d17AmbLightAnmResultf(&light, &result, 0.0f);
            color.r = result.color >> 24;
            color.g = result.color >> 16;
            color.b = result.color >> 8;
            color.a = result.color;
            SceneLayer_SetAmbientColor(mainLayer, &color);
            SceneLayer_SetAmbientColor(skyLayer, &color);
            SceneLayer_SetAmbientColor(farLayer, &color);
            SceneLayer_SetAmbientColor(effectLayer, &color);
            SceneLayer_SetAmbientColor(shadowLayer, &color);
        }
        if (HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(&scene)) {
            ResAnmLight light;
            light.data = nw4r_g3d_ResAnmScn_GetResAnmLight_idx(&scene, 0);
            LightAnmResult result;
            GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(&light, &result, 0.0f);

            Color color = result.color;
            VEC3 direction = Vec3_Normalize(result.pos - result.aim);
            SceneLayer_SetLightColor(mainLayer, &color);
            SceneLayer_SetLightPos(mainLayer, &direction);
            SceneLayer_SetLightColor(skyLayer, &color);
            SceneLayer_SetLightPos(skyLayer, &direction);
            SceneLayer_SetLightColor(farLayer, &color);
            SceneLayer_SetLightPos(farLayer, &direction);
            SceneLayer_SetLightColor(effectLayer, &color);
            SceneLayer_SetLightPos(effectLayer, &direction);
            SceneLayer_SetLightColor(shadowLayer, &color);
            SceneLayer_SetLightPos(shadowLayer, &direction);
        }
        if (nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
            ResAnmCamera camera;
            CameraAnmResult result;

            camera.data = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
            GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, 0.0f);
            for (s32 i = 0; i < 4; i++) {
                void *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
                void *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
                void *farLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
                void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
                void *shadowLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

                SceneLayer_SetFar(mainLayer, 0.1f * result.farZ);
                SceneLayer_SetFar(farLayer, 0.1f * result.farZ);
                SceneLayer_SetFar(effectLayer, 0.1f * result.farZ);
                SceneLayer_SetFar(shadowLayer, 0.1f * result.farZ);
                SceneLayer_SetNear(mainLayer, 0.1f);
                SceneLayer_SetNear(farLayer, 0.1f);
                SceneLayer_SetNear(effectLayer, 0.1f);
                SceneLayer_SetNear(shadowLayer, 0.1f);
            }
        }

        s32 hasFog = 0;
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
                    fog.SetZ(0.1f * result.startZ, 0.1f * result.endZ);
                    fog.SetFogColor(result.color);
                }
                {
                    Fog fog(SceneManager_GetLayerFog(manager, 6, i));

                    fog.SetFogType(result.type);
                    fog.SetZ(0.1f * result.startZ, 0.1f * result.endZ);
                    fog.SetFogColor(result.color);
                }
                hasFog = 1;
            }
        }
        if (!hasFog) {
            void *manager = g_sceneManager;

            for (s32 i = 0; i < 32; i++) {
                {
                    Fog fog(SceneManager_GetLayerFog(manager, 10, i));
                    fog.SetFogType(0);
                }
                {
                    Fog fog(SceneManager_GetLayerFog(manager, 6, i));
                    fog.SetFogType(0);
                }
            }
        }
    }
    if (self->hasLightColor) {
        GXColor color;

        color.a = 255;
        color.r = self->ambientColor[0];
        color.g = self->ambientColor[1];
        color.b = self->ambientColor[2];
        SceneLayer_SetAmbientColor(mainLayer, &color);
    }
}
}
#pragma cplusplus reset
