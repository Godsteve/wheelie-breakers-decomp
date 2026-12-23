/* game/menu/race_racer_status_hud_2p__80103A5C.c: RacerStatusHud2P_Draw. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 80103A5C size 0x9E0 proven: draws both panels */
#include "wb/menu.h"

#pragma use_lmw_stmw on
typedef struct Anm Anm;
/* every array has one entry per player */
typedef struct RacerStatusHud2P {
    u8 unk0[0x26C];
    void *faceModels[8];        /* 0x26C */
    void *rankModels[8];        /* 0x28C */
    void *lifeModels[8 * 4];     /* 0x2AC one per digit */
    void *setCountModels[8 * 3]; /* 0x32C one per set card */
    void *handCountModels[8 * 6]; /* 0x38C one per hand card */
    void *models44C[8];
    Anm *faceAnms[8][10];       /* 0x46C the first ones are the moods, 6 is the picture */
    Anm *lifeAnms[8][4];        /* 0x5AC */
    Anm *anms62C[8][2];
    void *faceBlends[8];        /* 0x66C */
    void *models68C[8];         /* 0x68C status icons, two rows */
    void *models6AC[8];
    void *models6CC[8];
    void *models6EC[8];
    void *models70C[8];
    void *models72C[8];
    void *models74C[8];
    void *models76C[8];
    void *models78C[8];
    void *models7AC[8];
    void *models7CC[8];
    void *models7EC[8];
    void *models80C[8];
    void *models82C[8];
    void *cardModelsA[8][3];    /* 0x84C */
    void *cardModelsB[8][6];    /* 0x8AC */
    void *models96C[8];
    Anm *anms98C[8][4];         /* 0x98C in all of these [0] is the basic animation */
    Anm *anmsA0C[8][4];
    Anm *anmsA8C[8][4];
    Anm *anmsB0C[8][4];
    Anm *anmsB8C[8][6];         /* two sets of three */
    Anm *anmsC4C[8][3];
    Anm *anmsCAC[8][2];
    Anm *anmsCEC[8][2];
    Anm *anmsD2C[8][2];
    Anm *anmsD6C[8][2];
    Anm *anmsDAC[8][2];
    Anm *anmsDEC[8][2];
    Anm *anmsE2C[8][2];
    Anm *anmsE6C[8][2];
    Anm *cardAnmsA[8][3][2];    /* 0xEAC */
    Anm *cardAnmsB[8][6][2];    /* 0xF6C */
    Anm *anms10EC[8][5];
    s32 isActive;               /* 0x118C */
    s32 visible[8];             /* 0x1190 */
    s32 racer[8];               /* 0x11B0 */
    s32 faceBase[8];            /* 0x11D0 first picture of the character */
    s32 mood[8];                /* 0x11F0 */
    s32 unk1210[8];
    s32 rank[8];                /* 0x1230 -1: not shown */
    s32 setCount[8];
    s32 handCount[8];
    s32 unk1290[8];
    s32 state12B0[8];           /* status icons: 0 hidden, else the running animation */
    s32 state12D0[8];
    s32 state12F0[8];
    s32 state1310[8];
    s32 state1330[8];
    s32 state1350[8];
    s32 state1370[8];
    s32 state1390[8];
    s32 state13B0[8];
    s32 state13D0[8];
    s32 state13F0[8];
    s32 state1410[8];
    s32 state1430[8];
    s32 state1450[8];
    s32 cardVisibleA[8][3];     /* 0x1470 */
    s32 cardVisibleB[8][6];     /* 0x14D0 */
    s32 state1590[8];
    Vec3f facePos[8];           /* 0x15B0 */
    Vec3f lifePos[8 * 4];        /* 0x1610 */
    Vec3f setCountPos[8 * 3];    /* 0x1790 */
    Vec3f handCountPos[8 * 6];   /* 0x18B0 */
    Vec3f statusPos[8];         /* 0x1AF0 */
    Vec3f cardPosA[8][3];       /* 0x1B50 */
    Vec3f cardPosB[8][6];       /* 0x1C70 */
    Vec3f scale;                /* 0x1EB0 */
} RacerStatusHud2P;

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const Vec3f *scale);

/* draws a model over the ones drawn before at the same place */
#define DRAW_ABOVE(model, place)              \
    base = &(place);                          \
    pos.x = base->x;                          \
    pos.y = base->y;                          \
    pos.z = base->z;                          \
    pos.y += height;                          \
    Mtx34_SetTrans(&mtx, &pos);               \
    Mtx34_Scale(&mtx, &self->scale);          \
    Model_DrawMtx(model, layer, &mtx, NULL)

#define DRAW_STATUS(state, models)                           \
    if (self->state[i] != 0) {                               \
        DRAW_ABOVE(self->models[i], self->statusPos[self->racer[i]]); \
        height += 0.005f;                                    \
    }

/* Draws the race status display for one or two views: for each visible racer the face, rank, life, set cards,
 * hand cards, result label and all running effects. */
void RacerStatusHud2P_Draw(RacerStatusHud2P *self) {
    if (self->isActive != 0) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        s32 i;
        s32 j;

        for (i = 0; i < 8; i++) {
            if (self->visible[i] != 0) {
                Mtx34 mtx;
                Vec3f pos;
                const Vec3f *base;
                f32 height;

                Mtx34_ctor(&mtx);
                /* parts at the same place are drawn a little higher each time, so they do not flicker */
                height = 0.0f;
                Mtx34_SetTrans(&mtx, &self->facePos[self->racer[i]]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->faceModels[i], layer, &mtx, NULL);
                height += 0.005f;
                /* badge on the face */
                if (self->rank[i] >= 0) {
                    DRAW_ABOVE(self->rankModels[i], self->facePos[self->racer[i]]);
                    height += 0.005f;
                }
                /* four life digits */
                for (j = 0; j < 4; j++) {
                    Mtx34_SetTrans(&mtx, &self->lifePos[self->racer[i] * 4 + j]);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->lifeModels[i * 4 + j], layer, &mtx, NULL);
                }
                /* one small card for each set card and each hand card */
                for (j = 0; j < self->setCount[i]; j++) {
                    Mtx34_SetTrans(&mtx, &self->setCountPos[self->racer[i] * 3 + j]);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->setCountModels[i * 3 + j], layer, &mtx, NULL);
                }
                for (j = 0; j < self->handCount[i]; j++) {
                    Mtx34_SetTrans(&mtx, &self->handCountPos[self->racer[i] * 6 + j]);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->handCountModels[i * 6 + j], layer, &mtx, NULL);
                }
                /* result label (RETIRE or Finish) */
                if (self->unk1290[i] != -1) {
                    DRAW_ABOVE(self->models44C[i], self->facePos[self->racer[i]]);
                }
                height = 0.0f;
                /* status effects that are switched on */
                DRAW_STATUS(state12B0, models68C)
                DRAW_STATUS(state12D0, models6AC)
                DRAW_STATUS(state12F0, models6CC)
                DRAW_STATUS(state1310, models6EC)
                DRAW_STATUS(state1330, models70C)
                DRAW_STATUS(state1350, models72C)
                DRAW_STATUS(state1370, models74C)
                DRAW_STATUS(state1390, models76C)
                DRAW_STATUS(state13B0, models78C)
                DRAW_STATUS(state13D0, models7AC)
                DRAW_STATUS(state13F0, models7CC)
                DRAW_STATUS(state1410, models7EC)
                DRAW_STATUS(state1430, models80C)
                DRAW_STATUS(state1450, models82C)
                for (j = 0; j < 3; j++) {
                    /* effects over the set cards */
                    if (self->cardVisibleA[i][j] != 0) {
                        Mtx34_SetTrans(&mtx, &self->cardPosA[self->racer[i]][j]);
                        Mtx34_Scale(&mtx, &self->scale);
                        Model_DrawMtx(self->cardModelsA[i][j], layer, &mtx, NULL);
                    }
                }
                for (j = 0; j < 6; j++) {
                    /* effects over the hand cards */
                    if (self->cardVisibleB[i][j] != 0) {
                        Mtx34_SetTrans(&mtx, &self->cardPosB[self->racer[i]][j]);
                        Mtx34_Scale(&mtx, &self->scale);
                        Model_DrawMtx(self->cardModelsB[i][j], layer, &mtx, NULL);
                    }
                }
                /* picture of the card that was just used */
                if (self->state1590[i] != 0) {
                    DRAW_ABOVE(self->models96C[i], self->statusPos[self->racer[i]]);
                }
                Mtx34_dtor(&mtx, -1);
            }
        }
    }
}
