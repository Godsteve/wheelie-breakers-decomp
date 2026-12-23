/* game/menu/race_race_camera_replay__80114154.c: CRaceCameraReplay_UpdateFollow. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 80114154 size 0x578 tested: second box camera type | live: off: camera stays where it was put; on: it moves beside the driving racer along its line (type 1) */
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
    VEC3 cameraEnd;             /* 0x3C */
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

Mtx34 Racer_GetMtx(ReplayRacer *racer);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
VEC3 RaceMonster_GetCenterPosition(void *monster);
f32 Vec3_Length(VEC3 v);
f32 AtanFIdx__Q24nw4r4mathFf(f32 x);
s32 CRaceCameraReplay_IsInBox(ReplayCamera *self, s32 box, const VEC3 *pos);

static inline VEC3 ReplayRacer_GetPos(const ReplayRacer *racer) {
    return racer->pos;
}

static inline f32 AtanDeg(f32 x) {
    return 180.0f * (AtanFIdx__Q24nw4r4mathFf(x) * (2.0f * 3.1415927f / 256.0f)) / 3.1415927f;
}

/* Replay camera type 1: moves on the line between the two camera places of the box, staying next to the racer,
 * and zooms with the distance. Ends the shot when the racer leaves the box. */
void CRaceCameraReplay_UpdateFollow(ReplayCamera *self) {
    f32 distance;

    self->target = ReplayRacer_GetPos(self->racer);
    /* look at the middle between racer and monster, or a little above the racer */
    if (self->hasMonster) {
        VEC3 center = RaceMonster_GetCenterPosition(self->racer->monster);

        self->target = self->target * 0.5f + center * 0.5f;
    } else {
        self->target.y += 0.4f;
    }
    /* the camera moves on a line: the point next to the target */
    VEC3 direction = self->boxes[self->boxIndex].cameraEnd - self->boxes[self->boxIndex].cameraPos;
    VEC3 toTarget = self->target - self->boxes[self->boxIndex].cameraPos;
    f32 length = Vec3_Length(direction);

    /* direction of the line; a line without length gets any direction */
    if (length < 0.001f) {
        direction = VEC3(0.0f, 0.0f, 1.0f);
    } else {
        direction = Vec3_Normalize(direction);
    }
    /* point of the line that is nearest to the target, limited to both ends */
    f32 along = Vec3_Dot(direction, toTarget);
    VEC3 eye;

    if (along < 0.0f) {
        eye = self->boxes[self->boxIndex].cameraPos;
    } else if (along > length) {
        eye = self->boxes[self->boxIndex].cameraEnd;
    } else {
        eye = self->boxes[self->boxIndex].cameraPos + direction * along;
    }
    /* new shot: jump there; later move by at most 1.5 units per frame */
    if (self->isNewBox) {
        self->isNewBox = 0;
        self->eye = eye;
    } else {
        direction = eye - self->eye;
        if (Vec3_Length(direction) > 1.5f) {
            self->eye += Vec3_Normalize(direction) * 1.5f;
        } else {
            self->eye = eye;
        }
    }
    /* camera and target at the same place: look a bit ahead of the bike */
    distance = Vec3_Length(self->target - self->eye);
    if (distance < 0.01f) {
        Mtx34 mtx = Racer_GetMtx(self->racer);

        self->target += Mtx34_GetAxisZ(&mtx);
        Mtx34_dtor(&mtx, -1);
    }
    /* view angle: 50 degrees without automatic zoom or when close, 5 when very far */
    if (!self->unkA1) {
        self->fov = 50.0f;
    } else if (distance < 5.0f) {
        self->fov = 50.0f;
    } else if (distance > 500.0f) {
        self->fov = 5.0f;
    } else {
        /* otherwise so that about 12 units fit in the picture */
        f32 ratio = 12.0f / distance;
        f32 fov;

        if (ratio < 1.0f) {
            fov = AtanDeg(ratio);
        } else {
            fov = 50.0f;
        }
        /* new shot: take it at once; later change by at most 1 degree per frame */
        if (self->fov < 0.0f) {
            self->fov = fov;
        } else {
            f32 step = fov - self->fov;

            if (step > 1.0f) {
                step = 1.0f;
            } else if (step < -1.0f) {
                step = -1.0f;
            }
            self->fov += step;
        }
    }
    VEC3 pos = self->racer->pos;
    /* racer has left the box: end this shot */
    if (!CRaceCameraReplay_IsInBox(self, self->boxIndex, &pos)) {
        self->frame = 0;
    }
}
}
#pragma cplusplus reset
