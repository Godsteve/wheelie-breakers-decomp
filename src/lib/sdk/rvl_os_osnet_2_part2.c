/* lib/sdk/rvl_os_osnet_2_part2.c  0x80131364-0x8013141C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

extern s32 NWC24ShutdownBusy;
s32 NWC24Shutdown_(s32 final, u32 event);
s32 NWC24iRequestShutdown(u32 event, s32 *resultOut);
void OSReport(const char *format, ...);
extern const char lbl_8028D72C[];
extern s32 lbl_803B21C8;
extern s32 lbl_803B21CC;
extern s32 nwc24ShtRetryRest;

/* 80131364 size 0xB8 proven: string NWC24Shutdown_: Give up! */
/* shutdown function: true = the network part is ready, false = call again */
s32 NWC24Shutdown_(s32 final, u32 event) {
    if (final) {
        return 1;
    }
    if (lbl_803B21C8) {
        if (NWC24ShutdownBusy) {
            return 0;
        }
        if (lbl_803B21CC >= 0) {
            return 1;
        }
        if (nwc24ShtRetryRest > 0) {
            lbl_803B21C8 = 0;
            nwc24ShtRetryRest--;
        } else {
            OSReport(lbl_8028D72C);
            return 1;
        }
    } else {
        if (NWC24iRequestShutdown(event, &lbl_803B21CC) >= 0) {
            lbl_803B21C8 = 1;
        }
    }
    return 0;
}
