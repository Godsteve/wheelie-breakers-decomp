/* lib/sdk/rvl_os_oslaunch_2__80132364.c: __OSGetValidTicketIndex. Belongs to lib/sdk/rvl_os_oslaunch_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80132364 size 0x1F0 guess: picks the ticket view with usable play time */
#include "wb/sdk.h"

/* wb-flags: -ipa file */
#pragma use_lmw_stmw off
typedef struct ESTicketView { /* size 0xD8 */
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ u8 sysAccessMask[2];
    /* 0x1A */ u8 unk1A[0xBE];
} ESTicketView;
enum { PLAY_TIME_PERMANENT = 0, PLAY_TIME_LIMITED = 1, PLAY_TIME_OTHER = 9 };
extern const char lbl_8028D80C[];               /* "NULL pointer detected: line %d in %s\n" */
extern const char lbl_8028D834[];               /* "OSLaunch.c" */
void OSReport(const char *format, ...);
s32 __OSGetPlayTime(ESTicketView *ticket, s32 *type, u32 *playTime);

/* picks the ticket without time limit that allows the most, or the one with the most time left */
s32 __OSGetValidTicketIndex(ESTicketView *tickets, u32 count) {
    s32 result = 0;
    s32 i = 0;
    s32 best = 0;
    s32 permanent = 0;
    u32 maxBits = 0;
    u32 maxTime = 0;

    if (tickets == NULL) {
        OSReport(lbl_8028D80C, 387, lbl_8028D834);
        return -1017;
    }
    for (i = 0; i < count; i++) {
        u32 playTime;
        u16 mask;
        s32 type;

        result = __OSGetPlayTime(&tickets[i], &type, &playTime);
        if (result > 0) {
            result = 0;
            continue;
        } else if (result != 0) {
            return result;
        }
        switch (type) {
        case PLAY_TIME_PERMANENT: {
            u32 bit;
            u32 bits = 0;

            if (!permanent) {
                best = i;
                permanent = 1;
            }
            mask = (u16)(tickets[i].sysAccessMask[1] << 8 | tickets[i].sysAccessMask[0]);
            for (bit = 0; bit < 16; bit++) {
                if (mask & (1 << bit)) {
                    bits++;
                }
            }
            if (bits > maxBits) {
                best = i;
                maxBits = bits;
            }
            break;
        }
        case PLAY_TIME_LIMITED:
            if (!permanent && playTime > maxTime) {
                best = i;
                maxTime = playTime;
            }
            break;
        case PLAY_TIME_OTHER:
            break;
        default:
            break;
        }
    }
    if (!permanent && maxTime == 0) {
        return -1;
    }
    return best;
}
