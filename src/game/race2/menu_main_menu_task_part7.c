/* game/race2/menu_main_menu_task_part7.c  0x8008BCB8-0x8008BD7C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CMMenuTestTask_OnInit(void *arg0);
void FontMgr_LoadFont(void *arg0, s32 arg1);
s32 MainMenu_ctor(void *arg0);
void MenuData_Create(void);
void MenuData_LoadWithBgm(MenuData *self);
s32 TextData_Create(void);
s32 TextData_Load(TextData *self);
extern void *gFontMgr;
extern MenuData *gMenuData;
extern TextData *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 8008BCB8 size 0x94 proven: vtable+30; loads fonts and menu data */
s32 CMMenuTestTask_OnInit(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x34, 0);
    if (var_r3 != 0) {
        var_r3 = MainMenu_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    if ((MenuData *) gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    M2C_FIELD(arg0, MenuData **, 0x20) = (MenuData *) gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 8008BD4C size 0x30 proven: vtable+34 */
#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start();
};
s32 CMMenuTestTask_OnLoad(CTask *self);

/* Nothing to load here, so the task starts at once. */
s32 CMMenuTestTask_OnLoad(CTask *self) {
    self->Start();
    return 0;
}
}
