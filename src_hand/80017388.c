extern char lbl_802434F8[];
extern u8 g_debugFontMutex[];
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
File *File_ctor(File *self, char *path, s8 priority);
void *nw4r_ut_ResFont_ctor(void *self);
void *nw4r_ut_TextWriterBase_ctor(void *self);
void OSInitMutex(void *mutex);

/* Sets up the debug text: empties the line list, asks for the font file and creates the font and the text
 * writer. The font can be used only after ready is set, once the file has been loaded. */
void DebugFont_Init(DebugFont *self) {
    void *object;

    self->count = 0;
    memset(self->entries, 0, sizeof(self->entries));
    object = operator_new(sizeof(File), 0);
    if (object != NULL) {
        object = File_ctor(object, lbl_802434F8, 1);
    }
    self->file = object;
    object = operator_new(0x1C, 0);
    if (object != NULL) {
        object = nw4r_ut_ResFont_ctor(object);
    }
    self->font = object;
    object = operator_new(0x64, 0);
    if (object != NULL) {
        object = nw4r_ut_TextWriterBase_ctor(object);
    }
    self->textWriter = object;
    self->ready = 0;
    OSInitMutex(g_debugFontMutex);
}
