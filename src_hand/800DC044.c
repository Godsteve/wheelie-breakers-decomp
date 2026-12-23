#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void resume();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class CDestinyDrawTask : public LwTask {
public:
    LwTask *unk14;
    void *destinyDraw;
    LwTask *child;
};

extern "C" {
void CDestinyDraw_Draw(void *self);

/* Runs while the task has a child task. When the child has ended, it is deleted, the task goes on and the
 * screen is drawn again. */
s32 CDestinyDrawTask_ExecChild(CDestinyDrawTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
        if (self->destinyDraw != NULL) {
            CDestinyDraw_Draw(self->destinyDraw);
        }
    }
    return 0;
}
}

#pragma cplusplus reset
