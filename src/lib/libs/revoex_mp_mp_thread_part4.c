/* lib/libs/revoex_mp_mp_thread_part4.c  0x801F4780-0x801F48A8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_DestroyNotifyThread(void);
extern void *MP_Work;
M2C_UNK OSJoinThread(void *, M2C_UNK);
void fn_801F47E0(void);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 801F4780 size 0x60 likely: thread entry / control, call structure */
void MP_DestroyNotifyThread(void) {
    void *temp_r31;

    temp_r31 = MP_Work;
    if (temp_r31 != NULL) {
        if ((s32) M2C_FIELD(temp_r31, u16 *, 0xE8B8) != 0) {
            OSJoinThread(temp_r31 + 0xE5F0, 0);
        }
        memset(temp_r31 + 0xE5F0, 0, 0x318);
    }
}

/* 801F47E0 size 0x4 none:  */
void fn_801F47E0(void) {

}

/* 801F47E4 size 0xC4 likely: OS thread entry, WD_ReceiveNotification */
#pragma push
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
#pragma pop
