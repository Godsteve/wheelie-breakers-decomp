extern void *CStrapMenuTask_vtable[];
typedef struct CStrapMenuTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *next; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
    StrapFiles *files; /* 0x20 */
} CStrapMenuTask;
void *CLwTask_ctor(void *task, s32 priority);

/* Constructor of the wrist strap task. */
CStrapMenuTask *CStrapMenuTask_ctor(CStrapMenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = CStrapMenuTask_vtable;
    self->menu = NULL;
    self->files = NULL;
    return self;
}
