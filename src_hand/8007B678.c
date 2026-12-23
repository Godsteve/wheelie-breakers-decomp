void CardInfo_Parse(CardInfo *self, void *data, u32 size);

/* Returns 1 when the card data can be used. The first time the file is found loaded, it is also parsed. Without
 * a file the answer is 1 as well. */
s32 CardInfo_IsReady(CardInfo *self) {
    void *data;
    s32 isReady;

    if (self->parsed != 0) {
        return 1;
    }
    isReady = 0;
    if (self->file != NULL) {
        if (File_IsLoaded(self->file) != 0) {
            isReady = 1;
            self->parsed = 1;
            data = (void *) File_GetData(self->file);
            CardInfo_Parse(self, data, File_GetSize(self->file));
        }
    } else {
        isReady = 1;
    }
    return isReady;
}
