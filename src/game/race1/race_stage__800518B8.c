/* game/race1/race_stage__800518B8.c: Stage_FindCoursePosition. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 800518B8 size 0x370 likely: nearest course segment and fraction for a point | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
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
/* a line that is tested against the course; same layout as HitRay */
typedef struct CourseRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38 */
    u32 hitAttr; /* 0x3C */
    u8 hit; /* 0x40 */
    void *lastVertex; /* 0x44 */
} CourseRay; /* size 0x48 */
/* visibility box of an area */
typedef struct StageArea {
    s32 nodeId; /* 0x0 */
    VEC3 center; /* 0x4 */
    VEC3 min; /* 0x10 */
    VEC3 max; /* 0x1C */
    VEC3 rot; /* 0x28 */
} StageArea; /* size 0x34 */
/* Stage with the fields found so far */
typedef struct StageEx {
    void *res; /* 0x0 RaceResource */
    void **areaModels; /* 0x4 */
    void **cullers; /* 0x8 */
    void **areaAnims; /* 0xC */
    s32 modelCount; /* 0x10 */
    s32 areaCount; /* 0x14 */
    u8 hasBase; /* 0x18 */
    void *skyModel; /* 0x1C */
    void *posModel; /* 0x20 */
    void *drawPointModel[30]; /* 0x24 */
    void *drawPointAnim[30]; /* 0x9C */
    void *drawPointGlow[30]; /* 0x114 */
    void *drawPointGlowAnim[30]; /* 0x18C */
    void *actionPointRes; /* 0x204 */
    void *actionPointModel[30]; /* 0x208 */
    void *actionPointAnim[30]; /* 0x280 */
    void *actionPointGlow[30]; /* 0x2F8 */
    void *actionPointGlowAnim[30]; /* 0x370 */
    void *unk3E8[3]; /* 0x3E8 */
    void *goalModel; /* 0x3F4 */
    Mtx34 goalMtx; /* 0x3F8 */
    void *unk428; /* 0x428 */
    StageHit *hit; /* 0x42C */
    HitGroup *hitGroup; /* 0x430 */
    StagePath *path; /* 0x434 */
    StagePath *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
    VEC3 goalPostLeft; /* 0x444 */
    VEC3 goalPostRight; /* 0x450 */
    f32 goalCoursePos; /* 0x45C */
    u8 reversed; /* 0x460 */
    s32 drawPointCount; /* 0x464 */
    VEC3 drawPointPos[30]; /* 0x468 */
    Mtx34 drawPointMtx[30]; /* 0x5D0 */
    s16 drawPointFlags[30]; /* 0xB70 1 = taken */
    s16 drawPointTimer[30]; /* 0xBAC frames until it comes back */
    s32 actionPointCount; /* 0xBE8 */
    VEC3 actionPointPos[20]; /* 0xBEC */
    Mtx34 actionPointMtx[20]; /* 0xCDC */
    s16 actionPointFlags[20]; /* 0x109C 1 = taken */
    s16 actionPointTimer[20]; /* 0x10C4 */
    s16 visibleListA[30][30]; /* 0x10EC */
    s16 visibleListB[30][30]; /* 0x17F4 */
    StageArea areas[30]; /* 0x1EFC */
    u8 areaVisible[30]; /* 0x2514 */
    u8 hasLightColor; /* 0x2532 */
    u8 ambientColor[3]; /* 0x2533 */
    u8 unk2536[0x3C2]; /* 0x2536 */
    s32 stageNo; /* 0x28F8 */
    u32 flags; /* 0x28FC */
    f32 courseLength; /* 0x2900 */
    f32 *segmentLength; /* 0x2904 */
    f32 goalDistance; /* 0x2908 */
    u8 bikeColor[3][3]; /* 0x290C */
    void *lensFlare; /* 0x2918 */
    s32 viewCount; /* 0x291C */
    u8 unk2920[0x4]; /* 0x2920 */
} StageEx; /* size 0x2924 */
/* cubic Bezier piece of a course curve */
typedef struct Bezier {
    VEC3 coeff[4];
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    VEC3 point[4];
} BezierPoints; /* size 0x30 */
extern "C" {
void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 mode);
void Bezier_SetPoints(Bezier *self, const BezierPoints *points);
VEC3 Bezier_GetPoint(const Bezier *self, f32 t);
VEC3 Bezier_GetTangent(const Bezier *self, f32 t);
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
}
extern "C" {
f32 Bezier_FindNearestPoint(const Bezier *self, VEC3 pos, f32 *distance, VEC3 *nearest);

/* place on the course: number of the segment plus the part of it. Without a last place (negative) all segments are
   searched for the nearest one, else only the segments around the last place. direction may be NULL */
f32 Stage_FindCoursePosition(StageEx *self, VEC3 *pos, VEC3 *direction, f32 lastPos) {
    f32 result;
    StagePathCurve *curve = self->path->curves;
    s32 lastStep;
    s32 searchAll = 0;
    s32 segment;
    s32 count;
    f32 best;

    if (lastPos < 0.0f) {
        searchAll = 1;
    }
    segment = lastPos;
    if (segment < 0) {
        segment = 0;
    }
    count = *curve->pointCount / 3;
    best = -1.0f;
    lastStep = 0;
    for (s32 i = 0;;) {
        BezierPoints points;
        Bezier bezier;
        f32 distance;
        f32 t;

        if (i >= count) {
            break;
        }
        i++;
        StagePathCurve_GetSegment(curve, &points, segment, NULL);
        Bezier_ctor(&bezier);
        Bezier_SetPoints(&bezier, &points);
        t = Bezier_FindNearestPoint(&bezier, *pos, &distance, NULL);
        if (t >= 0.0f && t <= 1.0f) {
            bool better = true;
            if (searchAll && !(best < 0.0f) && !(bool)(best > distance)) {
                better = false;
            }
            if (better) {
                best = distance;
                result = t + segment;
                if (direction != NULL) {
                    *direction = Bezier_GetTangent(&bezier, t);
                }
            }
            if (searchAll) {
                segment++;
                if (segment >= count) {
                    dtor_8001EF50(&bezier, -1);
                    break;
                }
            } else {
                dtor_8001EF50(&bezier, -1);
                break;
            }
        } else if (searchAll) {
            if (t > 0.0f && (best < 0.0f || best > distance)) {
                best = distance;
                result = t + segment;
                if (direction != NULL) {
                    *direction = Bezier_GetTangent(&bezier, t);
                }
            }
            segment++;
            if (segment >= count) {
                dtor_8001EF50(&bezier, -1);
                break;
            }
        } else if (t < 0.0f) {
            if (lastStep == 2) {
                result = segment;
                dtor_8001EF50(&bezier, -1);
                break;
            }
            segment--;
            if (segment < 0) {
                segment = count - 1;
            }
            lastStep = 1;
        } else {
            if (lastStep == 1) {
                result = 1.0f + segment;
                if (direction != NULL) {
                    *direction = Bezier_GetTangent(&bezier, 1.0f);
                }
                dtor_8001EF50(&bezier, -1);
                break;
            }
            segment++;
            if (segment >= count) {
                segment = 0;
            }
            lastStep = 2;
        }
        dtor_8001EF50(&bezier, -1);
    }
    return result;
}
}
#pragma cplusplus reset
