extern u8 gMatchUpEntryFlag;
extern u8 gMatchUpEntrySelection[0x30];

/* Forgets which data the players chose in the entry screen of the match-up menus. The flag tells the screen
 * whether there is an earlier choice to restore. */
void MatchUpEntry_ClearSelection(void) {
    memset(gMatchUpEntrySelection, 0, sizeof(gMatchUpEntrySelection));
    gMatchUpEntryFlag = 0;
}
