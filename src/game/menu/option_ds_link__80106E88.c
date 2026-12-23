/* game/menu/option_ds_link__80106E88.c: DsLink_ThreadMain. Belongs to game/menu/option_ds_link.c, kept apart because its declarations differ from its neighbours'. */
/* 80106E88 size 0x138 proven: entry given to thread create 8012EB80, starts MP, waits for request, sends */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
typedef struct MPParam {
    u8 unk0[0xF4];
    void (*eventCallback)(s32 event, void *info);  /* 0xF4 */
    s32 unkF8;
    s32 unkFC;
} MPParam;

extern MPParam gDsLinkMPParam;
extern u8 gDsLinkMutex[0x18];
extern s32 gDsLinkRequest; /* set by the game: 1 send, 2 stop */
extern DsLink *gDsLink;
void DsLink_EventCallback(s32 event, void *info);
void DsLink_SendDoneCallback(void);
s32 MPStartup(MPParam *param);
void MPCleanup(void);
s32 MPDisconnectAll(void);
s32 MP_SetData(const void *data, u32 dataSize, s32 target, s32 port, void *option, void (*callback)(void), void *arg);
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
void VIWaitForRetrace(void);

static inline void DsLink_Send(u32 dataSize, s32 target, const void *data) {
    s32 option = 0;

    MP_SetData(data, dataSize, target, 4, &option, DsLink_SendDoneCallback, NULL);
}

/* Thread that does the wireless link to the Nintendo DS. It starts the library and then looks once per picture
 * for a request from the game: 1 = send the data, 2 = stop. arg is not used; the result is always NULL. */
void *DsLink_ThreadMain(void *arg) {
    s32 isRunning;

    /* settings for the library */
    gDsLinkMPParam.eventCallback = DsLink_EventCallback;
    gDsLinkMPParam.unkF8 = 2;
    gDsLinkMPParam.unkFC = 0;
    /* the library could not start: report state 7 and end the thread */
    if (MPStartup(&gDsLinkMPParam) != 0) {
        while (1) {
            if (OSTryLockMutex(gDsLinkMutex)) {
                gDsLink->state = 7;
                OSUnlockMutex(gDsLinkMutex);
                return NULL;
            }
            VIWaitForRetrace();
        }
    }
    isRunning = 1;
    while (isRunning) {
        if (OSTryLockMutex(gDsLinkMutex)) {
            switch (gDsLinkRequest) {
            case 0:
                break;
            /* send the data; state 5 = sending */
            case 1:
                DsLink_Send(gDsLink->dataSize, gDsLink->unk4, gDsLink->data);
                gDsLink->state = 5;
                gDsLinkRequest = 0;
                break;
            /* close the link and leave the loop; state 8 = ended */
            case 2:
                MPDisconnectAll();
                MPCleanup();
                isRunning = 0;
                gDsLink->state = 8;
                break;
            }
            OSUnlockMutex(gDsLinkMutex);
        }
        VIWaitForRetrace();
    }
    return NULL;
}
