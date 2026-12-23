/* game/race2/menu_title_task_part5.c  0x8008A2D8-0x8008A3C4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
s32 TitleFiles_GetBg(TitleFiles *self);
s32 TitleFiles_GetPos(TitleFiles *self);
s32 TitleFiles_IsReady(s32 *arg0);
void TitleFiles_Update(TitleFiles *self);

/* 8008A2D8 size 0x6C proven: state 1 to 2 when three files are loaded */
void TitleFiles_Update(TitleFiles *self) {
    if (((s32) self->state == 1) && (File_IsLoaded(self->bgFile) != 0) && (File_IsLoaded(self->posFile) != 0) && (File_IsLoaded(self->iconFile) != 0)) {
        self->state = 2;
    }
}

/* 8008A344 size 0x14 proven: tests load state */
s32 TitleFiles_IsReady(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 8008A358 size 0x8 proven: File_GetData of Menu/titlebg.brres */
s32 TitleFiles_GetBg(TitleFiles *self) {
    return File_GetData(self->bgFile);
}

/* 8008A360 size 0x8 proven: File_GetData of Menu/titlebg_pos.brres */
s32 TitleFiles_GetPos(TitleFiles *self) {
    return File_GetData(self->posFile);
}

/* 8008A368 size 0x5C proven: installs vtable of RTTI CTitleTask */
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
