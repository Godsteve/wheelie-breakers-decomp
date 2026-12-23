/* game/menu/race_racer_status_hud_2p.c  0x800FE744-0x800FEC80. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800FE744 size 0x53C proven: 0x1ebc object made by RacerStatusHud_Load for up to 2 views */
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

/* Constructor of the race status display for one or two views: clears all pointers to models, textures and
 * animations for eight racers. The parts are loaded later by RacerStatusHud2P_Create. */
RacerStatusHud2P *RacerStatusHud2P_ctor(RacerStatusHud2P *self) {
    s32 i;
    s32 j;
    s32 k;

    /* parts that exist once per racer */
    for (i = 0; i < 8; i++) {
        self->faceModels[i] = NULL;
        self->rankModels[i] = NULL;
        self->models44C[i] = NULL;
        self->faceTextures[i] = NULL;
        self->faceBlends[i] = NULL;
        self->texturesA0[i] = NULL;
        self->texturesC0[i] = NULL;
        self->texturesE0[i] = NULL;
        self->textures100[i] = NULL;
        for (j = 0; j < 3; j++) {
            self->cardTexturesA[i][j] = NULL;
        }
        for (j = 0; j < 6; j++) {
            self->cardTexturesB[i][j] = NULL;
        }
        self->textures240[i] = NULL;
        /* models of the status effects */
        self->models68C[i] = NULL;
        self->models6AC[i] = NULL;
        self->models6CC[i] = NULL;
        self->models6EC[i] = NULL;
        self->models70C[i] = NULL;
        self->models72C[i] = NULL;
        self->models74C[i] = NULL;
        self->models76C[i] = NULL;
        self->models78C[i] = NULL;
        self->models7AC[i] = NULL;
        self->models7CC[i] = NULL;
        self->models7EC[i] = NULL;
        self->models80C[i] = NULL;
        self->models82C[i] = NULL;
        for (j = 0; j < 3; j++) {
            self->cardModelsA[i][j] = NULL;
        }
        for (j = 0; j < 6; j++) {
            self->cardModelsB[i][j] = NULL;
        }
        self->models96C[i] = NULL;
        /* animations of the status effects */
        for (j = 0; j < 4; j++) {
            self->anms98C[i][j] = NULL;
        }
        for (j = 0; j < 4; j++) {
            self->anmsA0C[i][j] = NULL;
        }
        for (j = 0; j < 4; j++) {
            self->anmsA8C[i][j] = NULL;
        }
        for (j = 0; j < 4; j++) {
            self->anmsB0C[i][j] = NULL;
        }
        for (j = 0; j < 6; j++) {
            self->anmsB8C[i][j] = NULL;
        }
        for (j = 0; j < 3; j++) {
            self->anmsC4C[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsCAC[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsCEC[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsD2C[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsD6C[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsDAC[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsDEC[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsE2C[i][j] = NULL;
        }
        for (j = 0; j < 2; j++) {
            self->anmsE6C[i][j] = NULL;
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 2; k++) {
                self->cardAnmsA[i][j][k] = NULL;
            }
        }
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 2; k++) {
                self->cardAnmsB[i][j][k] = NULL;
            }
        }
        for (j = 0; j < 5; j++) {
            self->anms10EC[i][j] = NULL;
        }
    }
    /* lists with several entries per racer: 4 life digits, 3 set cards, 6 hand cards, 10 face animations */
    for (i = 0; i < 8 * 4; i++) {
        self->lifeModels[i] = NULL;
        self->lifeTextures[i] = NULL;
    }
    for (i = 0; i < 8 * 3; i++) {
        self->setCountModels[i] = NULL;
    }
    for (i = 0; i < 8 * 6; i++) {
        self->handCountModels[i] = NULL;
    }
    for (i = 0; i < 8 * 10; i++) {
        self->faceAnms[i] = NULL;
    }
    for (i = 0; i < 8 * 4; i++) {
        self->lifeAnms[i] = NULL;
    }
    for (i = 0; i < 8 * 2; i++) {
        self->anms62C[i] = NULL;
    }
    /* the three animation resources */
    self->res[0] = NULL;
    self->res[1] = NULL;
    self->res[2] = NULL;
    return self;
}
