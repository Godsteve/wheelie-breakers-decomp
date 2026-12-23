/* game/menu/title_konami_logo_task_part5.c  0x800E6FB4-0x800E7024. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CKonamiLogoFile_Load(void *arg0);
s32 CKonamiLogoFile_ctor(void *arg0);
s32 CKonamiLogoTask_Init(void *arg0);
s32 CKonamiLogo_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800E6FB4 size 0x70 proven: vtable slot +30 of RTTI class CKonamiLogoTask */
s32 CKonamiLogoTask_Init(void *arg0) {
    s32 var_r3;
    s32 var_r3_2;

    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    var_r3 = operator_new(0x30, 0);
    if (var_r3 != 0) {
        var_r3 = CKonamiLogo_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    var_r3_2 = operator_new(8, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = CKonamiLogoFile_ctor((void *) var_r3_2);
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3_2;
    CKonamiLogoFile_Load((void *) var_r3_2);
    return 0;
}
