u64 OSGetTime(void);

/* Stores the current time as save time in the active save slot. */
void GameData_StampSaveTime(GameData *self) {
    *(u64 *) &self->activeSlot->saveTimeHi = OSGetTime();
}
