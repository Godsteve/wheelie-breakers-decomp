/* lib/libs/revoex_mp_mp_thread__801F3BD4.c: MP_StopThreads. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3BD4 size 0xC8 likely: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
s32 OSJoinThread(OSThread *thread, void **result);
void OSCancelAlarm(OSAlarm *alarm);

/* Waits until the main thread and the receive thread have ended, clears their records and cancels the three
 * alarms. */
void MP_StopThreads(void) {
    MPWork *work = WORK;

    if (work == NULL) {
        return;
    }
    /* state 0 means that the thread does not exist */
    if (work->mainThread.state != 0) {
        OSJoinThread(&work->mainThread, NULL);
    }
    {
        MPWork *current = WORK;

        memset(&current->mainThread, 0, sizeof(current->mainThread));
        if (current->receiveThread.state != 0) {
            OSJoinThread(&work->receiveThread, NULL);
        }
    }
    {
        MPWork *current = WORK;

        memset(&current->receiveThread, 0, sizeof(current->receiveThread));
        /* no thread is left that could use the alarms */
        OSCancelAlarm(&current->secondAlarm);
        OSCancelAlarm(&current->frameAlarm);
        OSCancelAlarm(&current->pollAlarm);
    }
}
