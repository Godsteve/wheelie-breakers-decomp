typedef struct RaceTimeHud {
    /* 0x0 */ s32 buffer;
    /* 0x4 */ s32 *res;
    /* 0x8 */ void *model;
    /* 0xC */ void *anms[2];
    /* 0x14 */ u8 unk14_[0x118];
    /* 0x12C */ CTextPaneSet *panes;
} RaceTimeHud;

/* Destructor of the lap time display: frees the copy of the model file, the model, two animations, the text
 * panes and the resource. Frees the object too if destroy is above 0. */
void *RaceTimeHud_dtor(RaceTimeHud *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* own copy of the model file */
        if (self->buffer != 0) {
            operator_delete_array(self->buffer);
            self->buffer = 0;
        }
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        /* animations */
        for (i = 0; i < 2; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        /* text panes and resource */
        if (self->panes != NULL) {
            CTextPaneSet_dtor(self->panes, 1);
            self->panes = NULL;
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
