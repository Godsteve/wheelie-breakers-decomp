typedef struct CStaffRoll {
    /* 0x0 */ u8 unk0_[0xC];
    /* 0xC */ void *file;
    /* 0x10 */ s32 buffer;
    /* 0x14 */ u8 unk14_[0x14];
    /* 0x28 */ void *model;
    /* 0x2C */ void *anms[3];
    /* 0x38 */ s32 *res;
} CStaffRoll;

/* Destructor of the staff roll: frees its files, a buffer, the background model with three animations, and the
 * archive. destroy > 0 also frees the object itself. */
void *CStaffRoll_dtor(CStaffRoll *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        if (self->file != NULL) {
            CStaffRollFile_dtor(self->file, 1);
            self->file = NULL;
        }
        if (self->buffer != 0) {
            operator_delete_array(self->buffer);
            self->buffer = 0;
        }
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        for (i = 0; i < 3; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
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
