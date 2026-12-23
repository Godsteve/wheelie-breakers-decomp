/* game/race1/race_stage__80050C8C.c: Stage_GetGridPosition. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80050C8C size 0x568 proven: reads nodes grid01.. and start01.. of the position model */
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
/* nw4r::g3d::ResNode: one node of a model file */
typedef struct ResNodeData {
    u8 unk0[0x20];
    VEC3 scale; /* 0x20 */
    VEC3 rotate; /* 0x2C */
    VEC3 translate; /* 0x38 */
} ResNodeData;
extern "C" {
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B11D8[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
}
struct ResNode {
    ResNodeData *data;

    ResNode() : data(NULL) {}
    ResNodeData &ref() {
        if (data == NULL) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B11D8);
        }
        return *data;
    }
    const VEC3 &GetRotate() {
        return ref().rotate;
    }
    const VEC3 &GetTranslate() {
        return ref().translate;
    }
};
extern "C" {
s32 Model_FindNode(void *model, const char *name, ResNode *node);
}
extern "C" {
extern const char sGridNodeNames[][0x40]; /* "grid00".. */
extern const char sStartNodeNames[][0x40]; /* "start00".. */
void ResNode_CalcWorldMtx(Mtx34 *out, ResNode *node);
void Mtx34_SetRotXYZRad(Mtx34 *self, f32 x, f32 y, f32 z);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
s32 HitGroup_CheckRay(HitGroup *self, CourseRay *ray, s32 a);

static inline f32 DegToRad(f32 degrees) {
    return 3.1415927f * degrees / 180.0f;
}

/* place on the start grid and the direction there in radians, taken from the nodes of the position model */
void Stage_GetGridPosition(StageEx *self, s32 gridNo, VEC3 *pos, f32 *angle) {
    CourseRay ray;
    void *model = self->posModel;
    s32 found;

    if (model == NULL) {
        model = self->areaModels[0];
    }
    if (model == NULL) {
        *pos = VEC3(0.0f, 0.0f, 0.0f);
        *angle = 0.0f;
    }
    found = 0;
    if (model != NULL) {
        ResNode node;

        if (Model_FindNode(model, sGridNodeNames[gridNo], &node)) {
            Mtx34 world;
            ResNode_CalcWorldMtx(&world, &node);
            f32 scale = 0.1f;
            *pos = Mtx34_GetTrans(&world) * scale;
            *angle = DegToRad(node.GetRotate().y);
            found = 1;
            Mtx34_dtor(&world, -1);
        } else if (Model_FindNode(model, sStartNodeNames[gridNo], &node)) {
            f32 scale = 0.1f;
            *pos = node.GetTranslate() * scale;
            *angle = DegToRad(node.GetRotate().y);
            found = 1;
        } else if (Model_FindNode(model, sGridNodeNames[0], &node)) {
            Mtx34 rot;
            f32 scale = 0.1f;
            *pos = node.GetTranslate() * scale;
            *angle = DegToRad(node.GetRotate().y);
            Mtx34_ctor(&rot);
            Mtx34_SetRotXYZRad(&rot, 0.0f, *angle, 0.0f);
            f32 distance = 5.0f;
            VEC3 back = Mtx34_GetAxisZ(&rot) * distance;
            *pos -= back;
            found = 1;
            Mtx34_dtor(&rot, -1);
        } else if (Model_FindNode(model, sStartNodeNames[0], &node)) {
            Mtx34 rot;
            f32 scale = 0.1f;
            *pos = node.GetTranslate() * scale;
            *angle = DegToRad(node.GetRotate().y);
            Mtx34_ctor(&rot);
            Mtx34_SetRotXYZRad(&rot, 0.0f, *angle, 0.0f);
            f32 distance = 5.0f;
            VEC3 back = Mtx34_GetAxisZ(&rot) * distance;
            *pos -= back;
            found = 1;
            Mtx34_dtor(&rot, -1);
        } else {
            *pos = VEC3(0.0f, 0.0f, 0.0f);
            *angle = 0.0f;
        }
    }
    if (found) {
        ray.start = *pos * 10.0f;
        ray.start.y = 1000.0f;
        ray.end = ray.start;
        ray.end.y = -1000.0f;
        ray.mask = 2;
        ray.lastVertex = NULL;
        if (HitGroup_CheckRay(self->hitGroup, &ray, 0)) {
            pos->y = 0.1f * ray.hitPos.y;
        }
    }
}
}
#pragma cplusplus reset
