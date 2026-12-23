/* game/engine/system_scene_layer__8001C69C.c: SceneLayer_UpdateLights. Belongs to game/engine/system_scene_layer.c, kept apart because its declarations differ from its neighbours'. */
/* 8001C69C size 0x12C proven: writes light objects of the ScnRoot */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct Color8 { u8 r, g, b, a; };
struct LightSet {
    LightSet() {}
    LightSet(const LightSet &other) {
        scnRoot = other.scnRoot;
        data = other.data;
    }

    void *scnRoot;
    void *data;
};
struct SceneLightView {
    u8 unk0[0x6C];
    Color8 lightColor; /* 0x6C */
    VEC3 lightPos; /* 0x70 */
    Color8 ambientColor; /* 0x7C */
    u8 unk80[0x70];
    void *scnRoot; /* 0xF0 */
};
LightSet GetLightSet__Q34nw4r3g3d7ScnRootFi(void *scnRoot, int id);
void *GetLightObj__Q34nw4r3g3d8LightSetFUl(LightSet *self, u32 index);
Color8 *GetAmbLightObj__Q34nw4r3g3d8LightSetFv(LightSet *self);
void SelectAmbLightObj__Q34nw4r3g3d8LightSetFi(LightSet *self, int id);
void InitLightColor__Q34nw4r3g3d8LightObjF8_GXColor(void *light, Color8 color);
void InitLightPos__Q34nw4r3g3d8LightObjFfff(void *light, f32 x, f32 y, f32 z);
void nw4r_g3d_LightObj_InitLightDir(void *light, f32 x, f32 y, f32 z);

/* passes the layer's light and ambient colour to light set 0 of its scene */
void SceneLayer_UpdateLights(SceneLightView *self) {
    LightSet lightSet = GetLightSet__Q34nw4r3g3d7ScnRootFi(self->scnRoot, 0);
    void *light = GetLightObj__Q34nw4r3g3d8LightSetFUl(&lightSet, 0);

    if (light != NULL) {
        InitLightColor__Q34nw4r3g3d8LightObjF8_GXColor(light, self->lightColor);
        VEC3 pos = self->lightPos * 1000000.0f;
        InitLightPos__Q34nw4r3g3d8LightObjFfff(light, pos.x, pos.y, pos.z);
        pos = self->lightPos * -1.0f;
        nw4r_g3d_LightObj_InitLightDir(light, pos.x, pos.y, pos.z);
    }
    Color8 *ambient = GetAmbLightObj__Q34nw4r3g3d8LightSetFv(&lightSet);
    if (ambient != NULL) {
        *ambient = self->ambientColor;
    } else {
        SelectAmbLightObj__Q34nw4r3g3d8LightSetFi(&lightSet, 0);
    }
}
}
#pragma cplusplus reset
