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
