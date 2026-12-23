void Model_dtor(void *model, s16 inCharge);
void Anm_dtor(Anm *anm, s16 inCharge);
void G3dResource_dtor(void *res, s16 inCharge);
void operator_delete_array(void *p);
void __dl__FPv(void *p);

#define SAFE_DELETE(dtor, p) if ((p) != NULL) { dtor((p), 1); (p) = NULL; }
#define SAFE_DELETE_ARRAY(p) if ((p) != NULL) { operator_delete_array(p); (p) = NULL; }

/* Destructor of the life point part of the race display. Deletes all models, files and animations; with
 * inCharge above 0 the object itself too. */
void *RaceLifeHud_dtor(RaceLifeHud *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        SAFE_DELETE(Model_dtor, self->baseModel);
        SAFE_DELETE_ARRAY(self->file0);
        /* The 4 digits. */
        for (i = 0; i < 4; i++) {
            SAFE_DELETE(Model_dtor, self->digitModel[i]);
            SAFE_DELETE_ARRAY(self->file4[i]);
        }
        SAFE_DELETE(Model_dtor, self->model30);
        for (i = 0; i < 5; i++) {
            SAFE_DELETE(Anm_dtor, self->anm34[i]);
        }
        /* 28 = 4 digits with 7 animations each. */
        for (i = 0; i < 28; i++) {
            SAFE_DELETE(Anm_dtor, self->digitAnm[0][i]);
        }
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Anm_dtor, (&self->anmB8)[i]);
        }
        SAFE_DELETE(G3dResource_dtor, self->res14);
        SAFE_DELETE(G3dResource_dtor, self->res18);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
