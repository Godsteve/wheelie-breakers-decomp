/* game/race2/menu_strap_menu_task_part5.c  0x800975C8-0x80097714. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CStrapMenuTask_OnDraw(void *arg0);
void *File_dtor(void *arg0, s32 arg1);
StrapFiles *StrapFiles_ctor(StrapFiles *self);
void *StrapFiles_dtor(StrapFiles *self, s32 arg1);
void StrapMenu_Draw(void *arg0);
void __dl__FPv(s32 arg0);

/* 800975C8 size 0x28 proven: vtable+68 */
s32 CStrapMenuTask_OnDraw(void *arg0) {
    StrapMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    return 0;
}

/* 800975F0 size 0x88 proven: vtable+70 */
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
    virtual s32 IsEnd(); /* +2C */
    CTask *next; /* 0x14 */
};
s32 CStrapMenuTask_OnChildEnd(CTask *self);

/* Called while the task that follows the strap screen runs. When it has ended it is deleted and the strap task
 * calls its own slot v10. */
s32 CStrapMenuTask_OnChildEnd(CTask *self) {
    if (self->next->IsEnd() != 0) {
        if (self->next != NULL) {
            delete self->next;
            self->next = NULL;
        }
        self->v10();
    }
    return 0;
}
}

/* 80097678 size 0x14 proven: clears members */
StrapFiles *StrapFiles_ctor(StrapFiles *self) {
    self->file[0] = NULL;
    self->file[1] = NULL;
    self->state = 0;
    return self;
}

/* 8009768C size 0x88 proven: closes files */
void *StrapFiles_dtor(StrapFiles *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->file[0];
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            self->file[0] = NULL;
        }
        temp_r3_2 = self->file[1];
        if (temp_r3_2 != NULL) {
            File_dtor(temp_r3_2, 1);
            self->file[1] = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
