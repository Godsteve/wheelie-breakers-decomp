/* game/race2/menu_title_task_part6.c  0x8008A468-0x8008A4F4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CTitleTask_OnInit(void *arg0);
M2C_UNK SoundManager_Prepare(s32, M2C_UNK, void *, M2C_UNK, M2C_UNK);
M2C_UNK TextData_Create();
M2C_UNK TextData_Load(s32);
M2C_UNK TitleFiles_Load();
s32 TitleFiles_ctor();
s32 Title_ctor();
extern s32 gSoundManager;
extern s32 gTextData;
s32 operator_new(M2C_UNK, M2C_UNK);

/* 8008A468 size 0x8C proven: CTitleTask vtable+30 */
s32 CTitleTask_OnInit(void *arg0) {
    s32 var_r3;
    s32 var_r3_2;

    var_r3 = operator_new(0x30, 0);
    if (var_r3 != 0) {
        var_r3 = Title_ctor();
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    var_r3_2 = operator_new(0x10, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = TitleFiles_ctor();
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3_2;
    TitleFiles_Load();
    TextData_Create();
    TextData_Load(gTextData);
    SoundManager_Prepare(gSoundManager, 1, arg0 + 0x24, 0, 0);
    return 0;
}
