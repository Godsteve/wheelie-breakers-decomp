/* game/race1/race_stage__8004F884.c: Stage_ctor. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 8004F884 size 0x244 likely: stores this in gStage and builds the matrix arrays | live: ran only where expected */
#include "wb/race1.h"

typedef struct Mtx34View { f32 m[3][4]; } Mtx34View;
typedef struct StageDrawView {
    void *res;
    void **areaModels;            /* 0x4 */
    void **cullers;               /* 0x8 ModelGroup */
    void **areaAnims;
    s32 modelCount;
    s32 areaCount;                /* 0x14 */
    u8 hasBase;                   /* 0x18 */
    void *skyModel;               /* 0x1C */
    void *posModel;
    void *drawPointModel[30];     /* 0x24 */
    void *drawPointAnim[30];
    void *drawPointGlow[30];      /* 0x114, drawn in the effect layer */
    void *drawPointGlowAnim[30];
    void *actionPointRes;
    void *actionPointModel[30];   /* 0x208 */
    void *actionPointAnim[30];
    void *actionPointGlow[30];    /* 0x2F8, drawn in the effect layer */
    void *actionPointGlowAnim[30];
    void *unk3E8[3];
    void *goalModel;              /* 0x3F4 ModelGroup */
    Mtx34View goalMtx;            /* 0x3F8 */
    void *unk428;
    void *hit;                    /* 0x42C */
    void *hitGroup;
    void *path;
    void *aiPath;
    void *outlineLeft;
    void *outlineRight;           /* 0x440 */
    u8 unk444[0x20];
    s32 drawPointCount;           /* 0x464 */
    RaceVec3 drawPointPos[30];
    Mtx34View drawPointMtx[30];   /* 0x5D0 */
    s16 drawPointFlags[30];       /* 0xB70, 1 taken */
    s16 drawPointTimer[30];
    s32 actionPointCount;         /* 0xBE8 */
    RaceVec3 actionPointPos[20];
    Mtx34View actionPointMtx[20]; /* 0xCDC */
    s16 actionPointFlags[20];     /* 0x109C */
    u8 unk10C4[0x146E];
    u8 unk2532;                   /* 0x2532 */
    u8 unk2533[3];
    s16 unk2536;                  /* 0x2536 */
    u8 unk2538[0x3CC];
    f32 *segmentLength;           /* 0x2904 */
    f32 goalDistance;
    u8 bikeColor[3][3];           /* 0x290C */
    void *lensFlare;              /* 0x2918 */
    s32 viewCount;
    u8 unk2920[4];
} StageDrawView;
extern StageDrawView *gStage;
void *Mtx34_ctor(Mtx34View *mtx);
void *Mtx34_dtor(Mtx34View *mtx, s32 flags);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);

/* Constructor of a course: all models and lists are empty. gStage points to it afterwards. */
StageDrawView *Stage_ctor(StageDrawView *self) {
    s32 i;

    Mtx34_ctor(&self->goalMtx);
    /* Room for up to 30 draw points and 20 action points. */
    __construct_array(self->drawPointMtx, Mtx34_ctor, Mtx34_dtor, sizeof(Mtx34View), 30);
    __construct_array(self->actionPointMtx, Mtx34_ctor, Mtx34_dtor, sizeof(Mtx34View), 20);
    self->res = NULL;
    self->areaModels = NULL;
    self->cullers = NULL;
    self->skyModel = NULL;
    self->posModel = NULL;
    self->areaAnims = NULL;
    self->unk428 = NULL;
    self->hit = NULL;
    self->hitGroup = NULL;
    self->path = NULL;
    self->aiPath = NULL;
    self->outlineLeft = NULL;
    self->outlineRight = NULL;
    self->drawPointCount = 0;
    for (i = 0; i < 30; i++) {
        self->drawPointModel[i] = NULL;
        self->drawPointGlow[i] = NULL;
        self->drawPointAnim[i] = NULL;
        self->drawPointGlowAnim[i] = NULL;
    }
    self->actionPointRes = NULL;
    self->actionPointCount = 0;
    for (i = 0; i < 20; i++) {
        self->actionPointModel[i] = NULL;
        self->actionPointAnim[i] = NULL;
        self->actionPointGlow[i] = NULL;
        self->actionPointGlowAnim[i] = NULL;
    }
    self->unk3E8[0] = NULL;
    self->unk3E8[1] = NULL;
    self->unk3E8[2] = NULL;
    self->goalModel = NULL;
    self->unk2532 = 0;
    self->unk2536 = -1;
    for (i = 0; i < 3; i++) {
        s32 j;

        for (j = 0; j < 3; j++) {
            /* Bike colours for three kinds of ground, white at first. */
            self->bikeColor[i][j] = 255;
        }
    }
    self->modelCount = 0;
    self->segmentLength = NULL;
    gStage = self;
    self->lensFlare = NULL;
    return self;
}
