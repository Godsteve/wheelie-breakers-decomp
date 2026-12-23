/* game/race2/menu_strap_menu_task__800974FC.c: CStrapMenuTask_OnUpdate. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800974FC size 0xCC proven: vtable+44 */
#include "wb/race2.h"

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
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
    void *next; /* 0x14 */
    s32 unk18;
    void *menu; /* 0x1C */
    StrapFiles *files; /* 0x20 */
};
extern void *g_padManager;
s32 StrapMenu_Update(void *self);
void *StrapMenu_dtor(void *self, s32 flags);
void *StrapFiles_dtor(StrapFiles *self, s32 flags);
void *operator_new(u32 size, s32 heap);
void *CWarningLogoTask_ctor(void *self, s32 taskPriority);
s32 Pad_IsTrigRaw(void *self, s32 pad, u32 buttons);
s32 CStrapMenuTask_OnUpdate(CTask *self);

/* Main step of the wrist strap task. When the screen is over it is removed and the logo task follows. */
s32 CStrapMenuTask_OnUpdate(CTask *self) {
    void *padManager = g_padManager;

    if (StrapMenu_Update(self->menu) == 0) {
        void *logo = operator_new(0x24, 0);
        if (logo != NULL) {
            logo = CWarningLogoTask_ctor(logo, 2);
        }
        self->next = logo;
        if (logo != NULL) {
            if (self->menu != NULL) {
                StrapMenu_dtor(self->menu, 1);
                self->menu = NULL;
            }
            if (self->files != NULL) {
                StrapFiles_dtor(self->files, 1);
                self->files = NULL;
            }
            self->Finish();
        }
    }
    /* The result is not used. */
    Pad_IsTrigRaw(padManager, 0, 0x400);
    return 0;
}
}
