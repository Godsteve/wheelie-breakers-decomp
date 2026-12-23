/* game/race1/race_race_ai_ctrl__8005AEB8.c: CRaceAICtrl_DistanceToLine. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005AEB8 size 0x3A0 likely: point to line distance on the ground plane | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}
extern "C" {
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
f64 asin(f64 x);
f32 CosFIdx__Q24nw4r4mathFf(f32 fidx);

/* distance of pos to the line through linePos with direction lineDir. toLine gets the nearest point of the line;
   with wantSide the result is negative on the right side */
f32 CRaceAICtrl_DistanceToLine(CRaceAICtrl *self, VEC3 *toLine, const VEC3 *linePos, const VEC3 *lineDir, const VEC3 *pos, s32 wantSide) {
    VEC3 nearest;
    VEC3 toPos = *pos - *linePos;
    f32 lineLength = Vec3_Length(*lineDir);
    f32 distance = Vec3_Length(Vec3_Cross(*lineDir, toPos)) / lineLength;

    if (toLine != NULL) {
        if (0.0f != distance) {
            VEC3 posDir = Vec3_Normalize(toPos);
            VEC3 dir = Vec3_Normalize(*lineDir);
            f32 length = Vec3_Length(toPos);
            f32 sine = distance / length;
            if (sine > 1.0f) {
                sine = 1.0f;
            }
            f32 along = length * CosFIdx__Q24nw4r4mathFf(40.743664f * (f32)asin(sine));
            if (Vec3_Dot(dir, posDir) < 0.0f) {
                along *= -1.0f;
            }
            nearest = *linePos + dir * along;
        } else {
            nearest = *linePos;
        }
    }
    if (wantSide) {
        if (0.0f != distance) {
            VEC3 posDir = Vec3_Normalize(toPos);
            VEC3 dir = Vec3_Normalize(*lineDir);
            VEC3 side = Vec3_Cross(dir, VEC3(0.0f, 1.0f, 0.0f));
            if (Vec3_Dot(side, posDir) > 0.0f) {
                distance *= -1.0f;
            }
        }
    }
    if (toLine != NULL) {
        *toLine = nearest;
    }
    return distance;
}
}
#pragma cplusplus reset
