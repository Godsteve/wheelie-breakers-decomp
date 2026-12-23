/* game/race1/race_stage__80052CEC.c: Stage_InitGoal. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80052CEC size 0x2E8 likely: start_l/start_r nodes, goal position and direction | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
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
    u8 unk2532[0x3C6]; /* 0x2532 */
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
typedef struct ResNode {
    void *data;
} ResNode; /* nw4r::g3d::ResNode */
extern "C" {
extern const char sStageStrings[];
s32 Model_FindNode(void *model, const char *name, ResNode *node);
VEC3 ResNode_GetWorldTranslation(const ResNode *node);
f32 Stage_FindCoursePosition(StageEx *self, const VEC3 *pos, VEC3 *direction, f32 lastPos);

/* reads the two posts of the goal, its place on the course and whether the course is driven backwards */
void Stage_InitGoal(StageEx *self) {
    BezierPoints points;
    Bezier bezier;
    ResNode node;
    s32 segment;

    node.data = NULL;
    if (Model_FindNode(self->posModel, sStageStrings + 0x9, &node)) {
        self->goalPostLeft = ResNode_GetWorldTranslation(&node);
        self->goalPostLeft *= 0.1f;
    }
    if (Model_FindNode(self->posModel, sStageStrings + 0x11, &node)) {
        self->goalPostRight = ResNode_GetWorldTranslation(&node);
        self->goalPostRight *= 0.1f;
    }
    VEC3 middle = self->goalPostLeft * 0.5f + self->goalPostRight * 0.5f;
    self->goalCoursePos = Stage_FindCoursePosition(self, &middle, NULL, -1.0f);

    VEC3 line = self->goalPostRight - self->goalPostLeft;
    line.y = 0.0f;
    line = Vec3_Normalize(line);
    VEC3 forward;
    forward.x = line.z;
    forward.y = 0.0f;
    forward.z = -line.x;
    segment = self->goalCoursePos;
    StagePathCurve_GetSegment(self->path->curves, &points, segment, 0);
    Bezier_ctor(&bezier);
    Bezier_SetPoints(&bezier, &points);
    VEC3 tangent = Bezier_GetTangent(&bezier, self->goalCoursePos - segment);
    tangent.y = 0.0f;
    tangent = Vec3_Normalize(tangent);
    f32 facing = Vec3_Dot(forward, tangent);
    self->reversed = 0;
    if (facing < 0.0f) {
        self->reversed = 1;
    }
    dtor_8001EF50(&bezier, -1);
}
}
#pragma cplusplus reset
