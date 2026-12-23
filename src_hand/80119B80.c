void *operator_new(u32 size, s32 heap);
void *File_ctor(void *self, const char *path, s8 type);
void *File_ctorPriority(void *self, const char *path, u8 type, s8 priority);
extern char lbl_80275A48[][0x40]; /* picture file per GP */

typedef struct CGameOverFile {
    s32 loading;
    void *picture;
    void *window;
    s32 grandPrix;
} CGameOverFile;

/* Starts loading the two files of the "game over" window of a Grand Prix: a picture that depends on the Grand
 * Prix, and the window. Does nothing when they are already there. */
void CGameOverFile_Load(CGameOverFile *self) {
    void *file;

    if (self->picture == NULL && self->window == NULL) {
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, lbl_80275A48[self->grandPrix], 1, 1);
        }
        self->picture = file;
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, "Menu/gameover_window.brres", 1, 1);
        }
        self->window = file;
        self->loading = 1;
    }
}
