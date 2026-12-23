/* animation part of RaceCardHud: 0x3F0 to 0x45B are plain animation arrays */
typedef struct RaceCardHudAnms {
    u8 unk0[0x3F0];
    Anm *anm3F0[6]; /* 0x3F0 */
    Anm *anm408[3]; /* 0x408 */
    Anm *anm414[12]; /* 0x414 */
    Anm *anm444[6]; /* 0x444 */
} RaceCardHudAnms;
void Model_dtor(void *model, s16 inCharge);
void Anm_dtor(Anm *anm, s16 inCharge);
void G3dResource_dtor(void *res, s16 inCharge);
void operator_delete_array(void *p);
void __dl__FPv(void *p);
void AnmBlend_dtor(AnmBlend *blend, s16 inCharge);
void *CTextPaneSet_dtor(void *panes, s32 inCharge);

#define SAFE_DELETE(dtor, p) if ((p) != NULL) { dtor((p), 1); (p) = NULL; }
#define SAFE_DELETE_ARRAY(p) if ((p) != NULL) { operator_delete_array(p); (p) = NULL; }

/* Destructor of the card part of the race display. Deletes all models, files, animations and texts; with
 * inCharge above 0 the object itself too. */
void *RaceCardHud_dtor(RaceCardHud *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        /* Models and files of the 6 hand cards. */
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Model_dtor, self->handModel[i]);
            SAFE_DELETE(Model_dtor, self->modelC8[i]);
            SAFE_DELETE(Model_dtor, self->handOverlayModel[i]);
            SAFE_DELETE_ARRAY(self->file0[i]);
            SAFE_DELETE_ARRAY(self->file4C[i]);
            SAFE_DELETE(AnmBlend_dtor, self->handBlend[i]);
        }
        /* Models and files of the 3 set cards. */
        for (i = 0; i < 3; i++) {
            SAFE_DELETE(Model_dtor, self->setModel[i]);
            SAFE_DELETE(Model_dtor, self->modelA4[i]);
            SAFE_DELETE(Model_dtor, self->modelB0[i]);
            SAFE_DELETE(Model_dtor, self->modelBC[i]);
            SAFE_DELETE(Model_dtor, self->modelE0[i]);
            SAFE_DELETE(Model_dtor, self->model104[i]);
            SAFE_DELETE_ARRAY(self->file18[i]);
            SAFE_DELETE_ARRAY(self->file28[i]);
            SAFE_DELETE_ARRAY(self->file34[i]);
            SAFE_DELETE_ARRAY(self->file40[i]);
            SAFE_DELETE_ARRAY(self->file64[i]);
        }
        /* The one card shown as a notice. */
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Model_dtor, (&self->noticeModel)[i]);
            SAFE_DELETE_ARRAY((&self->file24)[i]);
        }
        SAFE_DELETE(Model_dtor, self->model110);
        SAFE_DELETE(Model_dtor, self->model114);
        SAFE_DELETE_ARRAY(self->file70);
        /* 150 = 6 hand cards with 25 animations each. */
        for (i = 0; i < 150; i++) {
            SAFE_DELETE(Anm_dtor, self->handAnm[0][i]);
        }
        /* 21 = 3 set cards with 7 animations each. */
        for (i = 0; i < 21; i++) {
            SAFE_DELETE(Anm_dtor, self->setAnm[0][i]);
        }
        for (i = 0; i < 5; i++) {
            SAFE_DELETE(Anm_dtor, self->noticeAnm[i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, self->anm3D8[0][i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm3F0[i]);
        }
        for (i = 0; i < 3; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm408[i]);
        }
        for (i = 0; i < 12; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm414[i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm444[i]);
        }
        /* Shared resources and text panes. */
        SAFE_DELETE(G3dResource_dtor, self->res74);
        SAFE_DELETE(G3dResource_dtor, self->res78);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout828);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout82C);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout830);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
