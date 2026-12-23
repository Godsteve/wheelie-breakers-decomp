/* Returns 1 when the effect list can be used. The first time the file is found loaded, the places of its tables
 * are worked out. */
s32 EffectList_IsReady(EffectList *self) {
    if (self->data != NULL) {
        return 1;
    }
    if (self->file != NULL && File_IsLoaded(self->file) != 0) {
        u8 *data = (u8 *) File_GetData(self->file);
        /* Behind the 0xC byte header lie the effect records, the model records and a third table. The first two have 0x90 bytes per record. */
        u8 *next = data + 0xC;

        self->data = data;
        self->effectRecords = next;
        next += M2C_FIELD(data, s16 *, 6) * 0x90;
        self->modelRecords = next;
        next += M2C_FIELD(data, s16 *, 8) * 0x90;
        self->recordsC = next;
        return 1;
    }
    return 0;
}
