/* game/menu/story_story_clear_b_task_part3.c  0x800FDE7C-0x800FDF40. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CStoryClearBMenu_ctor(void *arg0);
s32 CStoryClearBTask_Init(void *arg0);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800FDE7C size 0x94 proven: vtable slot +30 of RTTI class CStoryClearBTask */
s32 CStoryClearBTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x24, 0);
    if (var_r3 != 0) {
        var_r3 = CStoryClearBMenu_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    if ((void *) gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    M2C_FIELD(arg0, void **, 0x20) = (void *) gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 800FDF10 size 0x30 proven: vtable slot +34 of RTTI class CStoryClearBTask */
#pragma cplusplus on
class Obj10 {
public:
    u8 data[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
};
extern "C" {


/* Runs while the task waits for loading. It does not wait here: slot 1C (FinishLoading) lets the task go on at
 * once, because Exec does the waiting for the files itself. */
s32 CStoryClearBTask_WaitLoad(void *task) {
    /* slot 1C: FinishLoading */
    ((Obj10 *) task)->f1C();
    return 0;
}
}
#pragma cplusplus reset
