/* lib/libs/sound_sdy_table_2__801F0990.c: Sdy_LookupPriorityB. Belongs to lib/libs/sound_sdy_table_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0990 size 0x48 guess: searches table 802A22B8 */
#include "wb/libs.h"

typedef struct SdyPriority {
    u8 priority;
    u8 priorityB;
} SdyPriority;

extern u32 Sdy_SoundCount;
extern SdyPriority Sdy_PriorityTable[];

/* Returns the second priority of a voice (ids 0xEA to 0x3C4) from the table. All other ids give 0. */
u8 Sdy_LookupPriorityB(u32 soundId) {
    if (Sdy_SoundCount - 1 < soundId) {
        return 0;
    }
    if (soundId >= 0xEA && soundId <= 0x3C4) {
        return Sdy_PriorityTable[soundId].priorityB;
    }
    return 0;
}
