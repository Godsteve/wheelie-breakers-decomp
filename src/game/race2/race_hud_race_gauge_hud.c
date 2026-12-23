/* game/race2/race_hud_race_gauge_hud.c  0x80084E54-0x8008522C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

RaceGaugeHud *RaceGaugeHud_ctor(RaceGaugeHud *self);

/* 80084E54 size 0x110 proven: clears 0x2A4 object */
RaceGaugeHud *RaceGaugeHud_ctor(RaceGaugeHud *self) {
    self->model3C = NULL;
    self->model40 = NULL;
    self->counterModel[0] = NULL;
    self->file0[1] = NULL;
    self->counterModel[1] = NULL;
    self->file0[2] = NULL;
    self->counterModel[2] = NULL;
    self->file0[3] = NULL;
    self->counterModel[3] = NULL;
    self->file0[4] = NULL;
    self->counterModel[4] = NULL;
    self->file0[5] = NULL;
    self->counterModel[5] = NULL;
    self->file0[6] = NULL;
    self->counterModel[6] = NULL;
    self->file0[7] = NULL;
    self->counterModel[7] = NULL;
    self->file0[8] = NULL;
    self->counterModel[8] = NULL;
    self->file0[9] = NULL;
    self->counterModel[9] = NULL;
    self->file0[0xA] = NULL;
    self->counterModel[0xA] = NULL;
    self->file0[0xB] = NULL;
    self->counterModel[0xB] = NULL;
    self->file0[0xC] = NULL;
    self->chargeModel = NULL;
    self->model78 = NULL;
    self->flagLampModel = NULL;
    self->model80 = NULL;
    self->model84 = NULL;
    self->file0[0] = NULL;
    self->file0[0xD] = NULL;
    self->anm88[0] = NULL;
    self->anm88[1] = NULL;
    self->anm90 = NULL;
    self->counterAnm[0][0] = NULL;
    self->counterAnm[0][1] = NULL;
    self->counterAnm[1][0] = NULL;
    self->counterAnm[1][1] = NULL;
    self->counterAnm[2][0] = NULL;
    self->counterAnm[2][1] = NULL;
    self->counterAnm[3][0] = NULL;
    self->counterAnm[3][1] = NULL;
    self->counterAnm[4][0] = NULL;
    self->counterAnm[4][1] = NULL;
    self->counterAnm[5][0] = NULL;
    self->counterAnm[5][1] = NULL;
    self->counterAnm[6][0] = NULL;
    self->counterAnm[6][1] = NULL;
    self->counterAnm[7][0] = NULL;
    self->counterAnm[7][1] = NULL;
    self->counterAnm[8][0] = NULL;
    self->counterAnm[8][1] = NULL;
    self->counterAnm[9][0] = NULL;
    self->counterAnm[9][1] = NULL;
    self->counterAnm[0xA][0] = NULL;
    self->counterAnm[0xA][1] = NULL;
    self->counterAnm[0xB][0] = NULL;
    self->counterAnm[0xB][1] = NULL;
    self->chargeAnm = NULL;
    self->anmF8 = NULL;
    self->flagLampAnm = NULL;
    self->anm100 = NULL;
    self->anm104[0] = NULL;
    self->anm104[1] = NULL;
    return self;
}

/* 80084F64 size 0x2C8 proven: frees models/anims */
void Model_dtor(void *model, s16 inCharge);
void Anm_dtor(Anm *anm, s16 inCharge);
void G3dResource_dtor(void *res, s16 inCharge);
void operator_delete_array(void *p);
void __dl__FPv(void *p);

#define SAFE_DELETE(dtor, p) if ((p) != NULL) { dtor((p), 1); (p) = NULL; }
#define SAFE_DELETE_ARRAY(p) if ((p) != NULL) { operator_delete_array(p); (p) = NULL; }

/* Destructor of the gauge part of the race display. Deletes all models, files and animations; with inCharge
 * above 0 the object itself too. */
void *RaceGaugeHud_dtor(RaceGaugeHud *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        SAFE_DELETE(Model_dtor, self->model3C);
        SAFE_DELETE(Model_dtor, self->model40);
        /* The 12 counter lamps. */
        for (i = 0; i < 12; i++) {
            SAFE_DELETE(Model_dtor, self->counterModel[i]);
            SAFE_DELETE_ARRAY((self->file0 + 1)[i]);
        }
        SAFE_DELETE(Model_dtor, self->chargeModel);
        SAFE_DELETE(Model_dtor, self->model78);
        SAFE_DELETE(Model_dtor, self->flagLampModel);
        SAFE_DELETE(Model_dtor, self->model80);
        SAFE_DELETE(Model_dtor, self->model84);
        SAFE_DELETE_ARRAY(self->file0[0]);
        SAFE_DELETE_ARRAY(self->file0[13]);
        for (i = 0; i < 2; i++) {
            SAFE_DELETE(Anm_dtor, self->anm88[i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->anm90)[i]);
        }
        /* Two animations per counter lamp. */
        for (i = 0; i < 24; i++) {
            SAFE_DELETE(Anm_dtor, self->counterAnm[0][i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->chargeAnm)[i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->anmF8)[i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->flagLampAnm)[i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->anm100)[i]);
        }
        for (i = 0; i < 2; i++) {
            SAFE_DELETE(Anm_dtor, self->anm104[i]);
        }
        SAFE_DELETE(G3dResource_dtor, self->file0[14]);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
