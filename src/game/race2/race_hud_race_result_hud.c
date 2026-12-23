/* game/race2/race_hud_race_result_hud.c  0x8008C7CC-0x8008CD8C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 8008C7CC size 0x290 proven: clears 0x9B8 object */
/* RaceResultHud with the file and animation tables that the header leaves as unknown bytes */
typedef struct ResultHud {
    void *file0[3]; /* 0x0 */
    void *fileC[4]; /* 0xC for buttonModel */
    void *file1C[2][8]; /* 0x1C for rowModel */
    void *unk5C; /* 0x5C */
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    void *modelAC; /* 0xAC */
    void *modelB0; /* 0xB0 */
    void *modelB4; /* 0xB4 */
    void *buttonModel[4]; /* 0xB8 */
    void *rewardModel; /* 0xC8 */
    Anm *rowAnm[2][64]; /* 0xCC */
    Anm *anm2CC; /* 0x2CC */
    Anm *buttonAnm[4][6]; /* 0x2D0 */
    Anm *anm330[2][8]; /* 0x330 */
    RaceResultRow rows[8]; /* 0x370 */
    s32 state; /* 0x770 0..15 */
    s32 nextState; /* 0x774 */
    s32 menuOpen; /* 0x778 */
    s32 unk77C; /* 0x77C -1 at open */
    s32 mode; /* 0x780 1 GP, 2 no ranking */
    s32 visible; /* 0x784 */
    s32 cursor; /* 0x788 */
    s32 buttonCount; /* 0x78C */
    s32 rowCount; /* 0x790 */
    s32 hasReward; /* 0x794 */
    Vec3f pos798; /* 0x798 */
    Vec3f pos7A4; /* 0x7A4 */
    u8 unk7B0[0x54];
    Vec3f pos804; /* 0x804 */
    Vec3f pos810; /* 0x810 */
    Vec3f pos81C; /* 0x81C */
    u8 unk828[0x24];
    Vec3f scale; /* 0x84C */
    void *text858; /* 0x858 */
    void *text85C; /* 0x85C */
    void *text860; /* 0x860 */
    void *racerNames[8]; /* 0x864 */
    void *unk884[8]; /* 0x884 */
    void *helpText[4]; /* 0x8A4 */
    void *buttonText[4]; /* 0x8B4 */
    void *rewardLabel[10]; /* 0x8C4 */
    void *unitText; /* 0x8EC */
    char rewardText[9][0x10]; /* 0x8F0 */
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} ResultHud; /* size 0x9B8 */

/* Constructor of the result screen after a race. Sets every pointer to empty; models and texts are made later. */
ResultHud *RaceResultHud_ctor(ResultHud *self) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        self->titleModel[i] = NULL;
    }
    /* Two sets of 8 rows with 8 animations each. */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            self->rowModel[i][j] = NULL;
            self->file1C[i][j] = NULL;
            self->anm330[i][j] = NULL;
        }
        for (j = 0; j < 64; j++) {
            self->rowAnm[i][j] = NULL;
        }
    }
    self->modelAC = NULL;
    self->modelB0 = NULL;
    self->modelB4 = NULL;
    self->rewardModel = NULL;
    for (i = 0; i < 3; i++) {
        self->file0[i] = NULL;
    }
    /* The buttons at the end, with their texts. */
    for (i = 0; i < 4; i++) {
        self->buttonModel[i] = NULL;
        self->fileC[i] = NULL;
        self->buttonLayout[i] = NULL;
        self->helpText[i] = NULL;
        self->buttonText[i] = NULL;
    }
    self->anm2CC = NULL;
    for (i = 0; i < 24; i++) {
        self->buttonAnm[0][i] = NULL;
    }
    self->unk5C = NULL;
    for (i = 0; i < 8; i++) {
        self->racerNames[i] = NULL;
    }
    for (i = 0; i < 8; i++) {
        self->unk884[i] = NULL;
    }
    for (i = 0; i < 8; i++) {
        self->rowLayout[i] = NULL;
    }
    /* Starts at 1: label 0 is not cleared here. */
    for (i = 1; i < 10; i++) {
        self->rewardLabel[i] = NULL;
    }
    self->unitText = NULL;
    self->layout9A0 = NULL;
    self->layout9B4 = NULL;
    return self;
}

/* 8008CA5C size 0x330 proven: frees models/anims/layouts */
typedef struct ResultHudParts {
    void *file0; /* 0x0 */
    void *file4; /* 0x4 */
    void *file8; /* 0x8 */
    void *buttonFile[4]; /* 0xC */
    void *rowFile[2][8]; /* 0x1C */
    void *res; /* 0x5C */
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    void *modelAC; /* 0xAC */
    void *modelB0; /* 0xB0 */
    void *modelB4; /* 0xB4 */
    void *buttonModel[4]; /* 0xB8 */
    void *modelC8; /* 0xC8 */
    Anm *rowAnm[2][64]; /* 0xCC */
    Anm *anm2CC[1]; /* 0x2CC */
    Anm *buttonAnm[24]; /* 0x2D0 */
    AnmBlend *rowBlend[2][8]; /* 0x330 */
    u8 unk370[0x610];
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} ResultHudParts;
void *Model_dtor(void *self, s32 flags);
void *Anm_dtor(void *self, s32 flags);
void *AnmBlend_dtor(void *self, s32 flags);
void *CTextPaneSet_dtor(void *self, s32 flags);
void *G3dResource_dtor(void *self, s32 flags);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);

/* Destructor of the result screen. Deletes all models, files, animations and text fields; with flags above 0
 * the object itself too. */
ResultHudParts *RaceResultHud_dtor(ResultHudParts *self, s32 flags) {
    s32 j;
    s32 k;
    s32 m;
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 3; i++) {
            if (self->titleModel[i] != NULL) {
                Model_dtor(self->titleModel[i], 1);
                self->titleModel[i] = NULL;
            }
        }
        /* Two sets of 8 rows. */
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 8; k++) {
                if (self->rowModel[j][k] != NULL) {
                    Model_dtor(self->rowModel[j][k], 1);
                    self->rowModel[j][k] = NULL;
                }
                if (self->rowFile[j][k] != NULL) {
                    operator_delete_array(self->rowFile[j][k]);
                    self->rowFile[j][k] = NULL;
                }
                if (self->rowBlend[j][k] != NULL) {
                    AnmBlend_dtor(self->rowBlend[j][k], 1);
                    self->rowBlend[j][k] = NULL;
                }
            }
        }
        if (self->modelAC != NULL) {
            Model_dtor(self->modelAC, 1);
            self->modelAC = NULL;
        }
        if (self->modelB0 != NULL) {
            Model_dtor(self->modelB0, 1);
            self->modelB0 = NULL;
        }
        if (self->modelB4 != NULL) {
            Model_dtor(self->modelB4, 1);
            self->modelB4 = NULL;
        }
        if (self->modelC8 != NULL) {
            Model_dtor(self->modelC8, 1);
            self->modelC8 = NULL;
        }
        if (self->file0 != NULL) {
            operator_delete_array(self->file0);
            self->file0 = NULL;
        }
        if (self->file4 != NULL) {
            operator_delete_array(self->file4);
            self->file4 = NULL;
        }
        if (self->file8 != NULL) {
            operator_delete_array(self->file8);
            self->file8 = NULL;
        }
        /* The 4 buttons with their text fields. */
        for (k = 0; k < 4; k++) {
            if (self->buttonModel[k] != NULL) {
                Model_dtor(self->buttonModel[k], 1);
                self->buttonModel[k] = NULL;
            }
            if (self->buttonFile[k] != NULL) {
                operator_delete_array(self->buttonFile[k]);
                self->buttonFile[k] = NULL;
            }
            if (self->buttonLayout[k] != NULL) {
                CTextPaneSet_dtor(self->buttonLayout[k], 1);
                self->buttonLayout[k] = NULL;
            }
        }
        for (k = 0; k < 2; k++) {
            /* 8 rows with 8 animations each. */
            for (m = 0; m < 64; m++) {
                if (self->rowAnm[k][m] != NULL) {
                    Anm_dtor(self->rowAnm[k][m], 1);
                    self->rowAnm[k][m] = NULL;
                }
            }
        }
        for (k = 0; k < 1; k++) {
            if (self->anm2CC[k] != NULL) {
                Anm_dtor(self->anm2CC[k], 1);
                self->anm2CC[k] = NULL;
            }
        }
        for (k = 0; k < 24; k++) {
            if (self->buttonAnm[k] != NULL) {
                Anm_dtor(self->buttonAnm[k], 1);
                self->buttonAnm[k] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* Text fields of the rows. */
        for (k = 0; k < 8; k++) {
            if (self->rowLayout[k] != NULL) {
                CTextPaneSet_dtor(self->rowLayout[k], 1);
                self->rowLayout[k] = NULL;
            }
        }
        if (self->layout9A0 != NULL) {
            CTextPaneSet_dtor(self->layout9A0, 1);
            self->layout9A0 = NULL;
        }
        if (self->layout9B4 != NULL) {
            CTextPaneSet_dtor(self->layout9B4, 1);
            self->layout9B4 = NULL;
        }
        if (flags > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
