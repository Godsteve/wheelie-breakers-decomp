s64 OSGetTime(void);

/* Returns 1 when more than 60 seconds have passed since the play time was last counted. The menus use it to
 * decide whether saving is worth it. */
s32 GameData_IsMinutePassed(GameData *self) {
    return (u32) ((OSGetTime() - *(s64 *) &self->clockHi) / (*(u32 *) 0x800000F8 / 4)) > 60;
}
