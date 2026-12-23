/* game/menu/story_ending_task_part5.c  0x800E4874-0x800E49AC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CStaffRollFile_GetData(void *arg0);
s32 CStaffRollFile_IsLoaded(s32 *arg0);
void CStaffRollFile_Update(void *arg0);
void *CStaffRollFile_ctor(void *arg0);
void *CStaffRollFile_dtor(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
u8 File_IsLoaded(s32);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern s32 lbl_803B15D8;
s32 operator_new(s32 arg0, s32 arg1);

/* 800E4874 size 0x64 proven: Menu/StaffRoll.brres */
void *CStaffRollFile_ctor(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, lbl_803B15D8, 1, 1);
    }
    M2C_FIELD(arg0, s32 *, 4) = var_r3;
    M2C_FIELD(arg0, s32 *, 0) = 1;
    return arg0;
}

/* 800E48D8 size 0x6C proven: frees file */
void *CStaffRollFile_dtor(void *arg0, s32 arg1) {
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

/* 800E4944 size 0x4C proven: state 1 to 2 when ready */
void CStaffRollFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, s32 *, 4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 800E4990 size 0x14 proven: state == 2 */
s32 CStaffRollFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800E49A4 size 0x8 proven: File_GetPtr */
s32 CStaffRollFile_GetData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 4));
}
