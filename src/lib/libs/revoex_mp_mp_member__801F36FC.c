/* lib/libs/revoex_mp_mp_member__801F36FC.c: MP_AddMemberLinkLevel. Belongs to lib/libs/revoex_mp_mp_member.c, kept apart because its declarations differ from its neighbours'. */
/* 801F36FC size 0x40 guess: member table handling, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* Stores the newest radio link level of a console. The last 16 values are kept in a ring. */
void MP_AddMemberLinkLevel(u32 aid, u32 level) {
    MPWork *work = MP_Work;
    u32 index = work->linkLevelIndex[aid];

    work->linkLevels[aid][index] = level;
    index++;
    /* wrap around at the end of the ring */
    if (index >= 16) {
        index = 0;
    }
    work->linkLevelIndex[aid] = index;
}
