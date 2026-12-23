#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern WDNotification lbl_80377900 __attribute__((aligned(32)));      /* the driver writes into it */

s32 WD_ReceiveNotification(WDNotification *notification);
void MP_AddMember(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length);
void MP_RemoveMember(u32 aid, u32 reason, const MACAddress *macAddress);
void MP_BeaconDone(void);
void MP_NotifyMainThread(void);

enum {
    WD_NOTIFICATION_CONNECTED,
    WD_NOTIFICATION_DISCONNECTED,
    WD_NOTIFICATION_BEACON_DONE = 3,
    WD_NOTIFICATION_FRAME = 5,
    WD_NOTIFICATION_LAST = 6
};

/* message about a child that joined or left */
typedef struct WDConnection {
    /* 0x0 */ MACAddress macAddress;
    /* 0x6 */ u16 aid;
    /* 0x8 */ u16 length;                   /* length of the data; the reason for a disconnection */
    /* 0xA */ u8 unkA[2];
    /* 0xC */ u8 data[0x80];
} __attribute__((packed)) WDConnection;

static inline s32 HandleNotifications(void) {
    WDNotification *notification = &lbl_80377900;

    for (;;) {
        s32 result = WD_ReceiveNotification(&lbl_80377900);

        if (result == WD_RESULT_NOT_INITIALIZED) {
            return MP_RESULT_CANCELED;
        }
        if (result != 0) {
            return MP_RESULT_FATAL_ERROR;
        }
        switch (notification->type) {
        case WD_NOTIFICATION_CONNECTED:
            {
                WDConnection *connection = (WDConnection *)&notification->macAddress;

                MP_AddMember(connection->aid, &connection->macAddress, connection->data, connection->length);
            }
            break;
        case WD_NOTIFICATION_DISCONNECTED:
            MP_RemoveMember(notification->aid, notification->length, &notification->macAddress);
            break;
        case 2:
            break;
        case WD_NOTIFICATION_BEACON_DONE:
            MP_BeaconDone();
            break;
        case 4:
            break;
        case WD_NOTIFICATION_FRAME:
            MP_NotifyMainThread();
            break;
        case WD_NOTIFICATION_LAST:
            break;
        }
    }
}

/* waits for messages of the driver until the driver stops or reports an error */
void *HandleNotification(void *arg) {
    HandleNotifications();
    return NULL;
}
