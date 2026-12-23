/* game/menu/race_course_light_glare__80123D78.c: CourseLightGlare_Draw. Belongs to game/menu/race_course_light_glare.c, kept apart because its declarations differ from its neighbours'. */
/* 80123D78 size 0x3BC tested: projects a point per view, fades and turns the model when it is on screen | live: only called when Stage+2920 is set (no tested course does). Set by hand and the layer flag 0x20 kept clear: a bright w */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
/* glare of a light on the course */
typedef struct CourseLightGlare {
    void *model;
    s32 viewCount;              /* 0x04 */
    VEC3 lightPos;              /* 0x08: position of the light in the course */
} CourseLightGlare;

typedef struct SceneLayer {
    u8 unk0[0xF8];
    s32 drawOrder;              /* 0xF8 */
} SceneLayer;

struct Mtx44 { f32 m[4][4]; };

extern void *g_sceneManager;
SceneLayer *SceneManager_GetLayer(void *self, s32 index);
void SceneLayer_GetViewMtx(SceneLayer *self, Mtx34 *out);
void SceneLayer_GetProjMtx(SceneLayer *self, Mtx44 *out);
void SceneLayer_SetCameraPos(SceneLayer *self, VEC3 pos);
void SceneLayer_SetFlags(SceneLayer *self, u32 flags);
void SceneLayer_ClearFlags(SceneLayer *self, u32 flags);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 &in);
void PSMTX44MultVec(const Mtx44 *mtx, const VEC3 *in, VEC3 *out);
void Mtx34_SetRotXYZRadV(Mtx34 *self, const VEC3 &radians);
void Mtx34_Identity(Mtx34 *self);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);
double acos(double x);
double sin(double x);
double cos(double x);

/* one camera per view turns with the light, so that the glare model moves over the screen */
void CourseLightGlare_Draw(CourseLightGlare *self) {
    s32 i;

    for (i = 0; i < self->viewCount; i++) {
        SceneLayer *view = SceneManager_GetLayer(g_sceneManager, i + 2);
        SceneLayer *glare = SceneManager_GetLayer(g_sceneManager, i + 0x18);
        Mtx34 viewMtx;

        Mtx34_ctor(&viewMtx);
        SceneLayer_GetViewMtx(view, &viewMtx);
        VEC3 pos = Mtx34_MultVec(&viewMtx, self->lightPos);
        s32 isVisible = 0;

        if (pos.z < 0.0f) {
            Mtx44 projMtx;
            VEC3 screen;

            SceneLayer_GetProjMtx(view, &projMtx);
            PSMTX44MultVec(&projMtx, &pos, &screen);
            f32 x = screen.x;
            f32 y = screen.y;
            f32 z = screen.z;
            if (x >= -1.0f && x <= 1.0f && z >= 0.0f && y >= -1.0f && y <= 1.0f) {
                f32 angle = acos(40.0f * x / 45.0f);
                f32 radius = 45.0f * (f32)sin(angle);

                if (angle >= 0.0f) {
                    angle = 1.5707964f - angle;
                } else {
                    angle = -1.5707964f - angle;
                }
                Mtx34 rotMtx;

                Mtx34_ctor(&rotMtx);
                Mtx34_SetRotXYZRadV(&rotMtx, VEC3(0.0f, angle, 0.0f));
                VEC3 eye = Mtx34_MultVec(&rotMtx, VEC3(0.0f, 0.0f, 1.0f)) * 60.0f;
                f32 height = 22.5f * y / radius;

                if (height > 1.0f) {
                    height = 1.0f;
                } else if (height < -1.0f) {
                    height = -1.0f;
                }
                angle = acos(height);
                if (angle >= 0.0f) {
                    angle = 1.5707964f - angle;
                } else {
                    angle = -1.5707964f - angle;
                }
                f32 scale = cos(angle);
                eye = eye * scale;
                eye.y = 60.0f * (f32)sin(angle);
                SceneLayer_SetCameraPos(glare, eye);
                isVisible = 1;
                if (i > 0) {
                    glare->drawOrder++;
                }
                Mtx34_dtor(&rotMtx, -1);
            }
        }
        if (isVisible) {
            SceneLayer_ClearFlags(glare, 0x20);
        } else {
            SceneLayer_SetFlags(glare, 0x20);
        }
        Mtx34_dtor(&viewMtx, -1);
    }
    {
        SceneLayer *layer = SceneManager_GetLayer(g_sceneManager, 0x18);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_Identity(&mtx);
        Model_DrawMtx(self->model, layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
