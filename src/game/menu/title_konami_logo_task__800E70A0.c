/* game/menu/title_konami_logo_task__800E70A0.c: CKonamiLogoTask_Exec. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E70A0 size 0x104 proven: vtable slot +44 of RTTI class CKonamiLogoTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class ScreenTask : public TaskBase {
public:
    TaskBase *child;      /* 0x14 */
    s32 state;          /* 0x18 */
    struct KonamiLogo { u8 unk0_[0x2C]; s32 skipOpening; } *logo;  /* 0x1C */
    void *logoFile;     /* 0x20 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *g_padManager;
s32 CKonamiLogo_Exec(void *self);
void *CKonamiLogo_dtor(void *self, s32 destroy);
void *CKonamiLogoFile_dtor(void *self, s32 destroy);
void *CTitleTask_ctor(void *self, s32 priority);
void *COpeningTask_ctor(void *self, s32 priority);
s32 Pad_IsTrigRaw(void *self, s32 pad, s32 button);
}

/* Running step of the KONAMI logo task. When the logo is over, it creates the next task (title screen or
 * opening demo), frees the logo and ends itself. */
extern "C" s32 CKonamiLogoTask_Exec(ScreenTask *self) {
    void *pads = g_padManager;

    if (!CKonamiLogo_Exec(self->logo)) {
        /* title screen at once */
        if (self->logo->skipOpening) {
            void *task = operator_new(0x30, 0);

            if (task != NULL) {
                task = CTitleTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
        } else {
            /* otherwise the opening demo */
            void *task = operator_new(0x1C, 0);

            if (task != NULL) {
                task = COpeningTask_ctor(task, 2);
            }
            self->child = (TaskBase *) task;
        }
        /* free the logo; call f28 ends this task */
        if (self->child != NULL) {
            if (self->logo != NULL) {
                CKonamiLogo_dtor(self->logo, 1);
                self->logo = NULL;
            }
            if (self->logoFile != NULL) {
                CKonamiLogoFile_dtor(self->logoFile, 1);
                self->logoFile = NULL;
            }
            self->f28();
        }
    }
    /* the B button is read here, but nothing happens */
    if (Pad_IsTrigRaw(pads, 0, 0x400)) {
    }
    return 0;
}
#pragma cplusplus reset
