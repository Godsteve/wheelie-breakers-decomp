/* game/menu/race_race_camera_summon__80120974.c: CRaceCameraSummon_UpdateAnim. Belongs to game/menu/race_race_camera_summon.c, kept apart because its declarations differ from its neighbours'. */
/* 80120974 size 0x524 proven: AnmScn Cam_Summon_L_%02d relative to racer matrix */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
typedef struct SummonRacer {
    u8 unk0[0x14];
    void *monster;              /* 0x14 */
} SummonRacer;

/* base class of all race cameras */
class RaceCamera {
public:
    virtual void Reset();       /* 0x08 */
    virtual void Update();      /* 0x0C */

    void *stage;
    SummonRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    VEC3 up;                    /* 0x24 */
    f32 fov;                    /* 0x30 */
};

typedef struct SummonCamera {
    void *vtable;
    void *stage;
    SummonRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    VEC3 up;                    /* 0x24 */
    f32 fov;                    /* 0x30 */
    u8 unk34[0x14];
    void *res;                  /* 0x48 */
    RaceCamera *fallback;       /* 0x4C: used when both animations are blocked by the course */
    s32 frame;                  /* 0x50 */
    s32 type;                   /* 0x54 */
} SummonCamera;

/* collision query, in units of the collision mesh (ten per metre) */
typedef struct StageHit {
    VEC3 start;
    VEC3 end;                   /* 0x0C */
    s32 mask;                   /* 0x18 */
    s32 unk1C;                  /* 0x1C */
    u8 unk20[0x24];
    s32 unk44;                  /* 0x44 */
} StageHit;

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
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
ResAnmCamera nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
ResAnmScn G3dResource_GetResAnmScnByName(void *self, const char *name);
s32 sprintf(char *buffer, const char *format, ...);
Mtx34 Racer_GetMtx(SummonRacer *racer);
Mtx34 RaceMonster_GetMtx(void *monster);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *in);
s32 Stage_CheckHit(void *stage, StageHit *hit);
extern const s32 sSummonCameraNumbers[];

static inline void UseMonsterMtx(Mtx34 *mtx, void *monster) {
    Mtx34 monsterMtx = RaceMonster_GetMtx(monster);

    *mtx = monsterMtx;
    Mtx34_dtor(&monsterMtx, -1);
}

/* Moves the summon camera to the present frame of its camera animation, which is placed relative to the
 * monster, or to the racer when there is no monster. If the course is in the way, the version from the other
 * side is tried, and then the fallback camera. */
void CRaceCameraSummon_UpdateAnim(SummonCamera *self) {
    Mtx34 mtx = Racer_GetMtx(self->racer);

    if (self->racer->monster != NULL) {
        UseMonsterMtx(&mtx, self->racer->monster);
    }
    VEC3 pos = Mtx34_GetTrans(&mtx);
    char name[0x20];
    VEC3 eye;
    VEC3 target;
    f32 fovy;

    /* first the version from the left */
    sprintf(name, "Cam_Summon_L_%02d", sSummonCameraNumbers[self->type]);
    {
        ResAnmScn scene = G3dResource_GetResAnmScnByName(self->res, name);

        if (scene.data != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
            ResAnmCamera camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
            CameraAnmResult result;

            GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->frame);
            eye = *(VEC3 *)&result.pos;
            /* the animation uses tenths of a metre */
            eye *= 0.1f;
            target = result.target;
            target *= 0.1f;
            fovy = result.fovy;
        }
    }
    /* from the space of the monster into the world */
    self->eye = Mtx34_MultVec(&mtx, &eye);
    self->target = Mtx34_MultVec(&mtx, &target);
    self->fov = fovy;
    s32 isHit = 0;
    {
        StageHit hit;

        /* is a wall between the monster and the camera? The course data is in tenths of a metre */
        hit.start = pos * 10.0f;
        hit.end = self->eye * 10.0f;
        hit.mask = 2;
        hit.unk1C = 0;
        hit.unk44 = 0;
        if (Stage_CheckHit(self->stage, &hit)) {
            isHit = 1;
        }
    }
    if (isHit) {
        /* blocked: try the version from the right */
        sprintf(name, "Cam_Summon_R_%02d", sSummonCameraNumbers[self->type]);
        ResAnmScn scene = G3dResource_GetResAnmScnByName(self->res, name);

        if (scene.data != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
            ResAnmCamera camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
            CameraAnmResult result;

            GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->frame);
            eye = *(VEC3 *)&result.pos;
            eye *= 0.1f;
            target = result.target;
            target *= 0.1f;
            fovy = result.fovy;
        }
    }
    self->eye = Mtx34_MultVec(&mtx, &eye);
    self->target = Mtx34_MultVec(&mtx, &target);
    self->fov = fovy;
    isHit = 0;
    {
        StageHit hit;

        hit.start = pos * 10.0f;
        hit.end = self->eye * 10.0f;
        hit.mask = 2;
        hit.unk1C = 0;
        hit.unk44 = 0;
        if (Stage_CheckHit(self->stage, &hit)) {
            isHit = 1;
        }
    }
    if (isHit) {
        /* blocked as well: use the values of another camera */
        self->fallback->Update();
        RaceCamera *fallback = self->fallback;
        self->eye = fallback->eye;
        self->target = fallback->target;
        self->fov = fallback->fov;
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
