/* lib/libs/sound_sdy_play_3_part6.c  0x801EDDFC-0x801EDF44. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801EDDFC size 0x148 guess: voice limit helper */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define REQUEST_COUNT     0x100
#define VOICE_FIRST       0x3A7     /* sound numbers of the voices of the characters */
#define VOICE_LAST        0x3C4
#define VOICE_MAX         4
#define STATE_PLAYING     4

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;
    /* 0x10 */ u8 unk10[0x40];
} SdyReq;

extern SdyReq Sdy_RequestTable[REQUEST_COUNT];
extern s32 Sdy_ListenerCount;
extern s32 lbl_803B2848;            /* sounds that are playing on sound player 1 */
s8 Sdy_LimitVoicesB(void);          /* voices that still wait in the ring of orders */

/* The voices that are heard now. It stops counting at the limit. */
static inline s8 CountPlayingVoices(void) {
    s32 i;
    s8 count = 0;

    for (i = 0; i < REQUEST_COUNT; i++) {
        SdyReq *slot = &Sdy_RequestTable[i];
        if (slot->handle == 0) {
            continue;
        }
        switch (slot->state) {
        case STATE_PLAYING:
            if (slot->soundId >= VOICE_FIRST && slot->soundId <= VOICE_LAST) {
                count++;
                if (count >= VOICE_MAX) {
                    return count;
                }
            }
            break;
        }
    }
    return count;
}

/* How many more character voices may start now. With more players on the screen
   more of them may speak at the same time.
   Not finished: the address of the request table is ready two instructions too late. */
s32 Sdy_LimitVoicesA(void) {
    s8 waiting; s8 playing; s8 max;
    /* Voices that wait and voices that are heard. */
    waiting = Sdy_LimitVoicesB();
    playing = CountPlayingVoices();
    /* Each player has one listener: 2 voices for up to two players, 3 for three, 4 for four. */
    switch (Sdy_ListenerCount) {
    case 1:
        max = 2;
        break;
    case 2:
        max = 2;
        break;
    case 3:
        max = 3;
        break;
    case 4:
        max = 4;
        break;
    default:
        max = 2;
        break;
    }

    /* Take away what is already in use; never less than 0. */
    max -= waiting;
    max -= playing;
    max -= lbl_803B2848;
    return max > 0 ? max : 0;
}
#endif
