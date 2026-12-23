/* game/menu/title_opening__800EDA7C.c: COpening_IsLoading. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EDA7C size 0x11C proven: all File objects ready */
#include "wb/menu.h"

typedef struct Opening {
    /* 0x0 */ s32 state;
    /* 0x4 */ void *scriptFile;
    /* 0x8 */ void *movieTextFile;
    /* 0xC */ void **modelFiles;
    /* 0x10 */ void **cutFiles;
    /* 0x14 */ void **effectFiles;  /* 3 for each effect */
    /* 0x18 */ s32 modelFileCount;
    /* 0x1C */ s32 effectCount;
    /* 0x20 */ void *cuts;
    /* 0x24 */ s32 cut;
    /* 0x28 */ s32 cutCount;
} Opening;

s32 File_GetStatus(void *self);

/* returns 1 while a file is still loading */
s32 COpening_IsLoading(Opening *self) {
    s32 loading = 0;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < self->cutCount; i++) {
        if (self->cutFiles[i] != NULL && File_GetStatus(self->cutFiles[i])) {
            loading = 1;
            break;
        }
    }
    for (j = 0; j < self->modelFileCount; j++) {
        if (self->modelFiles[j] != NULL && File_GetStatus(self->modelFiles[j])) {
            loading = 1;
            break;
        }
    }
    for (k = 0; k < self->effectCount * 3; k++) {
        if (self->effectFiles[k] != NULL && File_GetStatus(self->effectFiles[k])) {
            loading = 1;
            break;
        }
    }
    return loading;
}
