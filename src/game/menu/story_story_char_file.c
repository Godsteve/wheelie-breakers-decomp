/* game/menu/story_story_char_file.c  0x800F0F54-0x800F111C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CStoryCharFile_GetCharData(void *arg0);
s32 CStoryCharFile_GetPosData(void *arg0);
s32 CStoryCharFile_IsLoaded(s32 *arg0);
void CStoryCharFile_Update(void *arg0);
s32 CStoryCharFile_ctor(void *arg0);
void *CStoryCharFile_dtor(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800F0F54 size 0x10 proven: clears */
s32 CStoryCharFile_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return (s32) arg0;
}

/* 800F0F64 size 0x88 proven: frees two files */
void *CStoryCharFile_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            File_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800F0FEC size 0xB0 proven: Menu/char_%d.brres by save+98a, Menu/char_pos.brres */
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

/* 800F109C size 0x5C proven: state 1 to 2 when both ready */
void CStoryCharFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, void **, 4)) != 0) && (File_IsLoaded(M2C_FIELD(arg0, void **, 8)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 800F10F8 size 0x14 proven: state == 2 */
s32 CStoryCharFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800F110C size 0x8 proven: first file */
s32 CStoryCharFile_GetCharData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 4));
}

/* 800F1114 size 0x8 proven: second file */
s32 CStoryCharFile_GetPosData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 8));
}
