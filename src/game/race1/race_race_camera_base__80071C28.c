/* game/race1/race_race_camera_base__80071C28.c: CRaceCameraBase_ApplyToScreens. Belongs to game/race1/race_race_camera_base.c, kept apart because its declarations differ from its neighbours'. */
/* 80071C28 size 0x35C tested: copies position, target, up, angle to five screens | live: off: picture of the camera frozen */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#define WB_VEC3_REVERSED
#include "wb/vec_r3d.h"
extern "C" {
struct SceneLayer;
struct CameraVec {
    u8 unk0[0xC];
    VEC3 pos; /* 0x0C */
    VEC3 target; /* 0x18 */
    VEC3 up; /* 0x24 */
    f32 fovy; /* 0x30 */
    f32 twist; /* 0x34 */
    u8 useTwist; /* 0x38 */
};
void SceneLayer_SetCameraPos(SceneLayer *layer, VEC3 pos);
void SceneLayer_SetCameraTarget(SceneLayer *layer, VEC3 target);
void SceneLayer_SetCameraUp(SceneLayer *layer, VEC3 up);
void SceneLayer_SetFovy(SceneLayer *layer, f32 fovy);
void SceneLayer_SetTwist(SceneLayer *layer, f32 twist);
void SceneLayer_SetUseTwist(SceneLayer *layer, s32 useTwist);

/* gives the camera to five layers; the camera of the sky layer turns but stays at the origin */
void CRaceCameraBase_ApplyToScreens(CameraVec *self, SceneLayer *layer0, SceneLayer *layer1, SceneLayer *sky,
                                    SceneLayer *layer3, SceneLayer *layer4) {
    SceneLayer_SetCameraPos(layer0, self->pos);
    SceneLayer_SetCameraTarget(layer0, self->target);
    SceneLayer_SetFovy(layer0, self->fovy);
    SceneLayer_SetTwist(layer0, self->twist);
    SceneLayer_SetUseTwist(layer0, self->useTwist);
    SceneLayer_SetCameraUp(layer0, self->up);

    VEC3 skyPos(0.0f, 0.0f, 0.0f);
    SceneLayer_SetCameraPos(sky, skyPos);
    skyPos = self->target - self->pos;
    SceneLayer_SetCameraTarget(sky, skyPos);
    SceneLayer_SetFovy(sky, self->fovy);
    SceneLayer_SetTwist(sky, self->twist);
    SceneLayer_SetUseTwist(sky, self->useTwist);
    SceneLayer_SetCameraUp(sky, self->up);

    SceneLayer_SetCameraPos(layer1, self->pos);
    SceneLayer_SetCameraTarget(layer1, self->target);
    SceneLayer_SetFovy(layer1, self->fovy);
    SceneLayer_SetTwist(layer1, self->twist);
    SceneLayer_SetUseTwist(layer1, self->useTwist);
    SceneLayer_SetCameraUp(layer1, self->up);

    SceneLayer_SetCameraPos(layer3, self->pos);
    SceneLayer_SetCameraTarget(layer3, self->target);
    SceneLayer_SetFovy(layer3, self->fovy);
    SceneLayer_SetTwist(layer3, self->twist);
    SceneLayer_SetUseTwist(layer3, self->useTwist);
    SceneLayer_SetCameraUp(layer3, self->up);

    SceneLayer_SetCameraPos(layer4, self->pos);
    SceneLayer_SetCameraTarget(layer4, self->target);
    SceneLayer_SetFovy(layer4, self->fovy);
    SceneLayer_SetTwist(layer4, self->twist);
    SceneLayer_SetUseTwist(layer4, self->useTwist);
    SceneLayer_SetCameraUp(layer4, self->up);
}
}
#pragma cplusplus reset
