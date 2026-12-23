/* Returns 1 when the monster action list can be used. The first time the file is found loaded, the places of
 * its tables are worked out. */
s32 MonsterInfo_IsReady(MonsterInfo *self) {
    if (self->data != NULL) {
        return 1;
    }
    if (self->file != NULL && File_IsLoaded(self->file) != 0) {
        u8 *data = (u8 *) File_GetData(self->file);
        /* Behind the 0xC byte header lie the action records (0x114 bytes each) and then the racer effect records. */
        u8 *next = data + 0xC;

        self->data = data;
        self->actionRecords = next;
        next += M2C_FIELD(data, s16 *, 6) * 0x114;
        self->racerEffectRecords = next;
        return 1;
    }
    return 0;
}
