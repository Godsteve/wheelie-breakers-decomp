void *operator_new(u32 size, s32 heap);
void *File_ctorPriority(void *self, const char *path, u8 priority, s8 loadPriority);

#pragma dont_inline off
#pragma inline_depth(8)
/* starts reading the card table unless it is already loading or parsed */
static inline void CardInfo_Load(CardInfo *self, const char *path) {
    if (!self->parsed && self->file == NULL) {
        void *file = operator_new(0x10C, 1);

        if (file != NULL) {
            file = File_ctorPriority(file, path, 1, 1);
        }
        self->file = file;
    }
}

/* Loads /Card/CardInfo.dat unless a file is already set. */
void CardInfo_LoadDefault(CardInfo *self) {
    if (self->file == NULL) {
        CardInfo_Load(self, "/Card/CardInfo.dat");
    }
}
