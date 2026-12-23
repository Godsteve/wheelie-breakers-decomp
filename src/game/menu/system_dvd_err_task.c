/* game/menu/system_dvd_err_task.c  0x8011AF44-0x8011B2B8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDVDErrTask_Create(void);
s32 CDVDErrTask_Exec(void *arg0);
s32 CDVDErrTask_dtor(s32 arg0, s32 arg1);
M2C_UNK CLwGraphics_GetClearColor(s32, void *, void *, void *);
M2C_UNK CLwGraphics_SetClearColor(s32, u8, u8, u8);
void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
void Mtx34_ctor(void *mtx);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
M2C_UNK SceneManager_SetFadeEnabled(void *, u8);
M2C_UNK System_SetExitDisabled(void *, M2C_UNK);
void __dl__FPv(s32 arg0);
extern void *__vt__CDVDErrTask[];
extern CLwTask *gDVDErrTask;
extern void *gFontMgr;
extern void *g_fileManager;
extern s32 g_graphics;
extern void *g_homeButton;
extern void *g_sceneManager;
extern void *g_system;
void *operator_new(u32 size, s32 heap);

/* 8011AF44 size 0x68 proven: vtable slot +08 of RTTI class CDVDErrTask */
s32 CDVDErrTask_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        Mtx34_dtor(arg0 + 0x20, -1);
        CLwTask_dtor((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 8011AFAC size 0x68 proven: creates singleton lbl_803B2058 */
/* Makes the one disc error task if it does not exist yet. */
void CDVDErrTask_Create(void) {
    if (gDVDErrTask == NULL) {
        CLwTask *task = operator_new(0x58, 0);
        if (task != NULL) {
            CLwTask_ctor(task, 3);
            task->vtable = __vt__CDVDErrTask;
            Mtx34_ctor((u8 *)task + 0x20);
        }
        gDVDErrTask = task;
    }
}

/* 8011B014 size 0xC0 proven: vtable slot +30 of RTTI class CDVDErrTask */
void *operator_new(u32 size, s32 heap);
void *Model_ctorFile(void *self, const void *file, s32 heap);
void Mtx34_SetTrans(f32 *mtx, const Vec3f *trans);
extern u8 lbl_802765E0[];
extern u8 lbl_8027ACE0[];

typedef struct CDVDErrTask {
    CLwTask base;
    s32 errorKind;      /* 0 none, 1 and 2 choose the picture */
    void *models[2];
    f32 mtx[12];
    u8 unk50[7];
    u8 visible;
} CDVDErrTask;

/* Makes the two pictures for disc errors from data inside the program, so that they can be shown when the disc
 * cannot be read. They stand in the middle of the screen. */
s32 CDVDErrTask_Init(CDVDErrTask *self) {
    void *model;
    Vec3f pos;

    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, lbl_8027ACE0, 0);
    }
    self->models[0] = model;
    Model_SetZTest(model, 1);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, lbl_802765E0, 0);
    }
    self->models[1] = model;
    Model_SetZTest(model, 1);
    /* screen centre; y is the depth, near the front */
    pos.x = 320.0f;
    pos.y = 19.8f;
    pos.z = 240.0f;
    Mtx34_SetTrans(self->mtx, &pos);
    /* no error yet */
    self->errorKind = 0;
    self->visible = 1;
    return 0;
}

/* 8011B0D4 size 0x30 proven: vtable slot +34 of RTTI class CDVDErrTask */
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

/* Loading step of the disc error task. There is nothing to wait for here, so the task goes on to its Exec step
 * at once. */
extern "C" s32 CDVDErrTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset

/* 8011B104 size 0x1B4 proven: vtable slot +44 of RTTI class CDVDErrTask */
s32 CDVDErrTask_Exec(void *arg0) {
    s32 temp_r0;
    s32 temp_r30;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0x14);
    if ((void *) g_fileManager != NULL) {
        temp_r0 = M2C_FIELD(g_fileManager, s32 *, 0x4F83C);
        switch (temp_r0) {                          /* irregular */
        case 1:
            System_SetExitDisabled(g_system, 1);
            M2C_FIELD(g_homeButton, s8 *, 0x64) = 0;
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x14) = 1;
            break;
        case 3:
            M2C_FIELD(arg0, s32 *, 0x14) = 1;
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x14) = 2;
            break;
        default:
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            break;
        }
    }
    if (temp_r30 == 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x14) != 0) {
            CLwGraphics_GetClearColor(g_graphics, arg0 + 0x50, arg0 + 0x51, arg0 + 0x52);
            CLwGraphics_SetClearColor(g_graphics, 0U, 0U, 0U);
            M2C_FIELD(arg0, u8 *, 0x53) = (u8) M2C_FIELD(g_sceneManager, u8 *, 0x32);
            SceneManager_SetFadeEnabled(g_sceneManager, 0U);
            M2C_FIELD(arg0, u8 *, 0x55) = (u8) M2C_FIELD(g_sceneManager, u8 *, 0x33);
            M2C_FIELD(g_sceneManager, u8 *, 0x33) = 0U;
            M2C_FIELD(arg0, u8 *, 0x56) = (u8) M2C_FIELD(gFontMgr, u8 *, 0x43808);
            M2C_FIELD(gFontMgr, u8 *, 0x43808) = 0U;
            M2C_FIELD(arg0, u8 *, 0x54) = (u8) M2C_FIELD(g_system, u8 *, 1);
            M2C_FIELD(g_system, u8 *, 1) = 1U;
        }
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x14) == 0) {
        CLwGraphics_SetClearColor(g_graphics, M2C_FIELD(arg0, u8 *, 0x50), M2C_FIELD(arg0, u8 *, 0x51), M2C_FIELD(arg0, u8 *, 0x52));
        SceneManager_SetFadeEnabled(g_sceneManager, M2C_FIELD(arg0, u8 *, 0x53));
        M2C_FIELD(g_sceneManager, u8 *, 0x33) = (u8) M2C_FIELD(arg0, u8 *, 0x55);
        M2C_FIELD(gFontMgr, u8 *, 0x43808) = (u8) M2C_FIELD(arg0, u8 *, 0x56);
        M2C_FIELD(g_system, u8 *, 1) = (u8) M2C_FIELD(arg0, u8 *, 0x54);
    }
    return 0;
}
