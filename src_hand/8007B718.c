void CardInfo_Parse(CardInfo *self, void *data, u32 size);

/* Returns 1 while the card data is still loading. Parses the data once after loading. */
s32 CardInfo_Update(CardInfo *self) {
    if (self->file != NULL) {
        if (File_GetStatus(self->file) != 0) {
            return 1;
        }
        if (self->header == NULL && self->parsed == 0) {
            if (self->file != NULL && File_IsLoaded(self->file) != 0) {
                void *data;
                self->parsed = 1;
                data = (void *) File_GetData(self->file);
                CardInfo_Parse(self, data, File_GetSize(self->file));
            }
        }
    }
    return 0;
}
