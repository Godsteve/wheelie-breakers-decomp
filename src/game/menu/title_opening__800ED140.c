/* game/menu/title_opening__800ED140.c: COpening_UpdateScene. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800ED140 size 0x390 proven: samples AnmScn camera/fog at the frame */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct ResAnmScn {
    void *data;
} ResAnmScn;

typedef struct ResAnmCamera {
    void *data;
} ResAnmCamera;

/* nw4r::g3d::CameraAnmResult */
typedef struct CameraAnmResult {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 projType;
    /* 0x08 */ VEC3 pos;
    /* 0x14 */ f32 aspect;
    /* 0x18 */ f32 near;
    /* 0x1C */ f32 far;
    /* 0x20 */ _VEC3 aim;
    /* 0x2C */ f32 twist;
    /* 0x30 */ f32 fovy;
} CameraAnmResult;

typedef struct OpeningCut {
    /* 0x0000 */ u8 unk0[8];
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
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
VEC3 Vec3_Normalize(VEC3 v);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_SetFovy(void *self, f32 fovy);
void SceneLayer_SetCameraPos(void *self, VEC3 pos);
void SceneLayer_SetCameraTarget(void *self, VEC3 target);
void SceneLayer_SetTwist(void *self, f32 twist);
void SceneLayer_SetFar(void *self, f32 distance);
void SceneLayer_SetNear(void *self, f32 distance);

/* The camera of the cut drives three layers. The sky layer gets the same direction, angle of view and twist,
 * but its camera stays at the origin. */
void COpening_UpdateScene(Opening *self, s32 cut) {
    ResAnmScn scene;
    ResAnmCamera camera;
    CameraAnmResult result;

    scene.data = G3dResource_GetResAnmScnByName(self->sceneRes, self->cuts[cut].cameraName);
    if (scene.data != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
        camera.data = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
        GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->frame);

        VEC3 pos = result.pos;
        VEC3 target = result.aim;
        f32 fovy = result.fovy;
        f32 twist = result.twist;
        VEC3 direction = Vec3_Normalize(target - pos);
        void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
        void *backLayer = SceneManager_GetLayer(g_sceneManager, 6);
        void *frontLayer = SceneManager_GetLayer(g_sceneManager, 20);

        SceneLayer_SetFovy(mainLayer, fovy);
        SceneLayer_SetCameraPos(mainLayer, pos);
        SceneLayer_SetCameraTarget(mainLayer, target);
        SceneLayer_SetTwist(mainLayer, twist);
        SceneLayer_SetFar(mainLayer, result.far);
        SceneLayer_SetNear(mainLayer, result.near);
        SceneLayer_SetFovy(backLayer, fovy);
        SceneLayer_SetCameraPos(backLayer, pos);
        SceneLayer_SetCameraTarget(backLayer, target);
        SceneLayer_SetTwist(backLayer, twist);
        SceneLayer_SetFar(backLayer, result.far);
        SceneLayer_SetNear(backLayer, result.near);
        SceneLayer_SetFovy(frontLayer, fovy);
        SceneLayer_SetCameraPos(frontLayer, pos);
        SceneLayer_SetCameraTarget(frontLayer, target);
        SceneLayer_SetTwist(frontLayer, twist);
        SceneLayer_SetFar(frontLayer, result.far);
        SceneLayer_SetNear(frontLayer, result.near);

        void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        VEC3 skyVec(0.0f, 0.0f, 0.0f);

        SceneLayer_SetCameraPos(skyLayer, skyVec);
        skyVec = target - pos;
        SceneLayer_SetCameraTarget(skyLayer, skyVec);
        SceneLayer_SetFovy(skyLayer, fovy);
        SceneLayer_SetTwist(skyLayer, twist);
    }
}
}
#pragma cplusplus reset
