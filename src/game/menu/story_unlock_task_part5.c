/* game/menu/story_unlock_task_part5.c  0x8011982C-0x801198F4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CUnLockMenu_ctor(void *arg0, s32 arg1);
s32 CUnLockTask_Init(void *arg0);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 8011982C size 0x98 proven: vtable slot +30 of RTTI class CUnLockTask */
s32 CUnLockTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x2C, 0);
    if (var_r3 != 0) {
        var_r3 = CUnLockMenu_ctor((void *) var_r3, M2C_FIELD(arg0, s32 *, 0x24));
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

/* 801198C4 size 0x30 proven: vtable slot +34 of RTTI class CUnLockTask */
#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};

/* Loading step of the unlock message task. There is nothing to wait for here, so the task goes on to its Exec
 * step at once. */
extern "C" s32 CUnLockTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
