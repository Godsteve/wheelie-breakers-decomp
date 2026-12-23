/* game/menu/race_racer_status_hud_2p__800FEC80.c: RacerStatusHud2P_dtor. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 800FEC80 size 0x88C proven: frees models, anims, textures */
#include "wb/menu.h"

typedef struct Anm Anm;
/* every array has one entry per player */
typedef struct RacerStatusHud2P {
    void *faceTextures[8];      /* 0x000 */
    void *lifeTextures[8 * 4];  /* 0x020 */
    void *texturesA0[8];
    void *texturesC0[8];
    void *texturesE0[8];
    void *textures100[8];
    void *cardTexturesA[8][3];  /* 0x120 */
    void *cardTexturesB[8][6];  /* 0x180 */
    void *textures240[8];
    void *res[3];               /* 0x260 */
    void *faceModels[8];        /* 0x26C */
    void *rankModels[8];        /* 0x28C */
    void *lifeModels[8 * 4];     /* 0x2AC one per digit */
    void *setCountModels[8 * 3]; /* 0x32C one per set card */
    void *handCountModels[8 * 6]; /* 0x38C one per hand card */
    void *models44C[8];
    Anm *faceAnms[8 * 10];       /* 0x46C the first ones are the moods, 6 is the picture */
    Anm *lifeAnms[8 * 4];        /* 0x5AC */
    Anm *anms62C[8 * 2];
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

void *Model_dtor(void *self, s32 destroy);
void *Anm_dtor(Anm *self, s32 destroy);
void *AnmBlend_dtor(void *self, s32 destroy);
void *G3dResource_dtor(void *self, s32 destroy);
void operator_delete_array(void *memory);
void __dl__FPv(void *memory);

/* Destructor of the race status display for one or two views: frees all models, texture copies, animations and
 * the three resources. Frees the object too if destroy is above 0. */
RacerStatusHud2P *RacerStatusHud2P_dtor(RacerStatusHud2P *self, s32 destroy) {
    s32 i;
    s32 j;
    s32 k;

    if (self != NULL) {
        /* parts that exist once per racer */
        for (i = 0; i < 8; i++) {
            if (self->faceModels[i] != NULL) {
                Model_dtor(self->faceModels[i], 1);
                self->faceModels[i] = NULL;
            }
            if (self->rankModels[i] != NULL) {
                Model_dtor(self->rankModels[i], 1);
                self->rankModels[i] = NULL;
            }
            if (self->models44C[i] != NULL) {
                Model_dtor(self->models44C[i], 1);
                self->models44C[i] = NULL;
            }
            /* copies of model files, made by RacerStatusHud2P_Create */
            if (self->faceTextures[i] != NULL) {
                operator_delete_array(self->faceTextures[i]);
                self->faceTextures[i] = NULL;
            }
            if (self->faceBlends[i] != NULL) {
                AnmBlend_dtor(self->faceBlends[i], 1);
                self->faceBlends[i] = NULL;
            }
            if (self->texturesA0[i] != NULL) {
                operator_delete_array(self->texturesA0[i]);
                self->texturesA0[i] = NULL;
            }
            if (self->texturesC0[i] != NULL) {
                operator_delete_array(self->texturesC0[i]);
                self->texturesC0[i] = NULL;
            }
            if (self->texturesE0[i] != NULL) {
                operator_delete_array(self->texturesE0[i]);
                self->texturesE0[i] = NULL;
            }
            if (self->textures100[i] != NULL) {
                operator_delete_array(self->textures100[i]);
                self->textures100[i] = NULL;
            }
            for (j = 0; j < 3; j++) {
                /* A: effects on the 3 set cards */
                if (self->cardTexturesA[i][j] != NULL) {
                    operator_delete_array(self->cardTexturesA[i][j]);
                    self->cardTexturesA[i][j] = NULL;
                }
            }
            for (j = 0; j < 6; j++) {
                /* B: effects on the 6 hand cards */
                if (self->cardTexturesB[i][j] != NULL) {
                    operator_delete_array(self->cardTexturesB[i][j]);
                    self->cardTexturesB[i][j] = NULL;
                }
            }
            if (self->textures240[i] != NULL) {
                operator_delete_array(self->textures240[i]);
                self->textures240[i] = NULL;
            }
            /* models of the status effects */
            if (self->models68C[i] != NULL) {
                Model_dtor(self->models68C[i], 1);
                self->models68C[i] = NULL;
            }
            if (self->models6AC[i] != NULL) {
                Model_dtor(self->models6AC[i], 1);
                self->models6AC[i] = NULL;
            }
            if (self->models6CC[i] != NULL) {
                Model_dtor(self->models6CC[i], 1);
                self->models6CC[i] = NULL;
            }
            if (self->models6EC[i] != NULL) {
                Model_dtor(self->models6EC[i], 1);
                self->models6EC[i] = NULL;
            }
            if (self->models70C[i] != NULL) {
                Model_dtor(self->models70C[i], 1);
                self->models70C[i] = NULL;
            }
            if (self->models72C[i] != NULL) {
                Model_dtor(self->models72C[i], 1);
                self->models72C[i] = NULL;
            }
            if (self->models74C[i] != NULL) {
                Model_dtor(self->models74C[i], 1);
                self->models74C[i] = NULL;
            }
            if (self->models76C[i] != NULL) {
                Model_dtor(self->models76C[i], 1);
                self->models76C[i] = NULL;
            }
            if (self->models78C[i] != NULL) {
                Model_dtor(self->models78C[i], 1);
                self->models78C[i] = NULL;
            }
            if (self->models7AC[i] != NULL) {
                Model_dtor(self->models7AC[i], 1);
                self->models7AC[i] = NULL;
            }
            if (self->models7CC[i] != NULL) {
                Model_dtor(self->models7CC[i], 1);
                self->models7CC[i] = NULL;
            }
            if (self->models7EC[i] != NULL) {
                Model_dtor(self->models7EC[i], 1);
                self->models7EC[i] = NULL;
            }
            if (self->models80C[i] != NULL) {
                Model_dtor(self->models80C[i], 1);
                self->models80C[i] = NULL;
            }
            if (self->models82C[i] != NULL) {
                Model_dtor(self->models82C[i], 1);
                self->models82C[i] = NULL;
            }
            for (j = 0; j < 3; j++) {
                /* effects on the set cards and hand cards */
                if (self->cardModelsA[i][j] != NULL) {
                    Model_dtor(self->cardModelsA[i][j], 1);
                    self->cardModelsA[i][j] = NULL;
                }
            }
            for (j = 0; j < 6; j++) {
                if (self->cardModelsB[i][j] != NULL) {
                    Model_dtor(self->cardModelsB[i][j], 1);
                    self->cardModelsB[i][j] = NULL;
                }
            }
            if (self->models96C[i] != NULL) {
                Model_dtor(self->models96C[i], 1);
                self->models96C[i] = NULL;
            }
            for (k = 0; k < 4; k++) {
                /* animations of the status effects, in the order of their models */
                if (self->anms98C[i][k] != NULL) {
                    Anm_dtor(self->anms98C[i][k], 1);
                    self->anms98C[i][k] = NULL;
                }
            }
            for (k = 0; k < 4; k++) {
                if (self->anmsA0C[i][k] != NULL) {
                    Anm_dtor(self->anmsA0C[i][k], 1);
                    self->anmsA0C[i][k] = NULL;
                }
            }
            for (k = 0; k < 4; k++) {
                if (self->anmsA8C[i][k] != NULL) {
                    Anm_dtor(self->anmsA8C[i][k], 1);
                    self->anmsA8C[i][k] = NULL;
                }
            }
            for (k = 0; k < 4; k++) {
                if (self->anmsB0C[i][k] != NULL) {
                    Anm_dtor(self->anmsB0C[i][k], 1);
                    self->anmsB0C[i][k] = NULL;
                }
            }
            for (k = 0; k < 6; k++) {
                if (self->anmsB8C[i][k] != NULL) {
                    Anm_dtor(self->anmsB8C[i][k], 1);
                    self->anmsB8C[i][k] = NULL;
                }
            }
            for (k = 0; k < 3; k++) {
                if (self->anmsC4C[i][k] != NULL) {
                    Anm_dtor(self->anmsC4C[i][k], 1);
                    self->anmsC4C[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsCAC[i][k] != NULL) {
                    Anm_dtor(self->anmsCAC[i][k], 1);
                    self->anmsCAC[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsCEC[i][k] != NULL) {
                    Anm_dtor(self->anmsCEC[i][k], 1);
                    self->anmsCEC[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsD2C[i][k] != NULL) {
                    Anm_dtor(self->anmsD2C[i][k], 1);
                    self->anmsD2C[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsD6C[i][k] != NULL) {
                    Anm_dtor(self->anmsD6C[i][k], 1);
                    self->anmsD6C[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsDAC[i][k] != NULL) {
                    Anm_dtor(self->anmsDAC[i][k], 1);
                    self->anmsDAC[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsDEC[i][k] != NULL) {
                    Anm_dtor(self->anmsDEC[i][k], 1);
                    self->anmsDEC[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsE2C[i][k] != NULL) {
                    Anm_dtor(self->anmsE2C[i][k], 1);
                    self->anmsE2C[i][k] = NULL;
                }
            }
            for (k = 0; k < 2; k++) {
                if (self->anmsE6C[i][k] != NULL) {
                    Anm_dtor(self->anmsE6C[i][k], 1);
                    self->anmsE6C[i][k] = NULL;
                }
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 2; k++) {
                    /* two animations for each card effect */
                    if (self->cardAnmsA[i][j][k] != NULL) {
                        Anm_dtor(self->cardAnmsA[i][j][k], 1);
                        self->cardAnmsA[i][j][k] = NULL;
                    }
                }
            }
            for (j = 0; j < 6; j++) {
                for (k = 0; k < 2; k++) {
                    if (self->cardAnmsB[i][j][k] != NULL) {
                        Anm_dtor(self->cardAnmsB[i][j][k], 1);
                        self->cardAnmsB[i][j][k] = NULL;
                    }
                }
            }
            for (k = 0; k < 5; k++) {
                /* animations of the picture of the used card */
                if (self->anms10EC[i][k] != NULL) {
                    Anm_dtor(self->anms10EC[i][k], 1);
                    self->anms10EC[i][k] = NULL;
                }
            }
        }
        /* lists with several entries per racer */
        for (i = 0; i < 8 * 4; i++) {
            if (self->lifeModels[i] != NULL) {
                Model_dtor(self->lifeModels[i], 1);
                self->lifeModels[i] = NULL;
            }
            if (self->lifeTextures[i] != NULL) {
                operator_delete_array(self->lifeTextures[i]);
                self->lifeTextures[i] = NULL;
            }
        }
        for (i = 0; i < 8 * 3; i++) {
            if (self->setCountModels[i] != NULL) {
                Model_dtor(self->setCountModels[i], 1);
                self->setCountModels[i] = NULL;
            }
        }
        for (i = 0; i < 8 * 6; i++) {
            if (self->handCountModels[i] != NULL) {
                Model_dtor(self->handCountModels[i], 1);
                self->handCountModels[i] = NULL;
            }
        }
        for (i = 0; i < 8 * 10; i++) {
            if (self->faceAnms[i] != NULL) {
                Anm_dtor(self->faceAnms[i], 1);
                self->faceAnms[i] = NULL;
            }
        }
        for (i = 0; i < 8 * 4; i++) {
            if (self->lifeAnms[i] != NULL) {
                Anm_dtor(self->lifeAnms[i], 1);
                self->lifeAnms[i] = NULL;
            }
        }
        for (i = 0; i < 8 * 2; i++) {
            if (self->anms62C[i] != NULL) {
                Anm_dtor(self->anms62C[i], 1);
                self->anms62C[i] = NULL;
            }
        }
        /* the three animation resources */
        if (self->res[0] != NULL) {
            G3dResource_dtor(self->res[0], 1);
            self->res[0] = NULL;
        }
        if (self->res[1] != NULL) {
            G3dResource_dtor(self->res[1], 1);
            self->res[1] = NULL;
        }
        if (self->res[2] != NULL) {
            G3dResource_dtor(self->res[2], 1);
            self->res[2] = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
