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
    virtual void Start();
};
s32 CMMenuTestTask_OnLoad(CTask *self);

/* Nothing to load here, so the task starts at once. */
s32 CMMenuTestTask_OnLoad(CTask *self) {
    self->Start();
    return 0;
}
}
