/* game/race1/race_stage__8004FAC8.c: Stage_dtor. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 8004FAC8 size 0x468 tested: deletes models, hit, paths | live: off at leaving: stage not freed */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct StageDtorView {
    void *res;                       /* 0x0 */
    void **areaModels;               /* 0x4 */
    void **cullers;                  /* 0x8 ModelGroup per area */
    void **areaAnims;                /* 0xC */
    s32 modelCount;                  /* 0x10 */
    s32 areaCount;                   /* 0x14 */
    u8 unk18[4];
    void *skyModel;                  /* 0x1C */
    void *posModel;                  /* 0x20 */
    void *drawPointModel[30];        /* 0x24 */
    void *drawPointAnim[30];         /* 0x9C */
    void *drawPointGlow[30];         /* 0x114 */
    void *drawPointGlowAnim[30];     /* 0x18C */
    void *actionPointRes;            /* 0x204 */
    void *actionPointModel[30];      /* 0x208 */
    void *actionPointAnim[30];       /* 0x280 */
    void *actionPointGlow[30];       /* 0x2F8 */
    void *actionPointGlowAnim[30];   /* 0x370 */
    void *goalRes;                   /* 0x3E8 */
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
    u8 unk444[0x18C];
    f32 drawPointMtx[30][3][4];      /* 0x5D0 */
    u8 unkB70[0x16C];
    f32 actionPointMtx[20][3][4];    /* 0xCDC */
    u8 unk109C[0x1868];
    void *segmentLength;             /* 0x2904 */
    u8 unk2908[0x10];
    void *lensFlare;                 /* 0x2918 */
} StageDtorView;

void *Model_dtor(void *model, s16 del);
void *AnmSet_dtor(void *anim, s16 del);
void *ModelGroup_dtor(void *group, s16 del);
void *G3dResource_dtor(void *res, s16 del);
void *StageHit_dtor(void *hit, s32 del);
void *HitGroup_dtor(void *group, s16 del);
void *StagePath_dtor(void *path, s32 del);
void *CourseLightGlare_dtor(void *flare, s16 del);
void *Mtx34_dtor(void *mtx, s16 del);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *obj);
void operator_delete_array(void *memory);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __dl__FPv(void *memory);

#define SAFE_DELETE(dtor, p) \
    if ((p) != NULL) {       \
        dtor(p, 1);          \
        (p) = NULL;          \
    }
#define SAFE_DELETE_ARRAY(p)      \
    if ((p) != NULL) {            \
        operator_delete_array(p); \
        (p) = NULL;               \
    }

/* Destructor of a course: frees its models, animations, collision data, paths, draw points, action points and
 * goal line. The object itself is freed when del is above 0. */
void *Stage_dtor(StageDtorView *self, s16 del) {
    s32 i;

    if (self != NULL) {
        /* Models of the areas and their animations. */
        for (i = 0; i < self->modelCount + 1; i++) {
            SAFE_DELETE(Model_dtor, self->areaModels[i]);
        }
        for (i = 0; i < self->modelCount; i++) {
            SAFE_DELETE(AnmSet_dtor, self->areaAnims[i]);
        }
        if (self->cullers != NULL) {
            for (i = 0; i < self->areaCount; i++) {
                SAFE_DELETE(ModelGroup_dtor, self->cullers[i]);
            }
        }
        SAFE_DELETE_ARRAY(self->areaModels);
        SAFE_DELETE_ARRAY(self->areaAnims);
        SAFE_DELETE_ARRAY(self->cullers);
        SAFE_DELETE(G3dResource_dtor, self->res);
        SAFE_DELETE(Model_dtor, self->skyModel);
        SAFE_DELETE(Model_dtor, self->posModel);
        if (self->scnObj != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(self->scnObj);
        }
        /* Collision data and paths. */
        SAFE_DELETE(StageHit_dtor, self->hit);
        SAFE_DELETE(HitGroup_dtor, self->hitGroup);
        SAFE_DELETE(StagePath_dtor, self->path);
        SAFE_DELETE(StagePath_dtor, self->aiPath);
        SAFE_DELETE(StagePath_dtor, self->outlineLeft);
        SAFE_DELETE(StagePath_dtor, self->outlineRight);
        /* Draw points. */
        for (i = 0; i < 30; i++) {
            SAFE_DELETE(Model_dtor, self->drawPointModel[i]);
            SAFE_DELETE(Model_dtor, self->drawPointGlow[i]);
            SAFE_DELETE(AnmSet_dtor, self->drawPointAnim[i]);
            SAFE_DELETE(AnmSet_dtor, self->drawPointGlowAnim[i]);
        }
        /* Action points. */
        SAFE_DELETE(G3dResource_dtor, self->actionPointRes);
        for (i = 0; i < 20; i++) {
            SAFE_DELETE(Model_dtor, self->actionPointModel[i]);
            SAFE_DELETE(AnmSet_dtor, self->actionPointAnim[i]);
            SAFE_DELETE(Model_dtor, self->actionPointGlow[i]);
            SAFE_DELETE(AnmSet_dtor, self->actionPointGlowAnim[i]);
        }
        /* Goal line, lengths of the segments and lens flare. */
        SAFE_DELETE(G3dResource_dtor, self->goalRes);
        SAFE_DELETE(Model_dtor, self->goalLineModel);
        SAFE_DELETE(AnmSet_dtor, self->goalLineAnim);
        SAFE_DELETE(ModelGroup_dtor, self->goalModel);
        SAFE_DELETE_ARRAY(self->segmentLength);
        SAFE_DELETE(CourseLightGlare_dtor, self->lensFlare);
        __destroy_arr(self->actionPointMtx, Mtx34_dtor, sizeof(self->actionPointMtx[0]), 20);
        __destroy_arr(self->drawPointMtx, Mtx34_dtor, sizeof(self->drawPointMtx[0]), 30);
        Mtx34_dtor(self->goalMtx, -1);
        if (del > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
