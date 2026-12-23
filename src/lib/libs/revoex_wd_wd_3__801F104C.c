/* lib/libs/revoex_wd_wd_3__801F104C.c: WD_ReceiveNotification. Belongs to lib/libs/revoex_wd_wd_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801F104C size 0xD8 likely: ioctlv 0x8001 */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

void *iosAllocAligned(s32 heap, u32 size, u32 align);
s32 iosFree(s32 heap, void *block);
WDWork *WDi_GetWork(void);
s32 WDi_Ioctlv(s32 command, u32 inCount, u32 outCount, IOSVector *vectors);

/* Waits for the next message of the wireless driver, for example that a DS has joined or left, and copies it to
 * notification. Returns the result of the driver, below 0 for an error. */
s32 WD_ReceiveNotification(WDNotification *notification) {
    typedef struct ReceiveNotificationParam {
        /* 0x00 */ IOSVector vectors[1];
        /* 0x08 */ WDNotification notification;
    } ReceiveNotificationParam;
    s32 result;
    ReceiveNotificationParam *param = iosAllocAligned(WDi_GetWork()->heap, sizeof(ReceiveNotificationParam), 0x20);

    param->vectors[0].base = &param->notification;
    param->notification = *notification;
    param->vectors[0].length = sizeof(param->notification);
    result = WDi_Ioctlv(WD_IOCTLV_RECEIVE_NOTIFICATION, 0, 1, param->vectors);
    *notification = param->notification;
    iosFree(WDi_GetWork()->heap, param);
    return result;
}
