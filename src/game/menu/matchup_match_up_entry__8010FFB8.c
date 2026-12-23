/* game/menu/matchup_match_up_entry__8010FFB8.c: MatchUpEntry_ClearSelection. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 8010FFB8 size 0x38 likely: clears 0x30 bytes at lbl_802A7D30 and byte lbl_803B2040, called from CMatchUpTask Init | live: ran only where expected */
#include "wb/menu.h"

extern u8 gMatchUpEntryFlag;
extern u8 gMatchUpEntrySelection[0x30];

/* Forgets which data the players chose in the entry screen of the match-up menus. The flag tells the screen
 * whether there is an earlier choice to restore. */
void MatchUpEntry_ClearSelection(void) {
    memset(gMatchUpEntrySelection, 0, sizeof(gMatchUpEntrySelection));
    gMatchUpEntryFlag = 0;
}
