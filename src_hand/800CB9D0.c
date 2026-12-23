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

class CCardShopTask : public LwTask {
public:
    LwTask *child;
    CCardShop *cardShop;
};

extern "C" {
s32 CCardShop_Exec(CCardShop *self);

/* Main step of the card shop task: runs the shop and ends the task when the shop is finished. Always returns 0. */
s32 CCardShopTask_Exec(CCardShopTask *self) {
    if (CCardShop_Exec(self->cardShop) == 0) {
        self->end();
    }
    return 0;
}
}

#pragma cplusplus reset
