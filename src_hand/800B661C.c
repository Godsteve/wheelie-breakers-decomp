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
