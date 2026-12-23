/* lib/libs/middleware_particle_bpc_curve.c  0x801BF8A8-0x801C1D94. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void BpcAlphaCurve_UpdateConst(void);
void BpcAlphaCurve_UpdateMotion(void *arg0, u32 arg1);
void BpcCurve_StepScalar(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3, u32 arg4, u32 arg5);
void BpcCurve_StepVec2(BpcCurve *self, void *arg1, s32 arg2, void *arg3, u32 arg4, u32 arg5);
void BpcCurve_StepVec3(BpcCurve *self, void *arg1, s32 arg2, void *arg3, u32 arg4, u32 arg5);
u32 BpcCurve_WrapClamp(u32 arg0, u32 arg1, u32 arg2);
u32 BpcCurve_WrapMirror(u32 arg0, s32 arg1, u32 arg2);
s32 BpcCurve_WrapOffset(s32 arg0);
u32 BpcCurve_WrapRepeat(u32 arg0, s32 arg1, u32 arg2);
void BpcUvCurve_UpdateConst(void);
void BpcVec3Curve_UpdateConst(void);
extern f32 lbl_803B5E98;

/* 801BF8A8 size 0x3C likely: position in the library object order, behaviour and call structure */
u32 BpcCurve_WrapMirror(u32 arg0, s32 arg1, u32 arg2) {
    u32 temp_r6;
    u32 var_r3;

    var_r3 = arg0;
    temp_r6 = arg2 - arg1;
    if ((var_r3 / temp_r6) & 1) {
        if (var_r3 >= arg2) {
            var_r3 = arg0 % temp_r6;
        }
        return arg2 - var_r3;
    }
    if (var_r3 >= arg2) {
        return arg0 % temp_r6;
    }
    return var_r3;
}

/* 801BF8E4 size 0x1C likely: position in the library object order, behaviour and call structure */
u32 BpcCurve_WrapRepeat(u32 arg0, s32 arg1, u32 arg2) {
    if (arg0 >= arg2) {
        return arg0 % (arg2 - arg1);
    }
    return arg0;
}

/* 801BF900 size 0x20 likely: position in the library object order, behaviour and call structure */
u32 BpcCurve_WrapClamp(u32 arg0, u32 arg1, u32 arg2) {
    if (arg0 < arg1) {
        return arg1;
    }
    if (arg0 > arg2) {
        return arg2;
    }
    return arg0;
}

/* 801BF920 size 0x8 likely: offset by 200 ticks */
s32 BpcCurve_WrapOffset(s32 arg0) {
    return arg0 + 0xC8;
}

/* 801BF928 size 0x54 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Linear interpolation of one number between key a and key b. The result for time goes to out. */
void BpcCurve_LerpScalar(f32 *out, f32 *a, u32 timeA, f32 *b, u32 timeB, u32 time) {
    *out = (time - timeA) * ((*b - *a) / (timeB - timeA)) + *a;
}
#pragma pop

/* 801BF97C size 0x1C likely: position in the library object order, behaviour and call structure */
void BpcCurve_StepScalar(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3, u32 arg4, u32 arg5) {
    f32 var_f0;

    if (arg4 <= arg5) {
        var_f0 = *arg3;
    } else {
        var_f0 = *arg1;
    }
    *arg0 = var_f0;
}

/* 801BF998 size 0x98 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Linear interpolation of a pair of numbers between key a and key b. The result for time goes to out. */
void BpcCurve_LerpVec2(BpcVec2 *out, BpcVec2 *a, u32 timeA, BpcVec2 *b, u32 timeB, u32 time) {
    BpcVec4 step;
    f32 scale = 1.0f / (timeB - timeA);

    step.x = b->x - a->x;
    step.y = b->y - a->y;
    step.x *= scale;
    step.y *= scale;
    step.x *= time - timeA;
    step.y *= time - timeA;
    out->x = step.x + a->x;
    out->y = step.y + a->y;
}
#pragma pop

/* 801BFA30 size 0x30 likely: position in the library object order, behaviour and call structure */
void BpcCurve_StepVec2(BpcCurve *self, void *arg1, s32 arg2, void *arg3, u32 arg4, u32 arg5) {
    if (arg4 <= arg5) {
        M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg3, f32 *, 4);
        return;
    }
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
}

/* 801BFA60 size 0xC0 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
void PSVECSubtract(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);

/* Linear interpolation of a vector between key a and key b. The result for time goes to out. */
void BpcCurve_LerpVec3(BpcVec3 *out, BpcVec3 *a, u32 timeA, BpcVec3 *b, u32 timeB, u32 time) {
    BpcVec3 step;
    f32 scale = 1.0f / (timeB - timeA);

    PSVECSubtract(b, a, &step);
    PSVECScale(&step, &step, scale);
    PSVECScale(&step, &step, time - timeA);
    PSVECAdd(&step, a, out);
}
#pragma pop

/* 801BFB20 size 0x40 likely: position in the library object order, behaviour and call structure */
void BpcCurve_StepVec3(BpcCurve *self, void *arg1, s32 arg2, void *arg3, u32 arg4, u32 arg5) {
    if (arg4 <= arg5) {
        M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg3, f32 *, 4);
        M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(arg3, f32 *, 8);
        return;
    }
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
}

/* 801BFB60 size 0xF0 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a one-number track with keys: start value and direction, each with a random part. Always returns
 * BPC_OK. */
s32 BpcAlphaCurve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    return BPC_OK;
}
#pragma pop

/* 801BFC50 size 0x14C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a one-number track that moves by itself: start value, speed and acceleration, each with a random part.
 * Always returns BPC_OK. */
s32 BpcAlphaCurve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    return BPC_OK;
}
#pragma pop

/* 801BFD9C size 0x94 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant one-number track: the value with a random part. Always returns BPC_OK. */
s32 BpcAlphaCurve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    return BPC_OK;
}
#pragma pop

/* 801BFE30 size 0x38 likely: dispatch on type */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern s32 (*const lbl_802625E4[3])(BpcTrack *self, const BpcTrackDef *def);

/* Starts a one-number track from its definition. The start function is chosen by type: constant, movement or
 * keys. */
s32 BpcAlphaCurve_Init(BpcTrack *self, const BpcTrackDef *def) {
    self->type = def->type;
    self->flags &= ~BPC_FINISHED;
    self->def = def;
    self->age = 0;
    return lbl_802625E4[self->type](self, def);
}
#pragma pop

/* 801BFE68 size 0x1C8 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a two-number track (texture coordinates) with keys: start value and direction, each with a random
 * part. Always returns BPC_OK. */
s32 BpcUvCurve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec2 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = (BpcVec2 *) &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    /* the direction gets the length 1, unless it is zero; the function works on three numbers, so z is included */
    if (velocity->x * velocity->x + velocity->y * velocity->y) {
        PSVECNormalize((BpcVec3 *) velocity, (BpcVec3 *) velocity);
    }
    return BPC_OK;
}
#pragma pop

/* 801C0030 size 0x23C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a two-number track (texture coordinates) that moves by itself: start value, speed and acceleration,
 * each with a random part. Always returns BPC_OK. */
s32 BpcUvCurve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    self->acceleration.y = BPC_RANDOM(def->u.motion.acceleration.y, def->u.motion.accelerationRange.y);
    return BPC_OK;
}
#pragma pop

/* 801C026C size 0xF0 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant two-number track (texture coordinates): the value with a random part. Always returns
 * BPC_OK. */
s32 BpcUvCurve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    return BPC_OK;
}
#pragma pop

/* 801C035C size 0x38 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern s32 (*const lbl_802625F0[3])(BpcTrack *self, const BpcTrackDef *def);

/* Starts a two-number track (texture coordinates) from its definition. The start function is chosen by type:
 * constant, movement or keys. */
s32 BpcUvCurve_Init(BpcTrack *self, const BpcTrackDef *def) {
    self->type = def->type;
    self->flags &= ~BPC_FINISHED;
    self->def = def;
    self->age = 0;
    return lbl_802625F0[self->type](self, def);
}
#pragma pop

/* 801C0394 size 0x268 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

f32 PSVECSquareMag(const BpcVec3 *v);
void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a vector track with keys: start value and direction, each with a random part. Always returns BPC_OK. */
s32 BpcVec3Curve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec3 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = (BpcVec3 *) &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    /* the direction gets the length 1, unless it is zero */
    if (PSVECSquareMag(velocity)) {
        PSVECNormalize(velocity, velocity);
    }
    return BPC_OK;
}
#pragma pop

/* 801C05FC size 0x338 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a vector track that moves by itself: start value, speed and acceleration, each with a random part.
 * Always returns BPC_OK. */
s32 BpcVec3Curve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    self->acceleration.y = BPC_RANDOM(def->u.motion.acceleration.y, def->u.motion.accelerationRange.y);
    self->acceleration.z = BPC_RANDOM(def->u.motion.acceleration.z, def->u.motion.accelerationRange.z);
    return BPC_OK;
}
#pragma pop

/* 801C0934 size 0x14C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant vector track: the value with a random part. Always returns BPC_OK. */
s32 BpcVec3Curve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    return BPC_OK;
}
#pragma pop

/* 801C0A80 size 0x38 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern s32 (*const lbl_802625FC[3])(BpcTrack *self, const BpcTrackDef *def);

/* Starts a vector track from its definition. The start function is chosen by type: constant, movement or keys. */
s32 BpcVec3Curve_Init(BpcTrack *self, const BpcTrackDef *def) {
    self->type = def->type;
    self->flags &= ~BPC_FINISHED;
    self->def = def;
    self->age = 0;
    return lbl_802625FC[self->type](self, def);
}
#pragma pop

/* 801C0AB8 size 0x328 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a four-number track (colours) with keys: start value and direction, each with a random part. Always
 * returns BPC_OK. */
s32 BpcVec4Curve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec4 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    self->velocity.w = BPC_RANDOM(def->velocity.w, def->velocityRange.w);
    /* the direction is normalised unless it is zero; the function handles only x, y and z, so w stays as it is */
    if (velocity->x * velocity->x + self->velocity.y * self->velocity.y + self->velocity.z * self->velocity.z
            + self->velocity.w * self->velocity.w) {
        PSVECNormalize((BpcVec3 *) velocity, (BpcVec3 *) velocity);
    }
    return BPC_OK;
}
#pragma pop

/* 801C0DE0 size 0x434 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a four-number track (colours) that moves by itself: start value, speed and acceleration, each with a
 * random part. Always returns BPC_OK. */
s32 BpcVec4Curve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    self->velocity.w = BPC_RANDOM(def->velocity.w, def->velocityRange.w);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    self->acceleration.y = BPC_RANDOM(def->u.motion.acceleration.y, def->u.motion.accelerationRange.y);
    self->acceleration.z = BPC_RANDOM(def->u.motion.acceleration.z, def->u.motion.accelerationRange.z);
    self->acceleration.w = BPC_RANDOM(def->u.motion.acceleration.w, def->u.motion.accelerationRange.w);
    return BPC_OK;
}
#pragma pop

/* 801C1214 size 0x194 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant four-number track (colours): the value with a random part. Always returns BPC_OK. */
s32 BpcVec4Curve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    return BPC_OK;
}
#pragma pop

/* 801C13A8 size 0x38 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern s32 (*const lbl_80262608[3])(BpcTrack *self, const BpcTrackDef *def);

/* Starts a four-number track (colours) from its definition. The start function is chosen by type: constant,
 * movement or keys. */
s32 BpcVec4Curve_Init(BpcTrack *self, const BpcTrackDef *def) {
    self->type = def->type;
    self->flags &= ~BPC_FINISHED;
    self->def = def;
    self->age = 0;
    return lbl_80262608[self->type](self, def);
}
#pragma pop

/* 801C13E0 size 0x1D4 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern const BpcWrapFunc lbl_80262588[4];
extern void (*const lbl_80262598[])(f32 *out, f32 *a, u32 timeA, f32 *b, u32 timeB, u32 time);

/* Sets a one-number track with keys to the value for its present age. ticks is not used, because the age alone
 * gives the value. */
void BpcAlphaCurve_UpdateKeys(BpcTrack *self, s32 ticks) {
    const BpcTrackDef *def = self->def;
    u32 ratio;
    u32 interpolation;
    BpcKey *keys;
    s32 life;
    u32 time;
    u32 start;
    u32 end;
    s32 low;
    s32 high;
    u32 wrap;
    s32 middle;
    s32 count;

    /* settings of the track; ratio says that key times are parts of the life time */
    wrap = def->u.keyed.wrap;
    interpolation = def->u.keyed.interpolation;
    ratio = def->u.keyed.ratio;
    keys = def->u.keyed.keys;
    count = def->u.keyed.count;
    life = self->life;
    /* the wrap function decides what happens when the age is past the last key */
    time = lbl_80262588[wrap](self->age, 0, KEY_TICK((keys + count)[-1], ratio, life));
    low = 0;
    high = count - 1;
    /* binary search for the two keys around the time */
    while (low <= high) {
        middle = (low + high) / 2;
        start = KEY_TICK(keys[middle], ratio, life);
        end = KEY_TICK(keys[middle + 1], ratio, life);
        if (start <= time && time <= end) {
            break;
        }
        if (start < time) {
            low = middle + 1;
        }
        if (start >= time) {
            high = middle - 1;
        }
    }
    /* the value between these two keys */
    lbl_80262598[interpolation](&self->value.x, (f32 *) &keys[middle], start, (f32 *) &keys[middle + 1], end, time);
}
#pragma pop

/* 801C15B4 size 0x58 likely: position in the library object order, behaviour and call structure */
void BpcAlphaCurve_UpdateMotion(void *arg0, u32 arg1) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;

    temp_f4 = lbl_803B5E98 * (f32) arg1;
    temp_f2 = (M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 0x70) * temp_f4) + M2C_FIELD(arg0, f32 *, 0x20);
    temp_f1 = (temp_f2 * temp_f4) + M2C_FIELD(arg0, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) ((temp_f1 * temp_f4) + M2C_FIELD(arg0, f32 *, 0x40));
}

/* 801C160C size 0x4 likely: position in the library object order, behaviour and call structure */
void BpcAlphaCurve_UpdateConst(void) {

}

/* 801C1610 size 0x78 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern void (*const lbl_80262614[3])(BpcTrack *self, s32 ticks);

/* Advances a one-number track by the given ticks. A constant one only gets older. The first call uses a step of
 * 0, so that the start value is shown once. */
void BpcAlphaCurve_Update(BpcTrack *self, s32 ticks) {
    if (self->type != BPC_TRACK_CONST) {
        lbl_80262614[self->type](self, self->age == 0 ? 0 : ticks);
    }
    self->age += ticks;
}
#pragma pop

/* 801C1688 size 0x250 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern const BpcWrapFunc lbl_802625A8[4];
extern void (*const lbl_802625B8[])(BpcVec2 *out, BpcVec2 *a, u32 timeA, BpcVec2 *b, u32 timeB, u32 time);

/* Advances a two-number track (texture coordinates) with keys. An absolute track takes the value of the keys; a
 * relative one moves along its direction with the speed from the keys. */
void BpcUvCurve_UpdateKeys(BpcTrack *self, s32 ticks) {
    const BpcTrackDef *def = self->def;
    BpcVec4 out;
    u32 absolute;
    u32 ratio;
    u32 interpolation;
    BpcKey *keys;
    s32 count;
    s32 life;
    u32 time;
    u32 start;
    u32 end;
    s32 low;
    s32 high;
    s32 middle;
    u32 wrap;

    /* settings of the track; ratio says that key times are parts of the life time */
    wrap = def->u.keyed.wrap;
    interpolation = def->u.keyed.interpolation;
    absolute = (def->u.keyed.mode & 0xFF00) != 0;
    ratio = def->u.keyed.ratio;
    keys = def->u.keyed.keys;
    count = def->u.keyed.count;
    life = self->life;
    /* the wrap function decides what happens when the age is past the last key */
    time = lbl_802625A8[wrap](self->age, 0, KEY_TICK((keys + count)[-1], ratio, life));
    low = 0;
    high = count - 1;
    /* binary search for the two keys around the time */
    while (low <= high) {
        middle = (low + high) / 2;
        start = KEY_TICK(keys[middle], ratio, life);
        end = KEY_TICK(keys[middle + 1], ratio, life);
        if (start <= time && time <= end) {
            break;
        }
        if (start < time) {
            low = middle + 1;
        }
        if (start >= time) {
            high = middle - 1;
        }
    }
    /* the value between these two keys */
    lbl_802625B8[interpolation]((BpcVec2 *) &out, (BpcVec2 *) &keys[middle], start, (BpcVec2 *) &keys[middle + 1], end, time);
    /* relative: x of the key is the speed for one time unit of 200 ticks */
    if (!absolute) {
        f32 distance = 0.005f * out.x * (u32) ticks;

        out.x = self->velocity.x * distance;
        out.y = self->velocity.y * distance;
        self->value.x += out.x;
        self->value.y += out.y;
    } else {
        self->value.x = out.x;
        self->value.y = out.y;
    }
}
#pragma pop

/* 801C18D8 size 0xB8 likely: position in the library object order, behaviour and call structure */
#include "wb/lib_r4f.h"

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* Two-part vector maths as macros. SCALE has its result as value, so it can stand inside ADD.
   ADD names its last argument twice and therefore runs such a SCALE twice, which is wasteful
   but harmless; the compiled game really does it. */
#define SCALE(out, in, f) ((out)->x = (in)->x * (f), (out)->y = (in)->y * (f), (out))
#define ADD(out, a, b) ((out)->x = (a)->x + (b)->x, (out)->y = (a)->y + (b)->y)

/* Moves a scrolling texture coordinate on by some ticks. Each quantity changes the one below it:
   the jerk the acceleration, that the velocity, and the velocity the coordinate itself. */
void BpcUvCurve_UpdateMotion(BpcTrack *self, s32 ticks) {
    f32 seconds = SECONDS(ticks);
    BpcVec4 step;

    ADD(&self->acceleration, &self->acceleration, SCALE(&step, &self->def->u.motion.jerk, seconds));
    ADD(&self->velocity, &self->velocity, SCALE(&step, &self->acceleration, seconds));
    ADD(&self->value, &self->value, SCALE(&step, &self->velocity, seconds));
}

/* 801C1990 size 0x4 likely: position in the library object order, behaviour and call structure */
void BpcUvCurve_UpdateConst(void) {

}

/* 801C1994 size 0x78 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern void (*const lbl_80262620[3])(BpcTrack *self, s32 ticks);

/* Advances a two-number track (texture coordinates) by the given ticks. A constant one only gets older. The
 * first call uses a step of 0, so that the start value is shown once. */
void BpcUvCurve_Update(BpcTrack *self, s32 ticks) {
    if (self->type != BPC_TRACK_CONST) {
        lbl_80262620[self->type](self, self->age == 0 ? 0 : ticks);
    }
    self->age += ticks;
}
#pragma pop

/* 801C1A0C size 0x240 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern const BpcWrapFunc lbl_802625C8[4];
extern void (*const lbl_802625D8[])(BpcVec3 *out, BpcVec3 *a, u32 timeA, BpcVec3 *b, u32 timeB, u32 time);

/* Advances a vector track with keys. An absolute track takes the value of the keys; a relative one moves along
 * its direction with the speed from the keys. */
void BpcVec3Curve_UpdateKeys(BpcTrack *self, s32 ticks) {
    const BpcTrackDef *def = self->def;
    BpcVec3 out;
    u32 absolute;
    u32 ratio;
    u32 interpolation;
    BpcKey *keys;
    s32 count;
    s32 life;
    u32 time;
    u32 start;
    u32 end;
    s32 low;
    s32 high;
    s32 middle;
    u32 wrap;

    /* settings of the track; ratio says that key times are parts of the life time */
    wrap = def->u.keyed.wrap;
    interpolation = def->u.keyed.interpolation;
    absolute = (def->u.keyed.mode & 0xFF00) != 0;
    ratio = def->u.keyed.ratio;
    keys = def->u.keyed.keys;
    count = def->u.keyed.count;
    life = self->life;
    /* the wrap function decides what happens when the age is past the last key */
    time = lbl_802625C8[wrap](self->age, 0, KEY_TICK((keys + count)[-1], ratio, life));
    low = 0;
    high = count - 1;
    /* binary search for the two keys around the time */
    while (low <= high) {
        middle = (low + high) / 2;
        start = KEY_TICK(keys[middle], ratio, life);
        end = KEY_TICK(keys[middle + 1], ratio, life);
        if (start <= time && time <= end) {
            break;
        }
        if (start < time) {
            low = middle + 1;
        }
        if (start >= time) {
            high = middle - 1;
        }
    }
    /* the value between these two keys */
    lbl_802625D8[interpolation](&out, (BpcVec3 *) &keys[middle], start, (BpcVec3 *) &keys[middle + 1], end, time);
    /* relative: x of the key is the speed for one time unit of 200 ticks */
    if (!absolute) {
        PSVECScale((BpcVec3 *) &self->velocity, &out, 0.005f * out.x * (u32) ticks);
        PSVECAdd((BpcVec3 *) &self->value, &out, (BpcVec3 *) &self->value);
    } else {
        self->value.x = out.x;
        self->value.y = out.y;
        self->value.z = out.z;
    }
}
#pragma pop

/* 801C1C4C size 0xCC likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

/* Advances a vector track that moves by itself. The jerk changes the acceleration, the acceleration changes the
 * speed and the speed changes the value. SECONDS gives time units of 200 ticks. */
void BpcVec3Curve_UpdateMotion(BpcTrack *self, s32 ticks) {
    f32 seconds = SECONDS(ticks);
    BpcVec4 step;
    BpcVec3 *source;

    PSVECScale((const BpcVec3 *) &self->def->u.motion.jerk, (BpcVec3 *) &step, seconds);
    source = (BpcVec3 *) &self->acceleration;
    PSVECAdd(source, (BpcVec3 *) &step, source);
    PSVECScale(source, (BpcVec3 *) &step, seconds);
    source = (BpcVec3 *) &self->velocity;
    PSVECAdd(source, (BpcVec3 *) &step, source);
    PSVECScale(source, (BpcVec3 *) &step, seconds);
    PSVECAdd((BpcVec3 *) &self->value, (BpcVec3 *) &step, (BpcVec3 *) &self->value);
}
#pragma pop

/* 801C1D18 size 0x4 likely: position in the library object order, behaviour and call structure */
void BpcVec3Curve_UpdateConst(void) {

}

/* 801C1D1C size 0x78 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

extern void (*const lbl_8026262C[3])(BpcTrack *self, s32 ticks);

/* Advances a vector track by the given ticks. A constant one only gets older. The first call uses a step of 0,
 * so that the start value is shown once. */
void BpcVec3Curve_Update(BpcTrack *self, s32 ticks) {
    if (self->type != BPC_TRACK_CONST) {
        lbl_8026262C[self->type](self, self->age == 0 ? 0 : ticks);
    }
    self->age += ticks;
}
#pragma pop
