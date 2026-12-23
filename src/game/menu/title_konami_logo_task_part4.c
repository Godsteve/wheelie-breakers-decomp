/* game/menu/title_konami_logo_task_part4.c  0x800E6D78-0x800E6F10. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKonamiLogoFile_GetData(s32 arg0, s32 arg1);
s32 CKonamiLogoFile_IsLoaded(s32 *arg0);
void CKonamiLogoFile_Load(void *arg0);
void CKonamiLogoFile_Update(void *arg0);
s32 CKonamiLogoFile_ctor(void *arg0);
void *CKonamiLogoFile_dtor(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctor(void *arg0, s32 arg1, s8 arg2);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800E6D78 size 0x10 proven: clears */
s32 CKonamiLogoFile_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return (s32) arg0;
}

/* 800E6D88 size 0x6C proven: frees file */
void *CKonamiLogoFile_dtor(void *arg0, s32 arg1) {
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

/* 800E6DF4 size 0x64 proven: Menu/konami_logo.brres */
void CKonamiLogoFile_Load(void *arg0) {
    s32 var_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        var_r3 = operator_new(0x10C, 1);
        if (var_r3 != 0) {
            var_r3 = File_ctor((void *) var_r3, (s32) "Menu/konami_logo.brres", 1);
        }
        M2C_FIELD(arg0, s32 *, 4) = var_r3;
        M2C_FIELD(arg0, s32 *, 0) = 1;
    }
}

/* 800E6E58 size 0x4C proven: state 1 to 2 when ready */
void CKonamiLogoFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, void **, 4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 800E6EA4 size 0x14 proven: state == 2 */
s32 CKonamiLogoFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800E6EB8 size 0x10 proven: File_GetPtr of file a1 */
s32 CKonamiLogoFile_GetData(s32 arg0, s32 arg1) {
    return File_GetData(M2C_FIELD((arg0 + (arg1 * 4)), void **, 4));
}

/* 800E6EC8 size 0x48 proven: writes RTTI vtable of CKonamiLogoTask */
void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CKonamiLogoTask[];

typedef struct CKonamiLogoTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
} CKonamiLogoTask;

/* Constructor of the task that shows the KONAMI logo. The logo and its file are made later. */
void *CKonamiLogoTask_ctor(CKonamiLogoTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->menu = 0;
    self->vtable = __vt__CKonamiLogoTask;
    self->menuCommon = 0;
    return self;
}
