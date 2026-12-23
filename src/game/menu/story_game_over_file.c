/* game/menu/story_game_over_file.c  0x80119AE0-0x80119CAC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CGameOverFile_GetCharData(void *arg0);
s32 CGameOverFile_GetWindowData(void *arg0);
s32 CGameOverFile_IsLoaded(s32 *arg0);
void CGameOverFile_Update(void *arg0);
s32 CGameOverFile_ctor(void *arg0, s32 arg1);
void *CGameOverFile_dtor(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80119AE0 size 0x18 proven: character +c */
s32 CGameOverFile_ctor(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return (s32) arg0;
}

/* 80119AF8 size 0x88 proven: frees two files */
void *CGameOverFile_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3_2 != NULL) {
            File_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 80119B80 size 0xAC proven: Menu/char_%d.brres and Menu/gameover_window.brres */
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

/* 80119C2C size 0x5C proven: state 1 to 2 when both ready */
void CGameOverFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, void **, 8)) != 0) && (File_IsLoaded(M2C_FIELD(arg0, void **, 4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 80119C88 size 0x14 proven: state == 2 */
s32 CGameOverFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 80119C9C size 0x8 proven: second file */
s32 CGameOverFile_GetWindowData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 8));
}

/* 80119CA4 size 0x8 proven: first file */
s32 CGameOverFile_GetCharData(void *arg0) {
    return File_GetData(M2C_FIELD(arg0, void **, 4));
}
