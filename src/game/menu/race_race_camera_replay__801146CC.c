/* game/menu/race_race_camera_replay__801146CC.c: CRaceCameraReplay_UpdateRacer. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 801146CC size 0x2D4 tested: camera attached to racer matrix, ground check | live: type 2: view from the side next to the bike, moves with it; off: camera stays where it was put */
#include "wb/menu.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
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

/* collision query, in units of the collision mesh (ten per metre) */
typedef struct StageHit {
    VEC3 start;
    VEC3 end;                   /* 0x0C */
    s32 mask;                   /* 0x18 */
    s32 unk1C;                  /* 0x1C */
    u8 unk20[0x24];
    s32 unk44;                  /* 0x44 */
} StageHit;
Mtx34 Racer_GetMtx(ReplayRacer *racer);
VEC3 Mtx34_GetAxisX(const Mtx34 *self);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
s32 Stage_CheckHit(void *stage, StageHit *hit);

/* Replay camera type 2: stays beside and a little behind the bike and looks ahead of it. If the course is in
 * the way, the camera changes to the other side. */
void CRaceCameraReplay_UpdateRacer(ReplayCamera *self) {
    StageHit hit;
    VEC3 pos = self->racer->pos;
    Mtx34 frontMtx = Racer_GetMtx(self->racer);
    VEC3 front = Mtx34_GetAxisZ(&frontMtx);

    Mtx34_dtor(&frontMtx, -1);
    Mtx34 rightMtx = Racer_GetMtx(self->racer);
    VEC3 right = Mtx34_GetAxisX(&rightMtx);
    Mtx34_dtor(&rightMtx, -1);
    /* 2 units to the side, 2 behind, half a unit up */
    self->eye = pos + right * 2.0f - front * 2.0f;
    self->eye.y += 0.5f;
    self->target = pos + front * 3.0f;
    self->target.y += 0.5f;
    /* line from bike to camera; the course uses ten times larger numbers */
    hit.start = pos * 10.0f;
    hit.end = self->eye * 10.0f;
    hit.mask = 2;
    hit.unk1C = 0;
    hit.unk44 = 0;
    if (Stage_CheckHit(self->stage, &hit)) {
        /* blocked: use the other side */
        self->eye = pos - right * 2.0f - front * 2.0f;
        self->eye.y += 0.5f;
        self->target = pos + front * 3.0f;
        self->target.y += 0.5f;
    }
    self->fov = 45.0f;
}
}
#pragma cplusplus reset
