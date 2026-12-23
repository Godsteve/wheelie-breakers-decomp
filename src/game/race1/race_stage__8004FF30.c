/* game/race1/race_stage__8004FF30.c: Stage_Init. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 8004FF30 size 0xA64 proven: builds the stage from RaceResource files, area models by the name "area" */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct LightGlareView {
    void *unk0;
    s32 viewCount;     /* 0x4 */
    RaceVec3 lightPos; /* 0x8 */
} LightGlareView;
typedef struct StageInitView {
    void *res;                       /* 0x0 */
    void **areaModels;               /* 0x4 */
    void **cullers;                  /* 0x8 ModelGroup per area */
    void **areaAnims;                /* 0xC */
    s32 modelCount;                  /* 0x10 */
    s32 areaCount;                   /* 0x14 */
    u8 hasBase;                      /* 0x18 */
    u8 unk19[3];
    void *skyModel;                  /* 0x1C */
    void *posModel;                  /* 0x20 */
    void *drawPointModel[30];        /* 0x24 */
    void *drawPointAnim[30];         /* 0x9C */
    void *drawPointGlow[30];         /* 0x114 */
    void *drawPointGlowAnim[30];     /* 0x18C */
    void *drawPointRes;            /* 0x204 */
    void *actionPointModel[30];      /* 0x208 */
    void *actionPointAnim[30];       /* 0x280 */
    void *actionPointGlow[30];       /* 0x2F8 */
    void *actionPointGlowAnim[30];   /* 0x370 */
    void *actionPointRes;                   /* 0x3E8 */
    void *goalLineModel;             /* 0x3EC */
    void *goalLineAnim;              /* 0x3F0 */
    void *goalModel;                 /* 0x3F4 ModelGroup */
    f32 goalMtx[3][4];               /* 0x3F8 */
    void *scnObj;                    /* 0x428 nw4r G3dObj, freed by its heap */
    void *hit;                       /* 0x42C */
    void *hitGroup;                  /* 0x430 */
    void *path;                      /* 0x434 */
    void *aiPath;                    /* 0x438 */
    void *outlineLeft;               /* 0x43C */
    void *outlineRight;              /* 0x440 */
    u8 unk444[0x20];
    s32 drawPointCount;              /* 0x464 */
    u8 unk468[0x168];
    f32 drawPointMtx[30][3][4];      /* 0x5D0 */
    u8 unkB70[0x78];
    s32 actionPointCount;            /* 0xBE8 */
    u8 unkBEC[0xF0];
    f32 actionPointMtx[20][3][4];    /* 0xCDC */
    u8 unk109C[0x185C];
    s32 stageNo;                     /* 0x28F8 */
    u8 unk28FC[8];
    void *segmentLength;             /* 0x2904 */
    u8 unk2908[0x10];
    LightGlareView *lensFlare;       /* 0x2918 */
    s32 viewCount;                   /* 0x291C */
    u8 unk2920;                      /* 0x2920 */
} StageInitView;
/* nw4r::g3d::ResMdl: one model of a resource file */
typedef struct ResMdlData {
    u8 unk0[0x48];
    s32 toName; /* 0x48 relative to the model */
} ResMdlData;

extern const char lbl_80267BC0[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267BE0[]; /* "g3d_resmdl_ac.h" */
extern const char lbl_803B11A4[7]; /* "ResMdl" */
extern const char lbl_803B11E0[4]; /* "ref" */
extern const char sStageStrings[]; /* "area", "Eff" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
s32 strncmp(const char *a, const char *b, u32 count);
s32 strcmp(const char *a, const char *b);
u32 strlen(const char *text);
s32 atoi(const char *text);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *G3dResource_ctor(void *res, void *data);
s32 G3dResource_GetResMdlNumEntries(void *res);
ResMdlData *G3dResource_GetResMdlByIndex(void *res, s32 index);
void *Model_ctorRes(void *model, void *res, s32 index);
void *Model_ctorFile(void *model, void *file, s32 index);
void Model_ClearOutlineIds(void *model);
void *AnmSet_ctorSharedIndex(void *anim, void *res, void *model, s32 index, s32 a);
void *AnmSet_ctorSharedName(void *anim, void *res, void *model, const char *name, s32 a);
void *AnmSet_ctorIndex(void *anim, void *file, void *model, s32 index, s32 a);
void *ModelGroup_ctor(void *group, s32 capacity);
void ModelGroup_Add(void *group, void *model);
void ModelGroup_SetLODFunc(void *group, s32 (*func)(void *node));
void *StageHit_ctor(void *hit);
void StageHit_Init(void *hit, void *file);
void *HitGroup_ctor(void *group);
void HitGroup_Init(void *group, s32 count, void *hit);
void *StagePath_ctor(void *path);
void StagePath_Init(void *path, void *file);
void *CourseLightGlare_ctor(void *glare);
void CourseLightGlare_Create(void *glare, RaceResource *res);
void *RaceResource_GetStageModel(RaceResource *res);
void *RaceResource_GetStageSky(RaceResource *res);
void *RaceResource_GetStagePos(RaceResource *res);
void *RaceResource_GetStageHit(RaceResource *res);
void *RaceResource_GetStagePath(RaceResource *res);
void *RaceResource_GetStageAIPath(RaceResource *res);
void *RaceResource_GetStageOutlinePath(RaceResource *res, s32 side);
void *RaceResource_GetDPoint(RaceResource *res);
void *RaceResource_GetAPoint(RaceResource *res);
void *RaceResource_GetGoalLine(RaceResource *res);
s32 Stage_IsAreaVisibleCallback(void *node);
s32 Stage_IsGoalLineVisibleCallback(void *node);
void Stage_InitGoal(StageInitView *self);
void Stage_InitDrawPoints(StageInitView *self);
void Stage_InitActionPoints(StageInitView *self);
void Stage_InitAreas(StageInitView *self, RaceResource *res);
void Stage_ParseStageInfo(StageInitView *self, RaceResource *res);
void Stage_InitSoundAreas(StageInitView *self);
void Stage_CalcCourseLengths(StageInitView *self);

static inline const char *GetModelName(void *res, s32 index) {
    ResMdlData *mdl = G3dResource_GetResMdlByIndex(res, index);

    if (mdl == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B11E0);
    }
    if (mdl->toName != 0) {
        return (const char *)mdl + mdl->toName;
    }
    return NULL;
}

/* what "new T(args)" does */
#define NEW(result, size, heap, ctor, args) \
    {                                       \
        void *obj = operator_new(size, heap); \
                                            \
        if (obj != NULL) {                  \
            obj = ctor args;                \
        }                                   \
        result = obj;                       \
    }

static inline void SetLightPos(LightGlareView *glare, RaceVec3 pos) {
    glare->lightPos.x = pos.x;
    glare->lightPos.y = pos.y;
    glare->lightPos.z = pos.z;
}

/* Builds a course from the loaded files: models of all areas, sky, collision data, paths, draw points, action
 * points, goal line and lens flare. */
void Stage_Init(StageInitView *self, RaceResource *res, s32 stageNo, s32 viewCount) {
    void *file;
    s32 i;

    self->stageNo = stageNo;
    self->viewCount = viewCount;
    file = RaceResource_GetStageModel(res);
    NEW(self->res, 4, 0, G3dResource_ctor, (obj, file));
    /* Place 0 is for a model without an area number, so one more is needed. */
    self->modelCount = G3dResource_GetResMdlNumEntries(self->res);
    self->areaModels = operator_new_array((self->modelCount + 1) * sizeof(void *), 0);
    {
        s32 i;

        for (i = 0; i < self->modelCount + 1; i++) {
            self->areaModels[i] = NULL;
        }
    }
    self->areaCount = 0;
    self->hasBase = 0;
    {
        s32 i;

        for (i = 0; i < self->modelCount; i++) {
            const char *name = GetModelName(self->res, i);

            /* Models whose name begins with the area prefix are put in the place given by the number that follows. */
            if (strncmp(name, sStageStrings, 4) == 0) {
                s32 area = atoi(name + 4);

                if (area > self->modelCount) {
                    continue;
                }
                NEW(self->areaModels[area], 0x34, 0, Model_ctorRes, (obj, self->res, i));
                Model_ClearOutlineIds(self->areaModels[area]);
                self->areaCount++;
            } else {
                NEW(self->areaModels[0], 0x34, 0, Model_ctorRes, (obj, self->res, i));
                Model_ClearOutlineIds(self->areaModels[0]);
                /* Any other model belongs to the whole course. */
                self->hasBase = 1;
            }
        }
    }
    /* Animations of the areas. */
    self->areaAnims = operator_new_array(self->modelCount * sizeof(void *), 0);
    {
        s32 i;

        for (i = 0; i < self->modelCount; i++) {
            self->areaAnims[i] = NULL;
            if (self->areaModels[i] != NULL) {
                NEW(self->areaAnims[i], 0x28, 0, AnmSet_ctorSharedIndex, (obj, self->res, self->areaModels[i], 0, 1));
            }
        }
    }
    /* Each area gets a group with a test function, so that hidden areas are not drawn. */
    if (self->modelCount > 1) {
        self->cullers = operator_new_array(self->areaCount * sizeof(void *), 0);
        {
            s32 i;

            for (i = 0; i < self->areaCount; i++) {
                NEW(self->cullers[i], 0x38, 0, ModelGroup_ctor, (obj, 1));
                ModelGroup_Add(self->cullers[i], self->areaModels[i + 1]);
                ModelGroup_SetLODFunc(self->cullers[i], Stage_IsAreaVisibleCallback);
            }
        }
    }
    /* Sky and the model that holds the positions of all points. */
    file = RaceResource_GetStageSky(res);
    if (file != NULL) {
        NEW(self->skyModel, 0x34, 1, Model_ctorFile, (obj, file, 0));
        Model_ClearOutlineIds(self->skyModel);
    }
    file = RaceResource_GetStagePos(res);
    if (file != NULL) {
        NEW(self->posModel, 0x34, 1, Model_ctorFile, (obj, file, 0));
    }
    /* Collision data. */
    file = RaceResource_GetStageHit(res);
    NEW(self->hit, 0x28, 1, StageHit_ctor, (obj));
    StageHit_Init(self->hit, file);
    NEW(self->hitGroup, 0xC, 1, HitGroup_ctor, (obj));
    HitGroup_Init(self->hitGroup, 1, self->hit);
    /* Paths: middle of the course, computer drivers, left and right edge. */
    file = RaceResource_GetStagePath(res);
    NEW(self->path, 0xC, 1, StagePath_ctor, (obj));
    StagePath_Init(self->path, file);
    file = RaceResource_GetStageAIPath(res);
    NEW(self->aiPath, 0xC, 1, StagePath_ctor, (obj));
    StagePath_Init(self->aiPath, file);
    file = RaceResource_GetStageOutlinePath(res, 0);
    NEW(self->outlineLeft, 0xC, 1, StagePath_ctor, (obj));
    StagePath_Init(self->outlineLeft, file);
    file = RaceResource_GetStageOutlinePath(res, 1);
    NEW(self->outlineRight, 0xC, 1, StagePath_ctor, (obj));
    StagePath_Init(self->outlineRight, file);
    Stage_InitGoal(self);
    /* Draw points. Their file holds two models, the point and its glow. */
    Stage_InitDrawPoints(self);
    file = RaceResource_GetDPoint(res);
    NEW(self->drawPointRes, 4, 1, G3dResource_ctor, (obj, file));
    {
        s32 baseIndex = 0;
        s32 glowIndex = -1;
        s32 count = G3dResource_GetResMdlNumEntries(self->drawPointRes);
        s32 i;

        {
            s32 i;

            for (i = 0; i < count; i++) {
                const char *name = GetModelName(self->drawPointRes, i);
                s32 tail = strlen(name) - 3;

                /* The glow model is known by the last three letters of its name. */
                if (strcmp(name + tail, sStageStrings + 5) == 0) {
                    glowIndex = i;
                    if (i == 0) {
                        baseIndex = 1;
                    }
                }
            }
        }
        {
            s32 i;

            /* Each point gets a model, a glow and an animation for both. */
            for (i = 0; i < self->drawPointCount; i++) {
                const char *name;

                NEW(self->drawPointModel[i], 0x34, 1, Model_ctorRes, (obj, self->drawPointRes, baseIndex));
                Model_ClearOutlineIds(self->drawPointModel[i]);
                name = GetModelName(self->drawPointRes, baseIndex);
                NEW(self->drawPointAnim[i], 0x28, 1, AnmSet_ctorSharedName, (obj, self->drawPointRes, self->drawPointModel[i], name, 1));
                NEW(self->drawPointGlow[i], 0x34, 1, Model_ctorRes, (obj, self->drawPointRes, glowIndex));
                Model_ClearOutlineIds(self->drawPointGlow[i]);
                name = GetModelName(self->drawPointRes, glowIndex);
                NEW(self->drawPointGlowAnim[i], 0x28, 1, AnmSet_ctorSharedName, (obj, self->drawPointRes, self->drawPointGlow[i], name, 1));
            }
        }
    }
    /* Action points are built in the same way. */
    Stage_InitActionPoints(self);
    file = RaceResource_GetAPoint(res);
    NEW(self->actionPointRes, 4, 1, G3dResource_ctor, (obj, file));
    {
        s32 baseIndex = 0;
        s32 glowIndex = -1;
        s32 count = G3dResource_GetResMdlNumEntries(self->actionPointRes);
        s32 i;

        {
            s32 i;

            for (i = 0; i < count; i++) {
                const char *name = GetModelName(self->actionPointRes, i);
                s32 tail = strlen(name) - 3;

                if (strcmp(name + tail, sStageStrings + 5) == 0) {
                    glowIndex = i;
                    if (i == 0) {
                        baseIndex = 1;
                    }
                }
            }
        }
        {
            s32 i;

            for (i = 0; i < self->actionPointCount; i++) {
                const char *name;

                NEW(self->actionPointModel[i], 0x34, 1, Model_ctorRes, (obj, self->actionPointRes, baseIndex));
                Model_ClearOutlineIds(self->actionPointModel[i]);
                name = GetModelName(self->actionPointRes, baseIndex);
                NEW(self->actionPointAnim[i], 0x28, 1, AnmSet_ctorSharedName, (obj, self->actionPointRes, self->actionPointModel[i], name, 1));
                NEW(self->actionPointGlow[i], 0x34, 1, Model_ctorRes, (obj, self->actionPointRes, glowIndex));
                Model_ClearOutlineIds(self->actionPointGlow[i]);
                name = GetModelName(self->actionPointRes, glowIndex);
                NEW(self->actionPointGlowAnim[i], 0x28, 1, AnmSet_ctorSharedName, (obj, self->actionPointRes, self->actionPointGlow[i], name, 1));
            }
        }
    }
    /* Goal line; it is drawn only when its test function allows it. */
    file = RaceResource_GetGoalLine(res);
    if (file != NULL) {
        NEW(self->goalLineModel, 0x34, 1, Model_ctorFile, (obj, file, 0));
        NEW(self->goalLineAnim, 0x28, 1, AnmSet_ctorIndex, (obj, file, self->goalLineModel, 0, 1));
        NEW(self->goalModel, 0x38, 1, ModelGroup_ctor, (obj, 1));
        ModelGroup_Add(self->goalModel, self->goalLineModel);
        ModelGroup_SetLODFunc(self->goalModel, Stage_IsGoalLineVisibleCallback);
    }
    NEW(self->lensFlare, 0x14, 1, CourseLightGlare_ctor, (obj));
    CourseLightGlare_Create(self->lensFlare, res);
    self->lensFlare->viewCount = self->viewCount;
    {
        RaceVec3 light;

        /* Lens flare with a light far away. */
        light.x = 1000.0f;
        light.y = 1000.0f;
        light.z = 1000.0f;
        SetLightPos(self->lensFlare, light);
    }
    self->unk2920 = 0;
    /* Last, read the text files about areas and course and measure the course. */
    Stage_InitAreas(self, res);
    Stage_ParseStageInfo(self, res);
    Stage_InitSoundAreas(self);
    Stage_CalcCourseLengths(self);
}
