extern void *__vt__CDVDErrTask[];
extern CLwTask *gDVDErrTask;
void *operator_new(u32 size, s32 heap);
void Mtx34_ctor(void *mtx);

/* Makes the one disc error task if it does not exist yet. */
void CDVDErrTask_Create(void) {
    if (gDVDErrTask == NULL) {
        CLwTask *task = operator_new(0x58, 0);
        if (task != NULL) {
            CLwTask_ctor(task, 3);
            task->vtable = __vt__CDVDErrTask;
            Mtx34_ctor((u8 *)task + 0x20);
        }
        gDVDErrTask = task;
    }
}
