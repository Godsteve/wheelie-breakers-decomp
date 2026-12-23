/* game/race2/menu_title_task_part7.c  0x8008A80C-0x8008A8C8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CTitleTask_OnDraw(void *arg0);
void Title_Draw(void *arg0);

/* 8008A80C size 0x34 proven: CTitleTask vtable+68 */
s32 CTitleTask_OnDraw(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x18) == 0) {
        Title_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 8008A840 size 0x88 proven: CTitleTask vtable+70 */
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
s32 CTitleTask_OnChildEnd(CTask *self);

/* Called while the following task runs. When that task has ended it is deleted and the title task calls its own
 * slot v10. */
s32 CTitleTask_OnChildEnd(CTask *self) {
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
