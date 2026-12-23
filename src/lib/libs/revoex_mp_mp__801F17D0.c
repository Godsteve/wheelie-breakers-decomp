/* lib/libs/revoex_mp_mp__801F17D0.c: MP_InitWork. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F17D0 size 0x22C likely: local wireless multi-play layer over WD, call structure */
#include "wb/libs.h"

void free(void *arg0);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

extern s32 lbl_803B1DD8;            /* the work area has to be in MEM2 */

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void OSInitMessageQueue(OSMessageQueue *queue, void *messages, s32 count);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSCreateThread(OSThread *thread, void *(*start)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attributes);
s32 OSResumeThread(OSThread *thread);
void *MP_CallbackThread(void *arg);

static inline s32 CheckConfig(const MPConfig *config) {
    if (config->parentMaxSize > 0x200) {
        return 0;
    }
    if (config->childMaxSize > 0x200) {
        return 0;
    }
    return 1;
}

static inline void *AllocWork(void *(*alloc)(u32 size), u32 size) {
    u8 *block = alloc(size + 0x20);
    u8 *aligned;

    if (block == (void *)0) {
        return NULL;
    }
    aligned = (u8 *)(((u32)block + 0x20) & ~0x1F);
    aligned[-1] = aligned - block;
    return aligned;
}

static inline s32 IsInMem2(void *address) {
    u32 physical = (u32)address & 0x1FFFFFFF;

    return physical >= 0x10000000 && physical < 0x18000000;
}

/* Allocates and fills the work memory of the wireless library, copies the settings and starts the callback
 * thread. Returns MP_RESULT_OK or an error. */
s32 MP_InitWork(const MPConfig *config) {
    s32 i;
    MPWork *work;

    /* memory functions must be given, and frames have at most 0x200 bytes */
    if (config->alloc == (void *)0 || config->free == (void *)0) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (!CheckConfig(config)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    /* aligned to 32 bytes; the byte in front tells how far it was moved */
    work = AllocWork(config->alloc, 0xF7E0);
    /* the memory must lie in the second memory bank (MEM2) of the Wii */
    if (lbl_803B1DD8 && work != (void *)0 && !IsInMem2(work)) {
        config->free((u8 *)work - ((u8 *)work)[-1]);
        work = NULL;
    }
    if (work == (void *)0) {
        WORK = NULL;
        return MP_RESULT_NO_MEMORY;
    }
    WORK = work;
    memset(WORK, 0, sizeof(MPWork));
    memcpy(&WORK->config, config, sizeof(MPConfig));
    memset(WORK->sendRequests, 0, sizeof(WORK->sendRequests));
    /* a queue with the 32 free send requests */
    OSInitMessageQueue(&WORK->sendBufferQueue, WORK->sendBufferMessages, 32);
    for (i = 0; i < 32; i++) {
        OSSendMessage(&WORK->sendBufferQueue, &WORK->sendRequests[i], OS_MESSAGE_NOBLOCK);
    }
    /* queue and thread for the functions of the game; three steps less important than the priority in the settings */
    OSInitMessageQueue(&WORK->callbackQueue, WORK->callbackMessages, 64);
    if (!OSCreateThread(&WORK->callbackThread, MP_CallbackThread, NULL, WORK->callbackStack + sizeof(WORK->callbackStack),
                        sizeof(WORK->callbackStack), WORK->config.threadPriority + 3, 0)) {
        return MP_RESULT_THREAD_ERROR;
    }
    OSResumeThread(&WORK->callbackThread);
    return MP_RESULT_OK;
}
