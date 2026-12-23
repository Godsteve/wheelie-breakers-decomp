s64 OSGetTime(void);

/* Adds the time since the last call to the play time of the save slot. It stops at 999:59:59. */
void GameData_UpdatePlayTime(GameData *self) {
    s64 now = OSGetTime();

    /* 0x800000F8 holds the bus clock; a quarter of it is the number of timer ticks per second. */
    self->activeSlot->playTime += (now - *(s64 *) &self->clockHi) / (*(u32 *) 0x800000F8 / 4);
    if (self->activeSlot->playTime > 999 * 3600 + 59 * 60 + 59) {
        self->activeSlot->playTime = 999 * 3600 + 59 * 60 + 59;
    }
    *(s64 *) &self->clockHi = now;
}
