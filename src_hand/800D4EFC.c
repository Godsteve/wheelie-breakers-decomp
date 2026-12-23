#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void unk10();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class CPrologueTask : public LwTask {
public:
    LwTask *child;
    void *prologue;
};

extern "C" {
u32 CPrologue_WaitLoad(void *self);

/* Loading step of the prologue task: starts the normal running step when the prologue is ready. */
s32 CPrologueTask_WaitLoad(CPrologueTask *self) {
    if (CPrologue_WaitLoad(self->prologue) == 1) {
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
