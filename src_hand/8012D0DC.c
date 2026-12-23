enum { DVD_COVER_CLOSED = 2 };
/* what was in the drive before the restart */
enum { OS_DISC_STATE_SAME = 1, OS_DISC_STATE_UNKNOWN = 2, OS_DISC_STATE_OPEN = 3 };

u32 __DVDGetCoverStatus(void);
s32 __OSGetRTCFlags(u32 *flags);

/* Tells whether the disc is still the one from before: OPEN when the cover is open, SAME when it was the same
 * before and no flag in the clock chip is set, else UNKNOWN. */
s32 __OSGetDiscState(u32 lastState) {
    u32 flags;

    if (__DVDGetCoverStatus() != DVD_COVER_CLOSED) {
        return OS_DISC_STATE_OPEN;
    }
    if (lastState == OS_DISC_STATE_SAME && __OSGetRTCFlags(&flags) && flags == 0) {
        return OS_DISC_STATE_SAME;
    }
    return OS_DISC_STATE_UNKNOWN;
}
