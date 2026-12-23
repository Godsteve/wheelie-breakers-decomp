/* game/menu/matchup_match_up_top_task_part3.c  0x8011BBC0-0x8011BD68. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
s32 CMatchUpTopMenu_GetResult(void *arg0);
u8 CMatchUpTopMenu_IsDecided(void *arg0);
s32 CMatchUpTopMenu_ctor(void *arg0);
void *CMatchUpTopMenu_dtor(void *self, s32 mode);
s32 CMatchUpTopTask_Init(void *arg0);
MenuTask *CMatchUpTopTask_ctor(MenuTask *self, s32 priority);
MenuTask *CMatchUpTopTask_dtor(MenuTask *self, s32 mode);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CMatchUpTopTask[];
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 8011BBC0 size 0x8 tested: returns result member | live: forced to 3 with VS COM chosen: Player Entry opens with 3 players and the menu comes back on "3 Player Race" */
s32 CMatchUpTopMenu_GetResult(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

/* 8011BBC8 size 0x8 proven: byte +21 */
u8 CMatchUpTopMenu_IsDecided(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x21);
}

/* 8011BBD0 size 0x4C proven: writes RTTI vtable of CMatchUpTopTask */
/* Sets up the match-up top task with an empty menu and no child task. */
MenuTask *CMatchUpTopTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CMatchUpTopTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    self->child = NULL;
    return self;
}

/* 8011BC1C size 0x88 proven: vtable slot +08 of RTTI class CMatchUpTopTask */
/* Frees the match-up top task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CMatchUpTopTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CMatchUpTopTask;
        if (self->menu != NULL) {
            CMatchUpTopMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 8011BCA4 size 0x94 proven: vtable slot +30 of RTTI class CMatchUpTopTask */
s32 CMatchUpTopTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x24, 0);
    if (var_r3 != 0) {
        var_r3 = CMatchUpTopMenu_ctor((void *) var_r3);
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

/* 8011BD38 size 0x30 proven: vtable slot +34 of RTTI class CMatchUpTopTask */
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

/* Loading step of the match-up top task. There is nothing to wait for here, so the task goes on to its Exec
 * step at once. */
extern "C" s32 CMatchUpTopTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
