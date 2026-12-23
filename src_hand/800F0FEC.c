extern void *gGameData;
extern char lbl_80273658[];

typedef struct CStoryCharFile {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
} CStoryCharFile;

/* Starts loading two files: the character pictures of the current story stage and the layout with their places.
 * Does nothing if the first one is already there. */
void CStoryCharFile_Load(CStoryCharFile *self) {
    s16 stage;
    s32 pictureFile;
    s32 positionFile;

    if (self->unk4 == NULL) {
        /* story stage from the save slot */
        stage = M2C_FIELD(GameData_GetActiveSlot(gGameData), s16 *, 0x98A);
        pictureFile = operator_new(0x10C, 1);
        if (pictureFile != 0) {
            /* the table holds one path of 64 letters for each stage */
            pictureFile = File_ctorPriority((void *) pictureFile, (s32) (lbl_80273658 + (stage << 6)), 1, 1);
        }
        self->unk4 = pictureFile;
        positionFile = operator_new(0x10C, 1);
        if (positionFile != 0) {
            /* layout with the places of the characters */
            positionFile = File_ctorPriority((void *) positionFile, (s32) "Menu/char_pos.brres", 1, 1);
        }
        self->unk8 = positionFile;
        self->unk0 = 1;
    }
}
