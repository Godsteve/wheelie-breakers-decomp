/* game/menu/system_file_delete_task.c  0x8011ABC8-0x8011AF44. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CFileDeleteTask_Add(CFileDeleteTask *self, void *file, void *buffer);
void CFileDeleteTask_Create(CFileDeleteTask *self);
s32 CFileDeleteTask_Draw(void);
s32 CFileDeleteTask_Exec(CFileDeleteTask *self);
s32 CFileDeleteTask_ExecChild(void);
s32 CFileDeleteTask_ExecError(void);
s32 CFileDeleteTask_ExecPause(void);
s32 CFileDeleteTask_Init(void);
s32 CFileDeleteTask_IsBusy(CFileDeleteTask *self);
s32 CFileDeleteTask_dtor(CFileDeleteTask *self, s32 arg1);
void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
s32 File_IsLoaded(void *arg0);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CFileDeleteTask[];
extern CFileDeleteTask *gFileDeleteTask;
void operator_delete_array(s32 arg0);
void *operator_new(u32 size, s32 heap);

/* 8011ABC8 size 0x58 proven: vtable slot +08 of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_dtor(CFileDeleteTask *self, s32 arg1) {
    if (self != NULL) {
        CLwTask_dtor(self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 8011AC20 size 0x104 proven: creates singleton lbl_803B2050 with RTTI vtable lbl_802760C0 */
/* Makes the one task that frees files later. It has room for 20 files and their buffers. Does nothing when the
 * task already exists. */
void CFileDeleteTask_Create(CFileDeleteTask *self) {
    s32 i;

    if (gFileDeleteTask == NULL) {
        CFileDeleteTask *task = operator_new(sizeof(CFileDeleteTask), 0);
        if (task != NULL) {
            CLwTask_ctor(&task->base, 2);
            task->base.vtable = __vt__CFileDeleteTask;
            for (i = 0; i < 20; i++) {
                task->files[i] = NULL;
                task->buffers[i] = NULL;
            }
        }
        gFileDeleteTask = task;
    }
}

/* 8011AD24 size 0x8 proven: vtable slot +30 of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_Init(void) {
    return 0;
}

/* 8011AD2C size 0x30 proven: vtable slot +34 of RTTI class CFileDeleteTask */
#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};

/* Loading step of the file delete task. There is nothing to wait for here, so the task goes on to its Exec step
 * at once. */
extern "C" s32 CFileDeleteTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset

/* 8011AD5C size 0x9C proven: vtable slot +44 of RTTI class CFileDeleteTask */
/* Frees every waiting file whose loading has finished, together with its buffer. A file must not be freed
 * earlier, because the disc drive may still be writing into the buffer. */
s32 CFileDeleteTask_Exec(CFileDeleteTask *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] != 0 && File_IsLoaded(self->files[i])) {
            if ((s32)self->files[i] != 0) {
                File_dtor(self->files[i], 1);
                self->files[i] = NULL;
            }
            /* the buffer is optional */
            if ((s32)self->buffers[i] != 0) {
                if ((s32)self->buffers[i] != 0) {
                    operator_delete_array(self->buffers[i]);
                    self->buffers[i] = NULL;
                }
            }
        }
    }
    return 0;
}

/* 8011ADF8 size 0x8 proven: vtable slot +48 of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_ExecPause(void) {
    return 0;
}

/* 8011AE00 size 0x8 proven: vtable slot +4c of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_ExecError(void) {
    return 0;
}

/* 8011AE08 size 0x8 proven: vtable slot +68 of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_Draw(void) {
    return 0;
}

/* 8011AE10 size 0x8 proven: vtable slot +70 of RTTI class CFileDeleteTask */
s32 CFileDeleteTask_ExecChild(void) {
    return 0;
}

/* 8011AE18 size 0x40 proven: file and buffer in first free slot of 20 */
/* Puts a file, and a buffer that may be NULL, in the first free place of the list. When all 20 places are
 * taken, the file is forgotten and never freed. */
void CFileDeleteTask_Add(CFileDeleteTask *self, void *file, void *buffer) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] == 0) {
            self->files[i] = file;
            self->buffers[i] = buffer;
            return;
        }
    }
}

/* 8011AE58 size 0xEC proven: all slots 0 */
/* Tells whether any file is still waiting to be freed. */
s32 CFileDeleteTask_IsBusy(CFileDeleteTask *self) {
    s32 isBusy = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] != 0) {
            isBusy = 1;
            break;
        }
    }
    return isBusy;
}
