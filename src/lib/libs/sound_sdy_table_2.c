/* lib/libs/sound_sdy_table_2.c  0x801F089C-0x801F0990. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F089C size 0xF4 likely: searches table 802A22B8 */
typedef struct SdyPriority {
    u8 priority;
    u8 priorityB;
} SdyPriority;

extern u32 Sdy_SoundCount;
extern SdyPriority Sdy_PriorityTable[];

/* Returns the priority of a voice (ids 0xEA to 0x3C4). Loops get 4 (every value of looped except 0, so also
 * 2 = "not said"), sounds in the 3D world 5 or 6, others the
 * value of the table. All other ids and ids outside the table get 7. */
u8 Sdy_LookupPriority(u32 soundId, s32 looped, u32 is3D) {
    /* the id is not in the table */
    if (Sdy_SoundCount - 1 < soundId) {
        return 7;
    }
    if (soundId >= 0xEA && soundId <= 0x3C4) {
        if (looped == 0) {
            if (is3D == 0) {
                return Sdy_PriorityTable[soundId].priority;
            }
            if (is3D == 1) {
                /* 15 single sounds with a value of their own, probably one for each rider */
                if (soundId == 0x105 || soundId == 0x135 || soundId == 0x161 || soundId == 0x190 || soundId == 0x1C3 ||
                    soundId == 0x1F2 || soundId == 0x221 || soundId == 0x24E || soundId == 0x27C || soundId == 0x2AA ||
                    soundId == 0x2D4 || soundId == 0x302 || soundId == 0x332 || soundId == 0x364 || soundId == 0x395) {
                    return 6;
                }
                return 5;
            }
            return 5;
        }
        return 4;
    }
    return 7;
}
