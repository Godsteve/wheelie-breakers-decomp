/* game/race1/race_stage__80050A8C.c: Stage_Draw. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80050A8C size 0x1D0 likely: draws sky, areas, points and goal line | live: ran only where expected */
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
void *Mtx34_ctor(Mtx34View *mtx);
void *Mtx34_dtor(Mtx34View *mtx, s32 flags);
void Mtx34_Identity(Mtx34View *mtx);
void Mtx34_SetScaleXYZ(Mtx34View *mtx, f32 x, f32 y, f32 z);
void Model_DrawMtx(void *model, void *layer, Mtx34View *mtx, RaceVec3 *scale);
void ModelGroup_Draw(void *group, void *layer, Mtx34View *mtx);

/* Draws the course: areas, sky, draw points, action points and goal line. The solid parts go to the far layer,
 * everything that glows goes to the effect layer. */
void Stage_Draw(StageDrawView *self, void *farLayer, void *skyLayer, void *effectLayer) {
    Mtx34View mtx;
    RaceVec3 scale;

    Mtx34_ctor(&mtx);
    Mtx34_Identity(&mtx);
    /* The course models are ten times too large, so they are drawn at a tenth of their size. */
    scale.x = 0.1f;
    scale.y = 0.1f;
    scale.z = 0.1f;
    if (self->hasBase) {
        Model_DrawMtx(self->areaModels[0], farLayer, &mtx, &scale);
    }
    {
        s32 i;

        for (i = 0; i < self->areaCount; i++) {
            Mtx34_SetScaleXYZ(&mtx, 0.1f, 0.1f, 0.1f);
            /* Each area is tested first and left out when it cannot be seen. */
            ModelGroup_Draw(self->cullers[i], farLayer, &mtx);
        }
    }
    if (self->skyModel != NULL) {
        Model_DrawMtx(self->skyModel, skyLayer, &mtx, &scale);
    }
    {
        s32 i;

        for (i = 0; i < self->drawPointCount; i++) {
            /* Flag 1 = taken; such a point is not drawn until it comes back. */
            if (!(self->drawPointFlags[i] & 1)) {
                Model_DrawMtx(self->drawPointModel[i], farLayer, &self->drawPointMtx[i], NULL);
                Model_DrawMtx(self->drawPointGlow[i], effectLayer, &self->drawPointMtx[i], NULL);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < self->actionPointCount; i++) {
            if (!(self->actionPointFlags[i] & 1)) {
                Model_DrawMtx(self->actionPointModel[i], farLayer, &self->actionPointMtx[i], NULL);
                Model_DrawMtx(self->actionPointGlow[i], effectLayer, &self->actionPointMtx[i], NULL);
            }
        }
    }
    /* Goal line. */
    if (self->goalModel != NULL) {
        ModelGroup_Draw(self->goalModel, effectLayer, &self->goalMtx);
    }
    Mtx34_dtor(&mtx, -1);
}
