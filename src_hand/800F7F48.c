void *operator_new(u32 size, s32 heap);
void *CMatchUpEntry_ctor(void *self, s32 maxPlayers);
void CMatchUpEntry_Load(void *self);
s32 CMatchUpEntry_WaitLoad(void *self);

/* Opens the entry screen of the match-up menus. The first call creates it and starts loading, later calls wait
 * for the files. Returns 1 while loading and 0 when the screen is ready. */
s32 CMatchUpTask_InitEntry(CMatchUpTask *self) {
    if (self->entry == NULL) {
        void *entry = operator_new(0x358, 1);

        if (entry != NULL) {
            entry = CMatchUpEntry_ctor(entry, 4);
        }
        self->entry = entry;
        CMatchUpEntry_Load(self->entry);
    } else if (CMatchUpEntry_WaitLoad(self->entry)) {
        return 0;
    }
    return 1;
}
