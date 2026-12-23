/* game/race1/race_stage__80053A98.c: Stage_InitAreas. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80053A98 size 0x3BC tested: area boxes from the model nodes | live: off: only the area boxes +0x1EFC stay unset */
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
extern const char lbl_80267C60[]; /* "NW4R:Failed assertion IsValid()" */
extern const char lbl_80267C80[]; /* "g3d_resnode.h" */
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
    bool IsValid() const {
        return data != NULL;
    }
    u32 GetID() const {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C80, 0x38, lbl_80267C60);
        }
        if (IsValid()) {
            return data->id;
        }
        return 0;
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
inline f32 DegToRad(f32 deg) {
    return 3.1415927f * deg / 180.0f;
}
extern "C" {
extern const char sStageStrings[];
s32 sprintf(char *dst, const char *format, ...);
void Stage_ParseStageArea(StageEx *self, void *res);

/* the areas of the course: number of the node in the model, and the box they are visible in.
   Without a box the node number is -2, without a node -1 */
void Stage_InitAreas(StageEx *self, void *res) {
    Stage_ParseStageArea(self, res);
    for (s32 i = 0; i < 30; i++) {
        char name[128];

        sprintf(name, sStageStrings + 0x29, i + 1);
        ResNode node;
        if (self->areaModels[0] != NULL && Model_FindNode(self->areaModels[0], name, &node)) {
            self->areas[i].nodeId = node.GetID();
        } else {
            self->areas[i].nodeId = -1;
        }
        sprintf(name, sStageStrings + 0x32, i + 1);
        if (Model_FindNode(self->posModel, name, &node)) {
            VEC3 pos = node.GetTranslate();
            VEC3 scale = node.GetScale();
            VEC3 min = node.GetVolumeMin();
            VEC3 max = node.GetVolumeMax();

            self->areas[i].center = pos * 0.1f;
            min.x *= scale.x;
            min.y *= scale.y;
            min.z *= scale.z;
            self->areas[i].min = min * 0.1f;
            max.x *= scale.x;
            max.y *= scale.y;
            max.z *= scale.z;
            self->areas[i].max = max * 0.1f;

            VEC3 rot = node.GetRotate();
            self->areas[i].rot.x = DegToRad(rot.x);
            self->areas[i].rot.y = DegToRad(rot.y);
            self->areas[i].rot.z = DegToRad(rot.z);
        } else {
            self->areas[i].nodeId = -2;
        }
    }
}
}
#pragma cplusplus reset
