/* game/engine/system_scene_layer__8001BDFC.c: SceneLayer_Init. Belongs to game/engine/system_scene_layer.c, kept apart because its declarations differ from its neighbours'. */
/* 8001BDFC size 0x194 proven: default camera, viewport and object array */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct Rgba { u8 r, g, b, a; };
struct SceneLayerView {
    s32 index; /* 0x000 */
    s32 viewportX, viewportY, viewportW, viewportH; /* 0x004 */
    s32 scissorX, scissorY, scissorW, scissorH; /* 0x014 */
    VEC3 cameraPos; /* 0x024 */
    VEC3 cameraTarget; /* 0x030 */
    VEC3 cameraUp; /* 0x03C */
    f32 fovy; /* 0x048 */
    f32 aspect; /* 0x04C */
    f32 nearZ; /* 0x050 */
    f32 farZ; /* 0x054 */
    f32 twist; /* 0x058 */
    u8 useTwist; /* 0x05C */
    u8 ortho; /* 0x05D */
    f32 orthoWidth; /* 0x060 */
    f32 orthoHeight; /* 0x064 */
    s32 cameraIndex; /* 0x068 */
    Rgba lightColor; /* 0x06C */
    VEC3 lightDir; /* 0x070 */
    Rgba ambientColor; /* 0x07C */
    u8 unk80[0x70];
    void *scnRoot; /* 0x0F0 */
    s32 objectMax; /* 0x0F4 */
    s32 objectCount; /* 0x0F8 */
    void **objects; /* 0x0FC */
    u8 unk100[0x4];
    u32 flags; /* 0x104 */
    u8 fadeEnabled; /* 0x108 */
    Rgba fade; /* 0x109 */
};
void *operator_new_array(u32 size, s32 heap);
VEC3 Vec3_Normalize(VEC3 v);
static inline void SetColor(Rgba *self, u8 r, u8 g, u8 b, u8 a) {
    self->a = a;
    self->b = b;
    self->g = g;
    self->r = r;
}

/* default values: perspective camera at z = 20, white light, 640 x 480 */
void SceneLayer_Init(SceneLayerView *self, s32 objectMax) {
    self->objectMax = objectMax;
    self->objects = (void **)operator_new_array(objectMax * sizeof(void *), 0);
    self->cameraPos = VEC3(0.0f, 0.0f, 20.0f);
    self->cameraTarget = VEC3(0.0f, 0.0f, 0.0f);
    self->cameraUp = VEC3(0.0f, 1.0f, 0.0f);
    self->cameraIndex = 0;
    self->fovy = 50.0f;
    self->aspect = 1.3333334f;
    self->nearZ = 0.4f;
    self->farZ = 1000.0f;
    self->twist = 0.0f;
    self->useTwist = 1;
    self->ortho = 0;
    self->orthoWidth = 60.0f;
    self->orthoHeight = 60.0f;
    self->viewportX = 0;
    self->viewportY = 0;
    self->viewportW = 640;
    self->viewportH = 480;
    self->scissorX = 0;
    self->scissorY = 0;
    self->scissorW = 640;
    self->scissorH = 480;
    SetColor(&self->lightColor, 255, 255, 255, 255);
    self->lightDir = Vec3_Normalize(VEC3(1.0f, 1.0f, 1.0f));
    SetColor(&self->ambientColor, 255, 255, 255, 255);
    self->objectCount = 0;
    self->fadeEnabled = 0;
    SetColor(&self->fade, 0, 0, 0, 0);
    self->flags = 0;
}
}
#pragma cplusplus reset
