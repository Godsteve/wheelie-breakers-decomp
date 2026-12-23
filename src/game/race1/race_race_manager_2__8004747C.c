/* game/race1/race_race_manager_2__8004747C.c: RaceManager_UpdateIntroCamera. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8004747C size 0x318 tested: copies camera data of c01_Start_Cam animation to the view | live: off: camera points to the sky in the VS intro */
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
/* CLwGraphics */
typedef struct Graphics {
    u8 unk0[0x18];
    u8 wide; /* 0x18 16:9 picture */
} Graphics;
extern "C" {
extern void *g_sceneManager;
extern Graphics *g_graphics;
extern const char sStartCamNames[][0x20];
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_SetFovy(void *self, f32 fovy);
void SceneLayer_SetLightColor(void *self, const Color *color);
void SceneLayer_SetLightPos(void *self, const VEC3 *pos);
void *G3dResource_GetResAnmScnByName(G3dResource *self, const char *name);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(ResAnmScn *self, ResAnmScn target);
void *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
s32 HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmLight_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(const ResAnmLight *self, LightAnmResult *result, f32 frame);
void Mtx34_SetRotXYZRadV(Mtx34 *self, const VEC3 &radians);

/* camera and light of the intro come from its scene animation; the light turns with the racer (angle in radians) */
void RaceManager_UpdateIntroCamera(RaceManager *self, f32 frame, f32 angle) {
    if (self->introAnimNo >= 0) {
        void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
        void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
        void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        ResAnmScn scene;

        scene.data = G3dResource_GetResAnmScnByName(self->resource5C, sStartCamNames[self->introAnimNo]);
        if (scene.data != NULL) {
            if (nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
                CameraAnmResult result;
                ResAnmCamera camera;

                Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&scene, scene);
                camera.data = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
                GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, frame);

                VEC3 pos = result.pos;
                VEC3 target = result.target;
                f32 fovy = result.fovy;
                f32 aspect = 4.0f / 3.0f;
                if (g_graphics->wide) {
                    aspect = 16.0f / 9.0f;
                }
                fovy *= result.aspect / aspect;
                self->cameraPos.x = pos.x;
                self->cameraPos.y = pos.y;
                self->cameraPos.z = pos.z;
                self->cameraTarget.x = target.x;
                self->cameraTarget.y = target.y;
                self->cameraTarget.z = target.z;
                SceneLayer_SetFovy(mainLayer, fovy);
                SceneLayer_SetFovy(farLayer, fovy);
                SceneLayer_SetFovy(effectLayer, fovy);
                SceneLayer_SetFovy(skyLayer, fovy);
            }
            if (HasResAnmLight__Q34nw4r3g3d9ResAnmScnCFv(&scene)) {
                ResAnmLight light;

                light.data = nw4r_g3d_ResAnmScn_GetResAnmLight_idx(&scene, 0);
                LightAnmResult result;
                GetAnmResult__Q34nw4r3g3d11ResAnmLightCFPQ34nw4r3g3d14LightAnmResultf(&light, &result, frame);

                Color color = result.color;
                VEC3 direction = Vec3_Normalize(result.pos - result.aim);
                Mtx34 rot;
                Mtx34_ctor(&rot);
                Mtx34_SetRotXYZRadV(&rot, VEC3(0.0f, angle, 0.0f));
                direction = Mtx34_MultVec(&rot, &direction);
                SceneLayer_SetLightColor(mainLayer, &color);
                SceneLayer_SetLightPos(mainLayer, &direction);
                SceneLayer_SetLightColor(skyLayer, &color);
                SceneLayer_SetLightPos(skyLayer, &direction);
                SceneLayer_SetLightColor(farLayer, &color);
                SceneLayer_SetLightPos(farLayer, &direction);
                SceneLayer_SetLightColor(effectLayer, &color);
                SceneLayer_SetLightPos(effectLayer, &direction);
                Mtx34_dtor(&rot, -1);
            }
        }
    }
}
}
#pragma cplusplus reset
