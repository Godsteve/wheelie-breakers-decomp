/* game/story/race_tutorialdata.c  0x800B6508-0x800B66E0. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 File_GetStatus(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
s32 TutorialData_GetLesson(void *arg0, s32 arg1);
s32 TutorialData_IsLoading(s32 *arg0);
void TutorialData_LoadRequest(s32 *arg0);
s32 TutorialData_ctor(void *arg0);
s32 *TutorialData_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800B6508 size 0x14 tested: clears 0xC bytes | live: fresh memory: header 0, else Setup would do nothing */
s32 TutorialData_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    return (s32) arg0;
}

/* 800B651C size 0x6C tested: frees file and table | live: leaving the tutorial: deleted, file pointer 0 */
s32 *TutorialData_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            File_dtor((void *) temp_r3, 1);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800B6588 size 0x54 proven: async load of /Tutorial/Tutorial.dat */
void TutorialData_LoadRequest(s32 *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, (s32) "/Tutorial/Tutorial.dat", 1, 1);
    }
    *arg0 = var_r3;
}

/* 800B65DC size 0x40 tested: file-ready test | live: returning 1: Now Loading for ever; on: tutorial starts */
s32 TutorialData_IsLoading(s32 *arg0) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if ((temp_r3 != 0) && (File_GetStatus((void *) temp_r3) != 0)) {
        return 1;
    }
    return 0;
}

/* 800B661C size 0x94 tested: offset to pointer fix-up in 0xCC-byte steps | live: after it: header, 12 lessons and their step pointers in memory */
typedef struct TutorialPage {
    u8 data[0xCC];
} TutorialPage;

typedef struct TutorialChapter {
    s32 pageCount; /* 0x0 */
    u8 *pages;     /* 0x4: file holds 0, set after loading */
} TutorialChapter;

typedef struct TutorialHeader {
    u8 unk0[6];
    s16 chapterCount; /* 0x6 */
    u8 unk8[2];
} TutorialHeader;

typedef struct TutorialData {
    void *file;                /* 0x0 */
    TutorialHeader *header;    /* 0x4 */
    TutorialChapter *chapters; /* 0x8 */
} TutorialData;

void *File_GetData(void *file);

/* Works out where the parts of the loaded tutorial file are. The file starts with a header of 10 bytes, then
 * come the chapter records, then the pages of all chapters one after another. */
void TutorialData_Setup(TutorialData *self) {
    u8 *data;
    s32 i;

    /* Only done once. */
    if (self->header == NULL) {
        data = File_GetData(self->file);
        self->header = (TutorialHeader *)data;
        /* The chapter records follow the header. */
        data += 0xA;
        self->chapters = (TutorialChapter *)data;
        data += self->header->chapterCount * sizeof(TutorialChapter);
        for (i = 0; i < self->header->chapterCount; i++) {
            /* Fill in the pointer that every chapter keeps to its first page. */
            self->chapters[i].pages = data;
            data += self->chapters[i].pageCount * sizeof(TutorialPage);
        }
    }
}

/* 800B66B0 size 0x30 tested: returns lesson n | live: argument is the chosen lesson (0 and 2) */
s32 TutorialData_GetLesson(void *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s16 *, 6))) {
        return 0;
    }
    return M2C_FIELD(arg0, s32 *, 8) + (arg1 * 8);
}
