/* game/race2/race_hud_race_life_hud.c  0x80087EA8-0x80088100. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

RaceLifeHud *RaceLifeHud_ctor(RaceLifeHud *self);

/* 80087EA8 size 0xBC proven: clears 0x138 object */
RaceLifeHud *RaceLifeHud_ctor(RaceLifeHud *self) {
    self->baseModel = NULL;
    self->file0 = NULL;
    self->digitModel[0] = NULL;
    self->file4[0] = NULL;
    self->digitModel[1] = NULL;
    self->file4[1] = NULL;
    self->digitModel[2] = NULL;
    self->file4[2] = NULL;
    self->digitModel[3] = NULL;
    self->file4[3] = NULL;
    self->model30 = NULL;
    self->anm34[0] = NULL;
    self->anm34[1] = NULL;
    self->anm34[2] = NULL;
    self->anm34[3] = NULL;
    self->anm34[4] = NULL;
    self->digitAnm[0][0] = NULL;
    self->digitAnm[0][1] = NULL;
    self->digitAnm[0][2] = NULL;
    self->digitAnm[0][3] = NULL;
    self->digitAnm[0][4] = NULL;
    self->digitAnm[0][5] = NULL;
    self->digitAnm[0][6] = NULL;
    self->digitAnm[1][0] = NULL;
    self->digitAnm[1][1] = NULL;
    self->digitAnm[1][2] = NULL;
    self->digitAnm[1][3] = NULL;
    self->digitAnm[1][4] = NULL;
    self->digitAnm[1][5] = NULL;
    self->digitAnm[1][6] = NULL;
    self->digitAnm[2][0] = NULL;
    self->digitAnm[2][1] = NULL;
    self->digitAnm[2][2] = NULL;
    self->digitAnm[2][3] = NULL;
    self->digitAnm[2][4] = NULL;
    self->digitAnm[2][5] = NULL;
    self->digitAnm[2][6] = NULL;
    self->digitAnm[3][0] = NULL;
    self->digitAnm[3][1] = NULL;
    self->digitAnm[3][2] = NULL;
    self->digitAnm[3][3] = NULL;
    self->digitAnm[3][4] = NULL;
    self->digitAnm[3][5] = NULL;
    self->digitAnm[3][6] = NULL;
    self->anmB8 = NULL;
    return self;
}

/* 80087F64 size 0x19C proven: frees models/anims */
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
