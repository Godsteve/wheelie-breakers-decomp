extern char lbl_80254B20[];
extern char *lbl_803B12E0;
void *memset(void *dst, s32 value, u32 size);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
void *operator_new(u32 size, s32 heap);
void *File_ctorPriority(void *self, const char *path, u8 useMEM2, s8 priority);

/* Starts loading the two files that every story scene needs: positions and message window. */
void ScriptResource_LoadCommon(ScriptResource *self) {
    char path[0x200];
    void *file;

    memset(path, 0, sizeof(path));
    if (self->commonFileB == NULL) {
        strcpy(path, lbl_803B12E0);
        strcat(path, lbl_80254B20);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, path, 1, 1);
        }
        self->commonFileB = file;
        self->loadCount++;
    }
    memset(path, 0, sizeof(path));
    if (self->commonFileA == NULL) {
        strcpy(path, lbl_803B12E0);
        strcat(path, lbl_80254B20 + 0x14);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, path, 1, 1);
        }
        self->commonFileA = file;
        self->loadCount++;
    }
    self->state = 1;
}
