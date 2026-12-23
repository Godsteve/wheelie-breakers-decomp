/* game/menu/tune_destiny_draw_task__800DBEA0.c: CDestinyDrawTask_dtor. Belongs to game/menu/tune_destiny_draw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DBEA0 size 0x88 proven: vtable slot +08 of RTTI class CDestinyDrawTask */
#include "wb/menu.h"

typedef struct CDestinyDrawTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *destinyDraw;
} CDestinyDrawTask;

extern void *__vt__CDestinyDrawTask[];
void CDestinyDraw_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the Destiny Draw task: deletes the screen object. flag > 0 also frees the object itself. */
CDestinyDrawTask *CDestinyDrawTask_dtor(CDestinyDrawTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CDestinyDrawTask;
        if (self->destinyDraw != NULL) {
            CDestinyDraw_dtor(self->destinyDraw, 1);
            self->destinyDraw = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
