/* game/story/race_racenoticehud.c  0x800C1D58-0x800C2328. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 RaceNoticeHud_ctor(void *arg0);

/* 800C1D58 size 0x114 tested: slot +44 of the HUD manager; what it shows is not confirmed | live: off: fields stay 4C / not freed */
s32 RaceNoticeHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xE0) = 0;
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
    M2C_FIELD(arg0, s32 *, 0xF0) = 0;
    M2C_FIELD(arg0, s32 *, 0xF4) = 0;
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    M2C_FIELD(arg0, s32 *, 0x100) = 0;
    M2C_FIELD(arg0, s32 *, 0x104) = 0;
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    M2C_FIELD(arg0, s32 *, 0x10C) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    return (s32) arg0;
}

/* 800C1E6C size 0x4BC tested: frees models and anims | live: off: fields stay 4C / not freed */
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);

typedef struct RaceNoticeHud {
    void *texData;              /* 0x00 */
    void *digitTexData[6];      /* 0x04 */
    void *res;                  /* 0x1C */
    void *digitRes;             /* 0x20 */
    void *model24;              /* 0x24 */
    void *model28;              /* 0x28 */
    void *model2C;              /* 0x2C */
    void *model30;              /* 0x30 */
    void *model34;              /* 0x34 */
    void *model38;              /* 0x38 */
    void *model3C;              /* 0x3C */
    void *model40;              /* 0x40 */
    void *model44;              /* 0x44 */
    void *model48;              /* 0x48 */
    void *model4C;              /* 0x4C */
    void *model50;              /* 0x50 */
    void *model54;              /* 0x54 */
    void *model58;              /* 0x58 */
    void *model5C;              /* 0x5C */
    void *digitModels[6];       /* 0x60 */
    void *anims78[2];           /* 0x78 */
    void *anims80[4];           /* 0x80 */
    void *anims90[1];           /* 0x90 */
    void *anims94[1];           /* 0x94 */
    void *anims98[1];           /* 0x98 */
    void *anims9C[1];           /* 0x9C */
    void *animsA0[1];           /* 0xA0 */
    void *animsA4[1];           /* 0xA4 */
    void *animsA8[1];           /* 0xA8 */
    void *animsAC[1];           /* 0xAC */
    void *animsB0[1];           /* 0xB0 */
    void *animsB4[1];           /* 0xB4 */
    void *animsB8[1];           /* 0xB8 */
    void *animsBC[2];           /* 0xBC */
    void *animsC4[2];           /* 0xC4 */
    void *animsCC[18];          /* 0xCC */
} RaceNoticeHud;

/* Destructor of the display with the race notices (countdown, GOAL, VICTORY and so on). Frees all models,
 * animations and file data it owns; the memory of the object itself is freed only when flag is above 0. */
RaceNoticeHud *RaceNoticeHud_dtor(RaceNoticeHud *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        /* The models of the notices. */
        if (self->model24 != NULL) {
            Model_dtor(self->model24, 1);
            self->model24 = NULL;
        }
        if (self->model28 != NULL) {
            Model_dtor(self->model28, 1);
            self->model28 = NULL;
        }
        if (self->model2C != NULL) {
            Model_dtor(self->model2C, 1);
            self->model2C = NULL;
        }
        if (self->model30 != NULL) {
            Model_dtor(self->model30, 1);
            self->model30 = NULL;
        }
        if (self->model34 != NULL) {
            Model_dtor(self->model34, 1);
            self->model34 = NULL;
        }
        if (self->model38 != NULL) {
            Model_dtor(self->model38, 1);
            self->model38 = NULL;
        }
        if (self->model3C != NULL) {
            Model_dtor(self->model3C, 1);
            self->model3C = NULL;
        }
        if (self->model40 != NULL) {
            Model_dtor(self->model40, 1);
            self->model40 = NULL;
        }
        if (self->model44 != NULL) {
            Model_dtor(self->model44, 1);
            self->model44 = NULL;
        }
        if (self->model48 != NULL) {
            Model_dtor(self->model48, 1);
            self->model48 = NULL;
        }
        if (self->model4C != NULL) {
            Model_dtor(self->model4C, 1);
            self->model4C = NULL;
        }
        if (self->model50 != NULL) {
            Model_dtor(self->model50, 1);
            self->model50 = NULL;
        }
        if (self->model54 != NULL) {
            Model_dtor(self->model54, 1);
            self->model54 = NULL;
        }
        if (self->model58 != NULL) {
            Model_dtor(self->model58, 1);
            self->model58 = NULL;
        }
        if (self->model5C != NULL) {
            Model_dtor(self->model5C, 1);
            self->model5C = NULL;
        }
        /* The file data the models were made from. */
        if (self->texData != NULL) {
            operator_delete_array(self->texData);
            self->texData = NULL;
        }
        /* The six digits of the time. */
        for (i = 0; i < 6; i++) {
            if (self->digitModels[i] != NULL) {
                Model_dtor(self->digitModels[i], 1);
                self->digitModels[i] = NULL;
            }
            if (self->digitTexData[i] != NULL) {
                operator_delete_array(self->digitTexData[i]);
                self->digitTexData[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            /* The animations: one, two or four per notice, three for each digit (18). */
            if (self->anims78[i] != NULL) {
                Anm_dtor(self->anims78[i], 1);
                self->anims78[i] = NULL;
            }
        }
        for (i = 0; i < 4; i++) {
            if (self->anims80[i] != NULL) {
                Anm_dtor(self->anims80[i], 1);
                self->anims80[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->anims90[i] != NULL) {
                Anm_dtor(self->anims90[i], 1);
                self->anims90[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->anims94[i] != NULL) {
                Anm_dtor(self->anims94[i], 1);
                self->anims94[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->anims98[i] != NULL) {
                Anm_dtor(self->anims98[i], 1);
                self->anims98[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->anims9C[i] != NULL) {
                Anm_dtor(self->anims9C[i], 1);
                self->anims9C[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsA0[i] != NULL) {
                Anm_dtor(self->animsA0[i], 1);
                self->animsA0[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsA4[i] != NULL) {
                Anm_dtor(self->animsA4[i], 1);
                self->animsA4[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsA8[i] != NULL) {
                Anm_dtor(self->animsA8[i], 1);
                self->animsA8[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsAC[i] != NULL) {
                Anm_dtor(self->animsAC[i], 1);
                self->animsAC[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsB0[i] != NULL) {
                Anm_dtor(self->animsB0[i], 1);
                self->animsB0[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsB4[i] != NULL) {
                Anm_dtor(self->animsB4[i], 1);
                self->animsB4[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->animsB8[i] != NULL) {
                Anm_dtor(self->animsB8[i], 1);
                self->animsB8[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (self->animsBC[i] != NULL) {
                Anm_dtor(self->animsBC[i], 1);
                self->animsBC[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (self->animsC4[i] != NULL) {
                Anm_dtor(self->animsC4[i], 1);
                self->animsC4[i] = NULL;
            }
        }
        for (i = 0; i < 18; i++) {
            if (self->animsCC[i] != NULL) {
                Anm_dtor(self->animsCC[i], 1);
                self->animsCC[i] = NULL;
            }
        }
        /* The two layout files. */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->digitRes != NULL) {
            G3dResource_dtor(self->digitRes, 1);
            self->digitRes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
