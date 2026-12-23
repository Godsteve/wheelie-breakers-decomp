/* game/menu/story_prologue_task_part3.c  0x800D4C9C-0x800D4E18. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CPrologueFile_GetData(void *arg0);
s32 CPrologueFile_IsLoaded(s32 *arg0);
void CPrologueFile_Update(void *arg0);
void *CPrologueFile_ctor(void *arg0);
void *CPrologueFile_dtor(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
u8 File_IsLoaded(s32);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern s32 lbl_803B1510;
s32 operator_new(s32 arg0, s32 arg1);

/* 800D4C9C size 0x64 proven: File_ctor Menu/Story/story_prog_bg.brres */
void *CPrologueFile_ctor(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, lbl_803B1510, 1, 1);
    }
    M2C_FIELD(arg0, s32 *, 4) = var_r3;
    M2C_FIELD(arg0, s32 *, 0) = 1;
    return arg0;
}

/* 800D4D00 size 0x6C proven: frees file */
void *CPrologueFile_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800D4D6C size 0x4C proven: state 1 to 2 when file is ready */
void CPrologueFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, s32 *, 4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 800D4DB8 size 0x14 proven: state == 2 */
s32 CPrologueFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800D4DCC size 0x8 proven: File_GetPtr */
s32 CPrologueFile_GetData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 4));
}

/* 800D4DD4 size 0x44 proven: writes RTTI vtable of CPrologueTask */
typedef struct CPrologueTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *prologue;
} CPrologueTask;

extern void *__vt__CPrologueTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the story prologue. The prologue object itself is made later. */
CPrologueTask *CPrologueTask_ctor(CPrologueTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CPrologueTask;
    self->prologue = NULL;
    return self;
}
