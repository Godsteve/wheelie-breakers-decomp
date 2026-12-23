/* game/race1/race_bike_wheel__80064A38.c: BikeWheel_CalcTireForce. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 80064A38 size 0xA64 likely: grip force from slip | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
/* tyre and suspension values of one wheel, copied from BikeParam */
struct WheelSpec {
    f32 radius; /* 0x00 */
    VEC3 groundPos; /* 0x04 */
    f32 spring; /* 0x10 */
    f32 boundDamper; /* 0x14 */
    f32 reboundDamper; /* 0x18 */
    f32 staticStroke; /* 0x1C */
    f32 boundLimit; /* 0x20 */
    f32 reboundLimit; /* 0x24 */
    f32 gripMu; /* 0x28 */
    f32 gripPower; /* 0x2C */
    f32 standardLoad; /* 0x30 */
    f32 space; /* 0x34 */
    f32 slipDamper; /* 0x38 */
}; /* size 0x3C */
struct WheelVec {
    WheelSpec spec; /* 0x00 */
    f32 rate; /* 0x3C, 1 / time step */
    f32 turnAngle; /* 0x40 */
    f32 turnSpeed; /* 0x44 */
    VEC3 rayPos; /* 0x48 */
    VEC3 prevPos; /* 0x54 */
    VEC3 up; /* 0x60 */
    VEC3 tireForce; /* 0x6C */
    VEC3 localTireForce; /* 0x78 */
    f32 unk84; /* 0x84, slip smoke */
    VEC3 velocity; /* 0x88 */
    f32 prevSlip; /* 0x94 */
    f32 rayLength; /* 0x98 */
    f32 stroke; /* 0x9C */
    f32 springForce; /* 0xA0 */
    f32 load; /* 0xA4 */
    f32 staticLoad; /* 0xA8 */
    VEC3 localPos; /* 0xAC */
    VEC3 worldPos; /* 0xB8 */
    VEC3 forward; /* 0xC4 */
    RaceMtx mtx; /* 0xD0 */
    RaceMtx prevMtx; /* 0x100 */
    s32 unk130; /* 0x130 */
    f32 unk134; /* 0x134 */
    f32 steer; /* 0x138 */
    u8 grounded; /* 0x13C */
    u8 prevGrounded; /* 0x13D */
    s32 airFrames; /* 0x140 */
    f32 preload; /* 0x144 */
    f32 handlingFactor; /* 0x148 */
    u8 unk14C; /* 0x14C */
    u8 unk14D; /* 0x14D */
    f32 fallHeight; /* 0x150 */
    VEC3 sideForce; /* 0x154 */
    f32 slipLimited; /* 0x160 */
    f32 grip; /* 0x164 */
    f32 slipRate; /* 0x168 */
};
extern "C" {
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetTrans(const RaceMtx *mtx);
VEC3 Mtx34_WorldToLocalPos(const RaceMtx *mtx, const VEC3 *pos);
VEC3 Mtx34_WorldToLocalDir(const RaceMtx *mtx, const VEC3 *dir);
void BikeWheel_CalcContactAxes(const VEC3 *up, const VEC3 *normal, const RaceMtx *mtx, VEC3 *slide, VEC3 *across, VEC3 *axisZ, VEC3 *axisX);
f64 asin(f64 x);
f64 log(f64 x);
f64 fmod(f64 x, f64 y);
f32 SinFIdx__Q24nw4r4mathFf(f32 idx);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}

inline f32 SinRad(f32 rad) {
    return SinFIdx__Q24nw4r4mathFf(40.743664f * rad);
}

inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}

template <class T> inline T Max(T a, T b) {
    return a > b ? a : b;
}

template <class T> inline T Min(T a, T b) {
    return a < b ? a : b;
}

inline f32 Clamp(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    if (high < value) {
        return high;
    }
    return value;
}

static inline f32 ToMeters(f32 kmPerHour) {
    return 1000.0f * kmPerHour / 3600.0f;
}
/* rolls the wheel by the distance that it moved */
static inline void Roll(WheelVec *self, const VEC3 &move) {
    f32 distance = FAbs(move.z);
    if (distance < 0.01f) {
        distance = 0.0f;
    }
    bool forward = 0.0f < move.z;
    self->turnSpeed = distance / self->spec.radius;
    if (!forward) {
        self->turnSpeed *= -1.0f;
    }
    self->turnAngle += self->turnSpeed;
    if (6.2831855f <= self->turnAngle) {
        self->turnAngle = fmod(self->turnAngle, 6.2831854820251465);
    } else if (self->turnAngle < 0.0f) {
        self->turnAngle = 6.2831855f + (f32)fmod(self->turnAngle, 6.2831854820251465);
    }
}

/* force that the tyre gives to the bike: grip against sideways slip, drive and brake, limited by the load */
void BikeWheel_CalcTireForce(WheelVec *self, const RaceMtx *mtx, const VEC3 *up, f32 load, f32 driveTorque, f32 brake) {
    VEC3 pos = Mtx34_GetTrans(mtx);
    const VEC3 *newPos = &pos;

    self->prevPos = self->worldPos;
    if (!self->grounded) {
        self->tireForce = VEC3(0.0f, 0.0f, 0.0f);
        self->localTireForce = VEC3(0.0f, 0.0f, 0.0f);
        self->unk84 *= 0.8f;
        self->prevSlip = 0.0f;
        self->worldPos = pos;
        self->fallHeight = self->prevPos.y - self->worldPos.y;
        Roll(self, VEC3(0.0f, 0.0f, 0.0f));
        self->sideForce = VEC3(0.0f, 0.0f, 0.0f);
        self->grip = 0.0f;
        self->slipLimited = 0.0f;
    } else {
        VEC3 localPos = Mtx34_WorldToLocalPos(&self->prevMtx, newPos);
        VEC3 move = *newPos - self->prevPos;
        VEC3 slide;
        VEC3 across;
        VEC3 axisZ;
        VEC3 axisX;
        VEC3 localMove;
        f32 slipNow;
        f32 standard;
        f32 rolled;
        f32 mu;
        f32 slideSpeed;
        f32 total;
        f32 smoke;
        f32 clamped;
        f32 ratio;
        f32 distance;
        f32 slip;
        f32 stiffness;
        f32 wanted;
        f32 maxForce;
        f32 base;
        f32 force;
        f32 slipSpeed;
        f32 damper;
        f32 limit;

        self->velocity = move * self->rate;
        Vec3_Length(self->velocity);
        BikeWheel_CalcContactAxes(up, &move, mtx, &slide, &across, &axisZ, &axisX);
        self->forward = axisZ;
        localMove = -1.0f * Mtx34_WorldToLocalPos(mtx, &self->prevPos);
        Vec3_Length(localMove);
        distance = FAbs(localMove.z);
        self->worldPos = pos;
        asin(localMove.x / Vec3_Length(move));
        VEC3 dir = Vec3_Normalize(move);
        Vec3_Dot(move, axisZ);

        rolled = FAbs(localMove.z);
        if (rolled <= 0.2f) {
            slip = localMove.x;
        } else {
            slip = 0.2f * localMove.x / rolled;
        }
        limit = 0.2f * SinRad(self->spec.gripPower);
        smoke = Max(0.0f, (FAbs(slip) / limit - 1.2f) / (2.0f - 1.2f));
        clamped = Clamp(slip, -limit, limit);
        slipNow = clamped;
        slipSpeed = self->rate * (clamped - self->prevSlip);
        self->slipRate = clamped / limit;
        if (distance < 0.005f) {
            slipNow = 0.0f;
            slipSpeed = 0.0f;
            if (clamped < 0.001f && clamped > -0.001f) {
                clamped = 0.0f;
            }
        }
        self->slipLimited = slipNow;

        VEC3 drag(0.0f, 0.0f, 0.0f);
        if (4.0f * limit < slip || -(4.0f * limit) > slip) {
            VEC3 back = Vec3_Normalize(self->velocity) * -1.0f;
            drag = back * (10.0f * (FAbs(slip) - 4.0f * limit)) * self->spec.gripMu * load * 0.3f;
        }

        mu = self->spec.gripMu * self->handlingFactor;
        wanted = load * mu;
        standard = self->spec.standardLoad * mu;
        if (wanted < 0.0f) {
            wanted = 0.0f;
        }
        ratio = wanted / standard;
        base = log(1.6f);
        maxForce = standard * ((f32)log(0.6f * ratio + 1.0f) / base);
        self->grip = maxForce;
        if (self->unk14C) {
            maxForce *= 0.7f;
            smoke = 1.0f;
        }
        stiffness = maxForce / limit;
        force = -stiffness * slipNow;
        damper = self->spec.slipDamper * (2.0f * FSqrt(maxForce * stiffness / 9.8f));
        damper *= slipSpeed;
        if (self->unk14D) {
            self->tireForce = axisX * (force + damper);
        } else {
            self->tireForce = VEC3(0.0f, 0.0f, 0.0f);
        }
        self->sideForce = self->tireForce;
        self->prevSlip = slipNow;
        self->tireForce += axisZ * (driveTorque / self->spec.radius);
        slideSpeed = Vec3_Length(slide);
        if (Vec3_Dot(axisZ, slide) < 0.0f) {
            slideSpeed *= -1.0f;
        }
        self->tireForce += axisZ * brake * slideSpeed;

        total = Vec3_Length(self->tireForce);
        if (total > maxForce) {
            f32 sideLength = Vec3_Length(self->sideForce);
            f32 cut = Min(0.0f, 1.0f - (maxForce - (total - sideLength)) / sideLength);
            self->tireForce -= self->sideForce * cut;
            self->sideForce *= 1.0f - cut;
        }
        self->tireForce += drag;
        self->localTireForce = Mtx34_WorldToLocalDir(mtx, &self->tireForce);
        smoke *= 1.0f < FAbs(rolled) / ToMeters(10.0f / self->rate) ? 1.0f : FAbs(rolled) / ToMeters(10.0f / self->rate);
        smoke = Min(smoke, 15.0f);
        self->unk84 = self->unk84 + 0.2f * (smoke - self->unk84);
        Roll(self, localMove);
    }
}
}
#pragma cplusplus reset
