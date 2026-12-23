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
s32 CStrapMenuTask_OnChildEnd(CTask *self);

/* Called while the task that follows the strap screen runs. When it has ended it is deleted and the strap task
 * calls its own slot v10. */
s32 CStrapMenuTask_OnChildEnd(CTask *self) {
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
