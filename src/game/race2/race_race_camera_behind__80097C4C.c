/* game/race2/race_race_camera_behind__80097C4C.c: CRaceCameraBehind_Update. Belongs to game/race2/race_race_camera_behind.c, kept apart because its declarations differ from its neighbours'. */
/* 80097C4C size 0xEF0 proven: CRaceCameraBehind vtable; follow camera */
#include "wb/race2.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/vec_r3e.h"
struct Mtx34 { f32 m[3][4]; };
struct RacerView {
    u8 unk0[0x42C];
    VEC3 pos;      /* 0x42C */
    VEC3 velocity; /* 0x438 */
};
struct Stage;
/* a line that is tested against the course */
struct HitRay {
    VEC3 start;       /* 0x00 */
    VEC3 end;         /* 0x0C */
    u32 mask;         /* 0x18 */
    s32 ownerId;      /* 0x1C */
    VEC3 hitPos;      /* 0x20 */
    VEC3 hitNormal;   /* 0x2C */
    f32 hitRate;      /* 0x38 */
    u32 hitAttr;      /* 0x3C */
    u8 hit;           /* 0x40 */
    void *lastVertex; /* 0x44 */
}; /* size 0x48 */
/* CRaceCameraBehind */
struct CameraBehind {
    void **vtable;    /* 0x00 */
    Stage *stage;     /* 0x04 */
    RacerView *racer; /* 0x08 */
    VEC3 pos;         /* 0x0C */
    VEC3 lookAt;      /* 0x18 */
    u8 unk24[0x24];
    Mtx34 mtx;        /* 0x48 */
    f32 height;       /* 0x78 */
    f32 distance;     /* 0x7C */
    f32 unk80;        /* 0x80 */
    f32 pitch;        /* 0x84 */
    VEC3 dir;         /* 0x88 */
    VEC3 up;          /* 0x94 */
    f32 pitchSpeed;   /* 0xA0 */
    f32 turnSpeed;    /* 0xA4 */
    VEC3 prevDir;     /* 0xA8 */
    u8 followsRacer;  /* 0xB4 1: looks along the racer, 0: along its velocity */
    s32 blendTimer;   /* 0xB8 frames left of a softer turn after a change of followsRacer */
    u8 looksBack;     /* 0xBC */
    u8 turnsFast;     /* 0xBD */
    u8 isReset;       /* 0xBE */
};
extern "C" {
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *fmt, ...);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
f64 asin(f64 x);
f64 acos(f64 x);
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s16 inCharge);
void Mtx34_Identity(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateX(Mtx34 *self, f32 angle);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
VEC3 Mtx34_GetAxisY(const Mtx34 *self);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
s32 Stage_CheckHit(Stage *self, HitRay *ray);
}
/* math_arithmetic.h: FSqrt with the domain check of the library build the game used */
inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}
inline f32 ArcSinRadians(f32 x) { return asin(x); }
inline f32 ArcCosRadians(f32 x) { return acos(x); }
inline VEC3 operator*(f32 x, const VEC3 &v) {
    VEC3 out;
    VEC3Scale(&out, &v, x);
    return out;
}
struct CMtx34 : Mtx34 {
    CMtx34() { Mtx34_ctor(this); }
    ~CMtx34() { Mtx34_dtor(this, -1); }
};
extern "C" {
CMtx34 Racer_GetHeadingMtx(RacerView *self);
CMtx34 Racer_GetMtx(RacerView *self);

/* Follows the racer: looks along the racer or, when that is too steep, tilts, or turns away from the view, along its
   velocity; turns with a delay and stays in front of the walls. */
void CRaceCameraBehind_Update(CameraBehind *self) {
    VEC3 racerPos = self->racer->pos;
    CMtx34 racerMtx = Racer_GetHeadingMtx(self->racer);
    f32 racerYaw = Atan2Rad(racerMtx.m[0][2], racerMtx.m[2][2]);
    VEC3 velocity = self->racer->velocity;
    VEC3 prevPos = self->pos;

    if (self->isReset) {
        self->up = Mtx34_GetAxisY(&racerMtx);
        self->dir = Mtx34_GetAxisZ(&racerMtx);
        prevPos = racerPos;
        self->isReset = 0;
    }
    VEC3 racerDir = Mtx34_GetAxisZ(&racerMtx);
    VEC3 moveDir = racerDir;
    s32 followsRacer = 1;
    f32 racerPitch = ArcSinRadians(racerDir.y);

    if (racerPitch < -0.785398185f || racerPitch > 0.785398185f) {
        moveDir = velocity;
        moveDir.y = 0.0f;
        if (Vec3_Length(moveDir) < 2.0f) {
            moveDir = racerDir;
        } else {
            moveDir = Vec3_Normalize(moveDir);
            followsRacer = 0;
        }
    }
    f32 pitchDiff = racerPitch - ArcSinRadians(self->dir.y);
    VEC3 racerUp = Mtx34_GetAxisY(&racerMtx);
    f32 upCos = Vec3_Dot(racerUp, self->up);
    upCos = upCos / (Vec3_Length(racerUp) * Vec3_Length(self->up));

    if (followsRacer && upCos < 0.9995f) {
        moveDir = velocity;
        moveDir.y = 0.0f;
        if (Vec3_Length(moveDir) == 0.0f) {
            moveDir = racerDir;
        } else {
            moveDir = Vec3_Normalize(moveDir);
            followsRacer = 0;
        }
    }
    self->up = racerUp;
    f32 dirLength = FSqrt(self->dir.x * self->dir.x + self->dir.z * self->dir.z);
    f32 racerDirLength = FSqrt(racerDir.x * racerDir.x + racerDir.z * racerDir.z);
    racerDir.y = 0.0f;
    racerDir = Vec3_Normalize(racerDir);
    VEC3 viewDir = self->dir;
    f32 viewPitch = ArcSinRadians(viewDir.y);
    viewDir.y = 0.0f;
    viewDir = Vec3_Normalize(viewDir);
    /* viewDir seen from racerDir: x is the sine, z the cosine of the angle between them */
    VEC3 turn;
    turn.y = 0.0f;
    turn.z = racerDir.x * viewDir.x + racerDir.z * viewDir.z;
    turn.x = racerDir.x * viewDir.z - racerDir.z * viewDir.x;
    turn = Vec3_Normalize(turn);
    f32 viewAngle = ArcCosRadians(turn.z);

    if (followsRacer && viewAngle > 0.0872664675f && self->turnsFast == 0) {
        moveDir = velocity;
        moveDir.y = 0.0f;
        if (Vec3_Length(moveDir) == 0.0f) {
            moveDir = racerDir;
        } else {
            moveDir = Vec3_Normalize(moveDir);
            followsRacer = 0;
        }
    }
    VEC3 axisY = Mtx34_GetAxisY(&racerMtx);

    if (followsRacer && axisY.y < 0.5f) {
        moveDir = velocity;
        moveDir.y = 0.0f;
        if (Vec3_Length(moveDir) < 2.0f) {
            moveDir = racerDir;
        } else {
            moveDir = Vec3_Normalize(moveDir);
            followsRacer = 0;
        }
    }
    if (followsRacer) {
        if (self->followsRacer == 0) {
            self->blendTimer = 90;
        }
    } else {
        if (self->followsRacer) {
            self->blendTimer = 90;
        }
    }
    self->followsRacer = followsRacer;

    f32 prevPitch = ArcSinRadians(self->prevDir.y);
    f32 pitchChange = ArcSinRadians(moveDir.y) - prevPitch;
    f32 pitchSpeed = 0.03f * pitchChange - 0.01f * pitchDiff + 0.2f * (self->pitchSpeed - 0.03f * pitchChange);
    moveDir.y = 0.0f;
    self->pitchSpeed = pitchSpeed;
    moveDir = Vec3_Normalize(moveDir);
    VEC3 prevDir = self->prevDir;
    prevDir.y = 0.0f;
    prevDir = Vec3_Normalize(prevDir);
    turn.z = moveDir.x * prevDir.x + moveDir.z * prevDir.z;
    turn.x = moveDir.x * prevDir.z - moveDir.z * prevDir.x;
    turn = Vec3_Normalize(turn);
    f32 angle = ArcCosRadians(turn.z);

    if (turn.x < 0.0f) {
        angle = -angle;
    }
    if (!followsRacer) {
        angle *= 0.5f;
    }
    if (self->blendTimer > 0) {
        angle *= 0.2f + 0.8f * (90 - self->blendTimer) / 90.0f;
        self->blendTimer--;
    }
    f32 turnSpeed;
    if (self->turnsFast) {
        turnSpeed = 0.1f * angle - 0.05f * viewAngle + 0.7f * (self->turnSpeed - 0.1f * angle);
    } else {
        turnSpeed = 0.06f * angle - 0.025f * viewAngle + 0.6f * (self->turnSpeed - 0.06f * angle);
    }
    if (turnSpeed * self->turnSpeed < 0.0f) {
        f32 change = turnSpeed - self->turnSpeed;

        if (change > 0.005f) {
            turnSpeed = 0.005f + self->turnSpeed;
        } else if (change < -0.005f) {
            turnSpeed = self->turnSpeed - 0.005f;
        }
    }
    if (turnSpeed > -0.001f && turnSpeed < 0.001f) {
        turnSpeed = 0.0f;
    }
    self->turnSpeed = turnSpeed;

    CMtx34 turnMtx;
    Mtx34_Identity(&turnMtx);
    Mtx34_RotateY(&turnMtx, turnSpeed);
    VEC3 newDir;
    newDir = Mtx34_MultVec(&turnMtx, &self->prevDir);
    newDir.y += SinRad(pitchSpeed);
    newDir = Vec3_Normalize(newDir);
    Mtx34_RotateY(&turnMtx, turnSpeed);
    VEC3 lookDir;
    lookDir = Mtx34_MultVec(&turnMtx, &self->prevDir);
    lookDir.y += SinRad(pitchSpeed);
    lookDir = Vec3_Normalize(lookDir);
    self->prevDir = newDir;
    f32 pitch = ArcSinRadians(lookDir.y);
    f32 yaw = Atan2Rad(lookDir.x, lookDir.z);

    if (self->looksBack) {
        yaw += 3.14159274f;
        pitch *= -1.0f;
    }
    CMtx34 cameraMtx;
    Mtx34_SetTrans(&cameraMtx, &(racerPos + VEC3(0.0f, self->height, 0.0f)));
    Mtx34_RotateY(&cameraMtx, yaw);
    Mtx34_RotateX(&cameraMtx, self->pitch - pitch);
    self->pos = Mtx34_MultVec(&cameraMtx, &VEC3(0.0f, 0.0f, self->distance));

    for (s32 i = 0; i < 2; i++) {
        HitRay ray;

        ray.start = prevPos * 10.0f;
        ray.end = self->pos * 10.0f;
        ray.mask = 2;
        ray.ownerId = 0;
        ray.lastVertex = NULL;
        if (!Stage_CheckHit(self->stage, &ray)) {
            break;
        }
        VEC3 normal = ray.hitNormal;
        VEC3 hitPos = ray.hitPos * 0.1f;
        normal = Vec3_Normalize(normal);
        f32 offset = -Vec3_Dot(normal, hitPos);
        f32 distance = offset + (normal.x * self->pos.x + normal.y * self->pos.y + normal.z * self->pos.z);
        self->pos = self->pos + normal * (0.1f - distance);
    }
    self->dir = Mtx34_GetAxisZ(&racerMtx);
    if (self->looksBack) {
        self->lookAt = racerPos - 0.25f * Mtx34_GetAxisZ(&Racer_GetMtx(self->racer)) + VEC3(0.0f, self->height, 0.0f);
    } else {
        self->lookAt = racerPos + 0.25f * Mtx34_GetAxisZ(&Racer_GetMtx(self->racer)) + VEC3(0.0f, self->height, 0.0f);
    }
}
}
#pragma cplusplus reset
