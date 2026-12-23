/* game/menu/story_ending_task_part3.c  0x800E40D8-0x800E428C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CEndingTask_Draw(void *arg0);
s32 CEndingTask_ExecChild(void);
s32 CEndingTask_ExecError(void);
s32 CEndingTask_ExecPause(void);
void *CStaffRollFile_ctor(void *arg0);
void CStaffRoll_Draw(void *arg0);
void *CStaffRoll_ctor(void *arg0);
s32 TextData_Create(void);
s32 operator_new(s32 arg0, s32 arg1);

/* 800E40D8 size 0x8 proven: vtable slot +48 of RTTI class CEndingTask */
s32 CEndingTask_ExecPause(void) {
    return 0;
}

/* 800E40E0 size 0x8 proven: vtable slot +4c of RTTI class CEndingTask */
s32 CEndingTask_ExecError(void) {
    return 0;
}

/* 800E40E8 size 0x28 proven: vtable slot +68 of RTTI class CEndingTask */
s32 CEndingTask_Draw(void *arg0) {
    CStaffRoll_Draw(M2C_FIELD(arg0, void **, 0x14));
    return 0;
}

/* 800E4110 size 0x8 proven: vtable slot +70 of RTTI class CEndingTask */
s32 CEndingTask_ExecChild(void) {
    return 0;
}

/* 800E4118 size 0x8C tested: 0x58 object of CEndingTask | live: created once by CEndingTask_Init after the clear screen; the credits (stadium, picture ball, names) come from this object */
void *CStaffRoll_ctor(void *arg0) {
    s32 var_r3;

    TextData_Create();
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    var_r3 = operator_new(8, 1);
    if (var_r3 != 0) {
        var_r3 = CStaffRollFile_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0xC) = var_r3;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    return arg0;
}

/* 800E41A4 size 0xE8 tested: frees file, model, 3 anims | live: called once with flag 1 from CEndingTask_dtor when the credits are over */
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
