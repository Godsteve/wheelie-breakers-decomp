extern void *CTitleTask_vtable[];
extern void *g_graphics;
typedef struct CTitleTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *next; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *title; /* 0x1C */
    TitleFiles *files; /* 0x20 */
} CTitleTask;
void *CLwTask_ctor(void *task, s32 priority);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);

/* Constructor of the title task. The background colour is set to white. */
CTitleTask *CTitleTask_ctor(CTitleTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = CTitleTask_vtable;
    self->title = NULL;
    self->files = NULL;
    CLwGraphics_SetClearColor(g_graphics, 0xFF, 0xFF, 0xFF);
    return self;
}
