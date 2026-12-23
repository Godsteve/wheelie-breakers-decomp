void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CGPInterTask[];

typedef struct CGPInterTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ s32 child;
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
} CGPInterTask;

/* Constructor of the task for the Intermission menu between two Grand Prix races. Sets up the CLwTask base and
 * clears the pointers to the menu, the common menu data and the child task. The menu itself is made later by
 * the Init function. priority is passed on to CLwTask. */
void *CGPInterTask_ctor(CGPInterTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->menu = 0;
    self->vtable = __vt__CGPInterTask;
    self->menuCommon = 0;
    self->child = 0;
    return self;
}
