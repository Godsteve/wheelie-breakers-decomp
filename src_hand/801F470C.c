#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSCreateThread(OSThread *thread, void *(*start)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attributes);
s32 OSResumeThread(OSThread *thread);
void *HandleNotification(void *arg);

/* Creates and starts the thread that handles notifications of the wireless driver. */
s32 MP_CreateNotifyThread(void) {
    if (!OSCreateThread(&WORK->notifyThread, HandleNotification, NULL, WORK->notifyStack + sizeof(WORK->notifyStack), sizeof(WORK->notifyStack),
                        WORK->config.threadPriority + 2, 0)) {
        return MP_RESULT_THREAD_ERROR;
    }
    OSResumeThread(&WORK->notifyThread);
    return MP_RESULT_OK;
}
