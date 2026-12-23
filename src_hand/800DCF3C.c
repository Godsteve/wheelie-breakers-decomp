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

/* Loading step of the Duel Runner tuning task: nothing to wait for here (the menu loads its files itself), so
 * the running step starts at once. */
extern "C" s32 CDwhellTuneTask_WaitLoad(LwTask *self) {
    self->startExec();
    return 0;
}

#pragma cplusplus reset
