/* game/menu/race_race_camera_replay__80113968.c: CRaceCameraReplay_UpdateAnim. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 80113968 size 0x1BC proven: AnmScn camera at frame +80 */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
/* Mersenne twister, the "mt19937ar-cok" form: a new state is made when all numbers are used up */
typedef struct Random {
    u32 state[624];             /* 0x000 */
    s32 left;                   /* 0x9C0 */
    s32 isInitialized;
    u32 *next;                  /* 0x9C8 */
    s32 callCount;
} Random;

/* a box on the course with the camera that is used while the racer is inside */
typedef struct ReplayBox {
    VEC3 pos;
    VEC3 min;                   /* 0x0C, in the space of the box */
    VEC3 max;                   /* 0x18 */
    VEC3 rot;                   /* 0x24 */
    VEC3 cameraPos;             /* 0x30 */
    u8 unk3C[0xC];
    s32 mode;                   /* 0x48 */
} ReplayBox;

typedef struct ReplayRacer {
    u8 unk0[0x14];
    void *monster;              /* 0x14 */
    u8 unk18[0x414];
    VEC3 pos;                   /* 0x42C */
} ReplayRacer;

typedef struct ReplayCamera {
    void *vtable;
    void *stage;
    ReplayRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    u8 unk24[0xC];
    f32 fov;                    /* 0x30 in degrees, negative = not set */
    f32 roll;                   /* 0x34 */
    u8 unk38[8];
    f32 areaTime;               /* 0x40 */
    u8 unk44[2];
    u8 unk46;
    u8 unk47[0x31];
    s32 mode;                   /* 0x78 0 animation, other box cameras */
    s32 cameraType;             /* 0x7C 0 fixed, 1 follow, 2 racer, 3 other camera */
    s32 frame;                  /* 0x80 */
    s32 boxIndex;               /* 0x84 */
    u8 isNewBox;                /* 0x88 */
    u8 hasMonster;
    s32 boxCount;               /* 0x8C */
    ReplayBox *boxes;           /* 0x90 */
    void *animRes;              /* 0x94 */
    void *res;                  /* 0x98 */
    void *ownerCamera;          /* 0x9C */
    u8 unkA0;
    u8 unkA1;
    Random random;              /* 0xA4 */
} ReplayCamera;

/* nw4r::g3d */
typedef struct ResAnmScn {
    void *data;
} ResAnmScn;
typedef struct ResAnmCamera {
    void *data;
} ResAnmCamera;
typedef struct CameraAnmResult {
    u32 flags;
    s32 projType;
    _VEC3 pos;                  /* 0x08 */
    f32 aspect;
    f32 near;
    f32 far;
    _VEC3 target;               /* 0x20 */
    f32 twist;
    f32 fovy;                   /* 0x30 */
} CameraAnmResult;
ResAnmScn G3dResource_GetResAnmScnByIndex(void *self, s32 index);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
ResAnmCamera nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_SetFovy(void *layer, f32 fovy);

/* Moves the replay camera along a stored camera animation, one frame per call. Used for the flight over the
 * course. Does nothing but count if the data has no camera. */
void CRaceCameraReplay_UpdateAnim(ReplayCamera *self) {
    ResAnmScn scene = G3dResource_GetResAnmScnByIndex(self->animRes, 0);

    if (scene.data != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
        ResAnmCamera camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
        /* position, target and view angle for this frame; course data is ten times larger (0.1) */
        CameraAnmResult result;

        GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->frame);
        VEC3 pos = *(VEC3 *)&result.pos;
        VEC3 target = result.target;
        f32 fovy = result.fovy;
        self->eye = pos * 0.1f;
        self->target = target * 0.1f;
        /* set the view angle in the four 3D layers */
        void *layer0A = SceneManager_GetLayer(g_sceneManager, 0xA);
        void *layer06 = SceneManager_GetLayer(g_sceneManager, 6);
        void *layer14 = SceneManager_GetLayer(g_sceneManager, 0x14);
        void *layer02 = SceneManager_GetLayer(g_sceneManager, 2);
        SceneLayer_SetFovy(layer0A, fovy);
        SceneLayer_SetFovy(layer06, fovy);
        SceneLayer_SetFovy(layer14, fovy);
        SceneLayer_SetFovy(layer02, fovy);
        self->fov = fovy;
    }
    self->frame++;
}
}
#pragma cplusplus reset
