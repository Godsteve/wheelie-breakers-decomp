/* game/menu/matchup_match_up_entry__80111E28.c: CMatchUpEntry_NextData. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80111E28 size 0xE8 tested: wraps when index reaches the count | live: right after the last entry goes to the next group (Wii Remote data) */
#include "wb/menu.h"

typedef struct MatchUpDataGroup {
    void *names;
    s32 count;
} MatchUpDataGroup;

/* save data that a player can choose: group 0 to 2, item in the group */
typedef struct MatchUpDataSelect {
    u8 unk0[2];
    s8 group;
    s8 item;
    u8 unk4[0x10];
    MatchUpDataGroup groups[3];
} MatchUpDataSelect;

/* Called after the player went one entry to the right. If the entries of this group are used up, changes to the
 * next group (0 Wii Remote, 1 save slots, 2 current game), skipping empty groups, and starts with its first
 * entry. self is not used. */
void CMatchUpEntry_NextData(void *self, MatchUpDataSelect **player) {
    MatchUpDataSelect *select = *player;
    MatchUpDataGroup *groups[3];
    s8 group;
    s32 i;

    if (select != NULL && select->item >= select->groups[select->group].count) {
        select->item = 0;
        groups[0] = &select->groups[0];
        groups[1] = &select->groups[1];
        groups[2] = &select->groups[2];
        group = select->group;
        for (i = 0; i < 3; i++) {
            /* go on one group, from the last to the first */
            group++;
            if (group >= 3) {
                group = 0;
            }
            if (groups[group]->count != 0) {
                break;
            }
        }
        select->group = group;
    }
}
