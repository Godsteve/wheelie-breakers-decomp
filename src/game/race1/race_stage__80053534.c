/* game/race1/race_stage__80053534.c: Stage_InitActionPoints. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80053534 size 0x564 tested: positions and matrices of action points | live: off: count +0xBE8 0 instead of 9, rest unchanged */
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
extern "C" {
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}
/* math_arithmetic.h: FSqrt with the domain check of the library build the game used */
inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}
/* nw4r::g3d::ResNode: one node of a model file */
typedef struct ResNodeData {
    u32 size; /* 0x0 */
    s32 toResMdl; /* 0x4 */
    s32 toName; /* 0x8 offset from this struct */
    u32 id; /* 0xC */
    u8 unk10[0x10];
    VEC3 scale; /* 0x20 */
    VEC3 rotate; /* 0x2C */
    VEC3 translate; /* 0x38 */
    VEC3 volumeMin; /* 0x44 */
    VEC3 volumeMax; /* 0x50 */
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
    const char *GetName() {
        ResNodeData &r = ref();
        return r.toName != 0 ? (const char *)&r + r.toName : NULL;
    }
    const VEC3 &GetScale() {
        return ref().scale;
    }
    const VEC3 &GetVolumeMin() {
        return ref().volumeMin;
    }
    const VEC3 &GetVolumeMax() {
        return ref().volumeMax;
    }
    const VEC3 &GetRotate() {
        return ref().rotate;
    }
    const VEC3 &GetTranslate() {
        return ref().translate;
    }
};
extern "C" {
VEC3 ResNode_GetWorldTranslation(const ResNode *node);
s32 Model_GetNodeCount(void *model);
s32 Model_GetResNode(void *model, s32 index, ResNode *node);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
}
/* nw4r::math::QUAT */
struct QUAT {
    f32 x, y, z, w;
};
extern "C" {
void Quat_ctor(QUAT *self);
void dtor_8001EDEC(QUAT *self, s32 mode); /* destructor of QUAT */
void Mtx34_FromQuat(Mtx34 *out, const QUAT *quat);
void Mtx34_SetTransColumn(Mtx34 *self, const VEC3 *trans);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
}
extern "C" {
extern const char sStageStrings[];
int strncmp(const char *a, const char *b, u32 count);

s32 HitGroup_CheckRay(HitGroup *self, CourseRay *ray, s32 hideHit);

static inline void SetScale(Mtx34 *mtx, f32 size) {
    VEC3 scale(size, size, size);
    Mtx34_Scale(mtx, &scale);
}

/* places of the action points: the nodes named action_p... of the position model, put on the ground and turned to its slope */
void Stage_InitActionPoints(StageEx *self) {
    self->actionPointCount = 0;
    s32 nodeCount = Model_GetNodeCount(self->posModel);
    for (s32 i = 0; i < nodeCount; i++) {
        ResNode node;

        if (Model_GetResNode(self->posModel, i, &node) && strncmp(node.GetName(), sStageStrings + 0x20, 8) == 0) {
            self->actionPointPos[self->actionPointCount] = ResNode_GetWorldTranslation(&node);
            self->actionPointPos[self->actionPointCount] *= 0.1f;
            self->actionPointCount++;
            if (self->actionPointCount >= 20) {
                break;
            }
        }
    }
    for (s32 i = 0; i < self->actionPointCount; i++) {
        CourseRay ray;
        const VEC3 *pos = &self->actionPointPos[i];
        ray.start = *pos * 10.0f;
        ray.end = ray.start;
        ray.start.y += 1.0f;
        ray.end.y -= 1000.0f;
        ray.mask = 2;
        ray.lastVertex = NULL;
        if (HitGroup_CheckRay(self->hitGroup, &ray, 0)) {
            self->actionPointPos[i] = ray.hitPos * 0.1f;
            self->actionPointPos[i].y += 0.5;

            VEC3 normal = ray.hitNormal;
            VEC3 up(0.0f, 1.0f, 0.0f);
            VEC3 axis = Vec3_Normalize(Vec3_Cross(up, normal));
            f32 cosAngle = Vec3_Dot(normal, up);
            if (cosAngle >= 0.99999f) {
                Mtx34_SetTrans(&self->actionPointMtx[i], pos);
            } else {
                f32 cosHalf = FSqrt(0.5f * (1.0f + cosAngle));
                f32 sinHalf = FSqrt(0.5f * (1.0f - cosAngle));
                QUAT turn;
                Quat_ctor(&turn);
                turn.x = axis.x * sinHalf;
                turn.y = axis.y * sinHalf;
                turn.z = axis.z * sinHalf;
                turn.w = cosHalf;
                Mtx34 mtx;
                Mtx34_FromQuat(&mtx, &turn);
                self->actionPointMtx[i] = mtx;
                Mtx34_dtor(&mtx, -1);
                Mtx34_SetTransColumn(&self->actionPointMtx[i], pos);
                dtor_8001EDEC(&turn, -1);
            }
        } else {
            Mtx34_SetTrans(&self->actionPointMtx[i], pos);
        }
        SetScale(&self->actionPointMtx[i], 0.1f);
    }
}
}
#pragma cplusplus reset
