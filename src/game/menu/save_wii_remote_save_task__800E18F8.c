/* game/menu/save_wii_remote_save_task__800E18F8.c: CWiiRemoteSaveTask_WaitLoad. Belongs to game/menu/save_wii_remote_save_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E18F8 size 0x50 proven: vtable slot +34 of RTTI class CWiiRemoteSaveTask */
#include "wb/menu.h"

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
s32 CWiiRemoteSave_WaitLoad(void *self);

/* Loading step of the "write to Wii Remote" task: starts the running step when the screen is ready. */
s32 CWiiRemoteSaveTask_WaitLoad(CWiiRemoteSaveTask *self) {
    if (CWiiRemoteSave_WaitLoad(self->remoteSave) != 0) {
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
