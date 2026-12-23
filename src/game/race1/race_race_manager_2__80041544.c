/* game/race1/race_race_manager_2__80041544.c: RaceManager_WorldToScreen. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80041544 size 0x188 tested: projects a world point with the view of a screen | live: off: attack/defence label above the monster gone */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 { f32 m[3][4]; };
struct Mtx44 { f32 m[4][4]; };
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void *Mtx34_ctor(Mtx34 *mtx);
void *Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
VEC3 Mtx34_MultVec(const Mtx34 *mtx, const VEC3 *in);
void PSMTX44MultVec(const Mtx44 *mtx, const VEC3 *in, VEC3 *out);
void SceneLayer_GetViewMtx(void *layer, Mtx34 *out);
void SceneLayer_GetProjMtx(void *layer, Mtx44 *out);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);

/* Screen position of a world position in a player's view: x and z, y stays 0. Returns 0 behind the camera. */
s32 RaceManager_WorldToScreen(RaceManager *self, s16 view, const VEC3 *position, VEC3 *out) {
    void *layer = SceneManager_GetLayer(g_sceneManager, view + 10);
    Mtx34 viewMtx;
    Mtx44 projMtx;

    Mtx34_ctor(&viewMtx);
    SceneLayer_GetViewMtx(layer, &viewMtx);
    VEC3 viewPos = Mtx34_MultVec(&viewMtx, position);
    if (viewPos.z >= 0.0f) {
        Mtx34_dtor(&viewMtx, -1);
        return 0;
    }
    SceneLayer_GetProjMtx(layer, &projMtx);
    VEC3 clipPos;
    PSMTX44MultVec(&projMtx, &viewPos, &clipPos);
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(layer, &x, &y, &width, &height);
    width /= 2;
    height /= 2;
    out->x = clipPos.x * width + (x + width);
    out->y = 0.0f;
    out->z = -(clipPos.y * height - (y + height));
    Mtx34_dtor(&viewMtx, -1);
    return 1;
}
}
#pragma cplusplus reset
