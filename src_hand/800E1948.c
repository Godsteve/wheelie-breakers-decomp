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

class CWiiRemoteSaveTask : public LwTask {
public:
    LwTask *child;
    void *remoteSave;
};

extern "C" {
s32 CWiiRemoteSave_Exec(void *self);

/* Running step of the "write to Wii Remote" task: ends the task when the screen is closed. */
s32 CWiiRemoteSaveTask_Exec(CWiiRemoteSaveTask *self) {
    if (CWiiRemoteSave_Exec(self->remoteSave) == 0) {
        self->end();
    }
    return 0;
}
}

#pragma cplusplus reset
