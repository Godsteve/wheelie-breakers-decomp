/* game/engine/system_scene_layer__8001C510.c: SceneLayer_UpdateCamera. Belongs to game/engine/system_scene_layer.c, kept apart because its declarations differ from its neighbours'. */
/* 8001C510 size 0x18C proven: look-at, perspective or ortho into g3d camera */
#include "wb/engine.h"

/* nw4r::g3d::Camera, a handle */
typedef struct Camera { void *data; } Camera;
typedef enum PostureType { POSTURE_LOOKAT, POSTURE_ROTATE, POSTURE_AIM } PostureType;
typedef struct PostureInfo {
    PostureType type; /* 0x00 */
    Vec3f up; /* 0x04 */
    Vec3f target; /* 0x10 */
    Vec3f rotate; /* 0x1C */
    f32 twist; /* 0x28 */
} PostureInfo;
void SetCurrentCamera__Q34nw4r3g3d7ScnRootFi(void *self, s32 index);
void *GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(void *self);
void SetPosition__Q34nw4r3g3d6CameraFRCQ34nw4r4math4VEC3(Camera *self, const Vec3f *pos);
void SetPosture__Q34nw4r3g3d6CameraFRCQ44nw4r3g3d6Camera11PostureInfo(Camera *self, const PostureInfo *info);
void SetOrtho__Q34nw4r3g3d6CameraFffffff(Camera *self, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
void SetPerspective__Q34nw4r3g3d6CameraFffff(Camera *self, f32 fovy, f32 aspect, f32 nearZ, f32 farZ);
void SetViewport__Q34nw4r3g3d6CameraFffff(Camera *self, f32 x, f32 y, f32 width, f32 height);
void nw4r_g3d_Camera_SetScissor(Camera *self, u32 x, u32 y, u32 width, u32 height);

/* hands the camera values of the layer to its nw4r camera */
void SceneLayer_UpdateCamera(SceneLayer *self) {
    PostureInfo info;
    Camera camera;

    SetCurrentCamera__Q34nw4r3g3d7ScnRootFi(self->scnRoot, self->cameraIndex);
    camera.data = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
    SetPosition__Q34nw4r3g3d6CameraFRCQ34nw4r4math4VEC3(&camera, &self->cameraPos);
    info.target.x = self->cameraTarget.x;
    info.target.y = self->cameraTarget.y;
    info.target.z = self->cameraTarget.z;
    if (self->useTwist) {
        info.type = POSTURE_AIM;
        info.twist = self->twist;
    } else {
        info.type = POSTURE_LOOKAT;
        info.up.x = self->cameraUp.x;
        info.up.y = self->cameraUp.y;
        info.up.z = self->cameraUp.z;
    }
    SetPosture__Q34nw4r3g3d6CameraFRCQ44nw4r3g3d6Camera11PostureInfo(&camera, &info);
    if (self->ortho) {
        SetOrtho__Q34nw4r3g3d6CameraFffffff(&camera, self->orthoHeight / 2.0f, -self->orthoHeight / 2.0f,
                                           -self->orthoWidth / 2.0f, self->orthoWidth / 2.0f, self->nearZ, self->farZ);
    } else {
        SetPerspective__Q34nw4r3g3d6CameraFffff(&camera, self->fovy, self->aspect, self->nearZ, self->farZ);
    }
    SetViewport__Q34nw4r3g3d6CameraFffff(&camera, self->viewportX, self->viewportY, self->viewportW, self->viewportH);
    nw4r_g3d_Camera_SetScissor(&camera, self->scissorX, self->scissorY, self->scissorW, self->scissorH);
}
