/* game/menu/race_race_camera_back_part2.c  0x80124718-0x80124C00. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 80124718 size 0x4E8 proven: smoothed follow with offsets on the racer matrix */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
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
typedef struct CameraRacer {
    u8 unk0[0xE4];
    s32 bodyNode;               /* 0xE4 */
    u8 unkE8[0x344];
    VEC3 pos;                   /* 0x42C */
} CameraRacer;

typedef struct RacerModel {
    void *res;
    void *scnMdl;               /* 0x04 */
} RacerModel;

typedef struct BackCamera {
    void *vtable;
    void *stage;
    CameraRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    VEC3 up;                    /* 0x24 */
    f32 fov;                    /* 0x30 */
    f32 roll;                   /* 0x34 */
    u8 unk38;
    u8 unk39[0xF];
    VEC3 eyeOffset[2];          /* 0x48 */
    VEC3 targetOffset[2];       /* 0x60 */
    VEC3 eyeVelocity;           /* 0x78 */
    VEC3 targetVelocity;        /* 0x84 */
    VEC3 eyeFromRacer;          /* 0x90 */
    VEC3 targetFromRacer;       /* 0x9C */
    u8 reset;                   /* 0xA8 jump to the place at once */
    f32 fovParam;               /* 0xAC */
    VEC3 lastEye;               /* 0xB0 */
    s32 offsetIndex;            /* 0xBC */
} BackCamera;

Mtx34 Racer_GetMatrix3CC(CameraRacer *racer);
RacerModel *Racer_GetModel(CameraRacer *racer, s32 index);
s32 GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(void *self, Mtx34 *out, s32 type, u32 node);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
void Mtx34_SetTransColumn(Mtx34 *self, const VEC3 &trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 &scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetAxisY(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *in);

static f32 sSpring = 0.8f; /* how strongly the camera is pulled to its place */
static f32 sDamping = 0.3f; /* how strongly its speed is braked */

/* new speed of a spring: distance * spring - speed * damping */
static inline f32 Spring(f32 velocity, f32 distance, f32 spring, f32 damping) {
    damping = -damping;
    return distance * spring + velocity * damping;
}
/* the same for x and y; z has no spring */
static inline void Smooth(VEC3 *velocity, const VEC3 *distance) {
    f32 x = Spring(velocity->x, distance->x, sSpring, sDamping);
    f32 y = Spring(velocity->y, distance->y, sSpring, sDamping);
    velocity->x = x;
    velocity->y = y;
}

/* Moves the back camera (mode 6) for one frame. It hangs on one node of the racer's model at a fixed distance;
 * sideways and upwards the eye and the target follow with a spring.
 * Not finished: the two spring formulas copy their constants between the float registers in another way. */
void CRaceCameraBack_UpdateFollow(BackCamera *self) {
    RacerModel *model = Racer_GetModel(self->racer, 0);

    if (model != NULL) {
        /* Go on from the eye of the frame before. */
        self->eye = self->lastEye;
        s32 bodyNode = self->racer->bodyNode;
        Mtx34 mtx = Racer_GetMatrix3CC(self->racer);
        Mtx34 bodyMtx;

        Mtx34_ctor(&bodyMtx);
        /* Position of the node; if the model cannot give it, use the matrix of the racer. */
        if (!GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
                model->scnMdl, &bodyMtx, 1, bodyNode)) {
            bodyMtx = mtx;
        }
        /* Rotation of the racer, position of the node. The offsets are given in units of 10. */
        Mtx34_SetTransColumn(&mtx, Mtx34_GetTrans(&bodyMtx));
        Mtx34_Scale(&mtx, VEC3(10.0f, 10.0f, 10.0f));
        /* After a reset the camera is at its place at once, without the spring. */
        if (self->reset) {
            self->eye = Mtx34_MultVec(&mtx, &self->eyeOffset[self->offsetIndex]);
            self->target = Mtx34_MultVec(&mtx, &self->targetOffset[self->offsetIndex]);
            self->reset = 0;
        }

        /* Work in the space of the racer: where are the eye and the target of the frame before? */
        Mtx34 inverse = mtx;
        Mtx34_Inverse(&inverse);
        VEC3 localEye = Mtx34_MultVec(&inverse, &self->eye);
        VEC3 localTarget = Mtx34_MultVec(&inverse, &self->target);
        VEC3 nextEye;
        VEC3 nextTarget;

        /* Pull the eye to its offset. Forwards and backwards (z) it always has the exact distance. */
        VEC3 distance = self->eyeOffset[self->offsetIndex] - localEye;
        distance.z = 0.0f;
        Smooth(&self->eyeVelocity, &distance);
        nextEye = localEye + self->eyeVelocity;
        nextEye.z = self->eyeOffset[self->offsetIndex].z;

        /* The same for the target. */
        distance = self->targetOffset[self->offsetIndex] - localTarget;
        distance.z = 0.0f;
        Smooth(&self->targetVelocity, &distance);
        nextTarget = localTarget + self->targetVelocity;
        nextTarget.z = self->targetOffset[self->offsetIndex].z;

        /* Back to the space of the course. */
        self->eye = Mtx34_MultVec(&mtx, &nextEye);
        self->target = Mtx34_MultVec(&mtx, &nextTarget);
        self->fov = self->fovParam;
        self->unk38 = 0;
        /* The camera leans with the racer. */
        VEC3 up = Mtx34_GetAxisY(&mtx);
        self->up = up;
        self->lastEye = self->eye;
        /* Keep the distances from the racer. */
        VEC3 pos = self->racer->pos;
        self->eyeFromRacer = self->eye - pos;
        self->targetFromRacer = self->target - pos;
        Mtx34_dtor(&inverse, -1);
        Mtx34_dtor(&bodyMtx, -1);
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
#endif
