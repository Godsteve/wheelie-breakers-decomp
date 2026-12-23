/* game/race1/race_race_monster.c  0x8006CC08-0x8006CCEC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 8006CC08 size 0xE4 likely: finds the ScnRoot camera and returns 1 beyond distance 70 | live: ran only where expected */
#pragma cplusplus on
extern "C" {
f32 PSVECSquareDistance(RaceVec3 *a, RaceVec3 *b);
void GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(void **camera, RaceVec3 *pos);
void *GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(void *scnRoot);
extern u32 nw4r_g3d_ScnRoot_typeObj[];
}

/* nw4r::g3d::G3dObj */
class G3dObj {
public:
    virtual s32 IsDerivedFrom(u32 **type);

    G3dObj *parent; /* 0x4 */
    u8 unk8[0x34];
    f32 mtx[3][4]; /* 0x3C */
};

/* Chooses the detail level of a monster model while it is drawn: returns 1 (far) or 0 (near). */
extern "C" s32 RaceMonster_LodCallback(G3dObj *scnObj) {
    f32 x;
    f32 y;
    void *camera;
    u32 *type;
    s32 isScnRoot;
    RaceVec3 pos;
    RaceVec3 cameraPos;

    const f32 z = scnObj->mtx[2][3];

    y = scnObj->mtx[1][3];
    x = scnObj->mtx[0][3];
    pos.x = x;
    pos.y = y;
    pos.z = z;
    /* Go up to the root of the scene, which knows the current camera. */
    while (scnObj->parent != NULL) {
        scnObj = scnObj->parent;
    }
    isScnRoot = 0;
    if (scnObj != NULL) {
        type = nw4r_g3d_ScnRoot_typeObj;
        if (scnObj->IsDerivedFrom(&type)) {
            isScnRoot = 1;
        }
    }
    camera = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(isScnRoot ? scnObj : NULL);
    GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(&camera, &cameraPos);
    /* The value 70 is a squared distance, so the change is at about 8.4 units. */
    if (PSVECSquareDistance(&cameraPos, &pos) > 70.0f) {
        return 1;
    }
    return 0;
}
#pragma cplusplus reset
