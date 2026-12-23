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

/* Called after the player went one entry to the left. If the entry number is below 0, changes to the group
 * before (0 Wii Remote, 1 save slots, 2 current game), skipping empty groups. self is not used. */
void CMatchUpEntry_PrevData(void *self, MatchUpDataSelect **player) {
    MatchUpDataSelect *select = *player;
    MatchUpDataGroup *groups[3];
    s8 group;
    s32 i;

    if (select != NULL && select->item < 0) {
        select->item = 0;
        groups[0] = &select->groups[0];
        groups[1] = &select->groups[1];
        groups[2] = &select->groups[2];
        group = select->group;
        for (i = 0; i < 3; i++) {
            /* go back one group, from the first to the last */
            group--;
            if (group < 0) {
                group = 2;
            }
            if (groups[group]->count != 0) {
                break;
            }
        }
        select->group = group;
        /* save slots: start with the last one */
        if (select->group == 1) {
            select->item = select->groups[1].count - 1;
        }
    }
}
