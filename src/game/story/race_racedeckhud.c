/* game/story/race_racedeckhud.c  0x800C5D1C-0x800C5F54. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 RaceDeckHud_ctor(void *arg0);

/* 800C5D1C size 0x48 tested: slot +54 of the HUD manager | live: off: fields stay 4C / not freed */
s32 RaceDeckHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    return (s32) arg0;
}

/* 800C5D64 size 0x1F0 tested: frees models and anims | live: off: fields stay 4C / not freed */
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);

typedef struct RaceDeckHud {
    void *cardTexData[2];       /* 0x00 */
    void *texData;              /* 0x08 */
    void *res;                  /* 0x0C */
    void *cardRes;              /* 0x10 */
    void *models14[3];          /* 0x14 */
    void *cardModels[2];        /* 0x20 */
    void *model28;              /* 0x28 */
    void *anims2C[1];           /* 0x2C */
    void *anims30[1];           /* 0x30 */
    void *anims34[2];           /* 0x34 */
    void *anims3C[3];           /* 0x3C */
} RaceDeckHud;

/* Destructor of the display of the deck. Frees all models, animations and file data it owns; the memory of the
 * object itself is freed only when flag is above 0. */
RaceDeckHud *RaceDeckHud_dtor(RaceDeckHud *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        /* Four single models. */
        if (self->models14[0] != NULL) {
            Model_dtor(self->models14[0], 1);
            self->models14[0] = NULL;
        }
        if (self->models14[1] != NULL) {
            Model_dtor(self->models14[1], 1);
            self->models14[1] = NULL;
        }
        if (self->models14[2] != NULL) {
            Model_dtor(self->models14[2], 1);
            self->models14[2] = NULL;
        }
        if (self->model28 != NULL) {
            Model_dtor(self->model28, 1);
            self->model28 = NULL;
        }
        /* The file data they were made from. */
        if (self->texData != NULL) {
            operator_delete_array(self->texData);
            self->texData = NULL;
        }
        for (i = 0; i < 2; i++) {
            /* Two more models with their own file data. */
            if (self->cardModels[i] != NULL) {
                Model_dtor(self->cardModels[i], 1);
                self->cardModels[i] = NULL;
            }
            if (self->cardTexData[i] != NULL) {
                operator_delete_array(self->cardTexData[i]);
                self->cardTexData[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            /* Seven animations in four groups. */
            if (self->anims2C[i] != NULL) {
                Anm_dtor(self->anims2C[i], 1);
                self->anims2C[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->anims30[i] != NULL) {
                Anm_dtor(self->anims30[i], 1);
                self->anims30[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (self->anims34[i] != NULL) {
                Anm_dtor(self->anims34[i], 1);
                self->anims34[i] = NULL;
            }
        }
        for (i = 0; i < 3; i++) {
            if (self->anims3C[i] != NULL) {
                Anm_dtor(self->anims3C[i], 1);
                self->anims3C[i] = NULL;
            }
        }
        /* The two layout files. */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->cardRes != NULL) {
            G3dResource_dtor(self->cardRes, 1);
            self->cardRes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
