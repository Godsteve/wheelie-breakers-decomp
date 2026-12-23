/* lib/libs/revoex_mp_mp__801F1600.c: MP_CallbackThread. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F1600 size 0x194 likely: local wireless multi-play layer over WD, call structure */
#include "wb/libs.h"

void callback(s32 arg0);
#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;


void *memset(void *dst, s32 value, u32 size);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSSignalSemaphore(OSSemaphore *semaphore);
void MP_DispatchCallback(MPIndication *indication);

/* a send request and the indication about it begin alike */
typedef struct MPMessageHeader {
    /* 0x0 */ s32 type;
    /* 0x4 */ s32 result;
    /* 0x8 */ u32 port;
    /* 0xC */ void *arg;
} MPMessageHeader;

/* Thread that calls the functions of the game for the wireless library, so that interrupts and other threads do
 * not have to wait for them. An empty message ends it. arg is not used. */
void *MP_CallbackThread(void *arg) {
    OSMessageQueue *queue;
    MPIndication *indication;
    OSMessageQueue *freeQueue;
    MPWork *work;
    void *message;
    s32 result;
    MPSendRequest *request;

    work = MP_Work;
    queue = &work->callbackQueue;
    indication = &work->requestIndication;
    freeQueue = &work->sendBufferQueue;
    for (;;) {
        if (!OSReceiveMessage(queue, &message, OS_MESSAGE_BLOCK)) {
            continue;
        }
        request = message;
        if (request == NULL || work == NULL) {
            break;
        }
        /* the upper half of the type is the group of the message */
        switch (request->type & 0xFFFF0000) {
        case MP_MESSAGE_CALLBACK:
            MP_DispatchCallback((MPIndication *)request);
            break;
        case MP_MESSAGE_REQUEST:
            result = request->result;

            /* somebody waits for this request: wake them up, they do the rest */
            if (request->blocking == 1) {
                OSSignalSemaphore(&request->semaphore);
                break;
            }
            memset(indication, 0, sizeof(MPIndication));
            /* build the message for the game; the first fields are the same in both */
            *(MPMessageHeader *)indication = *(MPMessageHeader *)request;
            switch (request->type) {
            case MP_REQUEST_BEACON:
                break;
            case MP_REQUEST_SEND:
                indication->value10 = request->destBitmap;
                indication->value14 = (u32)request->data;
                indication->u18.values[0] = request->size;
                indication->u18.values[1] = request->restBitmap;
                indication->u20.value = request->sequence;
                break;
            }
            /* tell the game, then give the request back to the free ones */
            request->callback(result, indication);
            OSSendMessage(freeQueue, request, OS_MESSAGE_NOBLOCK);
            break;
        case MP_MESSAGE_ERROR:
            /* an error goes to the general function of the game */
            if (work->config.indicationCallback != NULL) {
                work->config.indicationCallback(request->result, (MPIndication *)request);
            }
            break;
        }
    }
    return NULL;
}
