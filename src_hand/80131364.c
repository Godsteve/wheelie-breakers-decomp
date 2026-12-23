extern s32 lbl_803B21C8;          /* the request was sent */
extern s32 lbl_803B21CC;          /* its result */
extern s32 NWC24ShutdownBusy;
extern s32 nwc24ShtRetryRest;     /* tries that are left */
extern const char lbl_8028D72C[]; /* error text */

void OSReport(const char *format, ...);
s32 NWC24iRequestShutdown(u32 event, s32 *resultOut);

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
