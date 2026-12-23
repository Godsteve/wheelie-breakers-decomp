extern void *__vt__CFileDeleteTask[];
extern CFileDeleteTask *gFileDeleteTask;
void *operator_new(u32 size, s32 heap);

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
