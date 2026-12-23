extern void *CMMenuTestTask_vtable[];
typedef struct CMMenuTestTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *next; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
    MenuData *menuData; /* 0x20 */
} CMMenuTestTask;
void *CLwTask_ctor(void *task, s32 priority);

/* Constructor of the main menu task. */
CMMenuTestTask *CMMenuTestTask_ctor(CMMenuTestTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = CMMenuTestTask_vtable;
    self->menu = NULL;
    self->menuData = NULL;
    self->next = NULL;
    return self;
}
