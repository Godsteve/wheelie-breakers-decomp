/* game/race2/data_text_data.c  0x8009D278-0x8009D528. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
s32 File_GetSize(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
s32 TextData_IsReady(s32 *arg0);
s32 TextData_Load(TextData *self);
void TextData_Parse(TextData *self, void *arg1, s32 arg2);
s32 operator_new(s32 arg0, s32 arg1);

/* 8009D278 size 0x9C proven: opens /Text/TextDataUs.dat */
s32 TextData_Load(TextData *self) {
    s32 var_r3;

    if ((void *) self->file != NULL) {
        return 1;
    }
    self->file = NULL;
    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, (s32) "/Text/TextDataUs.dat", 1, 1);
    }
    self->file = (void *) var_r3;
    self->data = NULL;
    self->parsed = 0;
    if (var_r3 != 0) {
        return 1;
    }
    self->unkC = NULL;
    self->unk10 = NULL;
    self->groups = NULL;
    return 0;
}

/* 8009D314 size 0x70 proven: file loaded then parse */
s32 TextData_IsReady(s32 *arg0) {
    s32 temp_r31;

    if (File_IsLoaded((void *) *arg0) != 0) {
        temp_r31 = File_GetData((void *) *arg0);
        TextData_Parse((TextData *) arg0, (void *) temp_r31, File_GetSize((void *) *arg0));
        return 1;
    }
    return 0;
}

/* 8009D384 size 0x1A4 proven: converts group/sub/item counts to pointers (0xC records) */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma cplusplus on
extern "C" {
/* The text file is a tree: groups, sub-groups, texts. Each table entry has a number, a count and a place for a
 * pointer that is filled in after loading. */
typedef struct PText { s32 id; s32 count; u16 *text; } PText; /* count: length in bytes */
typedef struct PSub { s32 id; s32 count; PText *texts; } PSub; /* count: number of texts */
typedef struct PGroup { s32 id; s32 count; PSub *subs; } PGroup; /* count: number of sub-groups */
typedef struct PFile {
    u8 unk0[0x10];
    s32 groupCount; /* 0x10 */
    PGroup *groups; /* 0x14 */
    u8 data[1]; /* 0x18 the tables follow each other from here */
} PFile;
typedef struct PTextData {
    void *file; /* 0x0 */
    PFile *data; /* 0x4 */
    u8 isReady; /* 0x8 */
    PSub *firstSubs; /* 0xC */
    PText *firstTexts; /* 0x10 */
    PGroup *groups; /* 0x14 */
} PTextData;

/* Prepares a loaded text file for use: works out where each table and each text lies and writes these pointers
 * into the file. With size 0 nothing happens.
 * Not finished: one store stands one place too early, before a multiplication. */
void TextData_Parse(PTextData *self, PFile *data, u32 size) {
    PSub *subs;
    u8 *textBase;
    s32 total;
    u8 *subBase;
    PText *texts;
    u16 *next;

    if (size != 0) {
        self->data = data;
        /* The groups come first, the table of all sub-groups lies behind them. */
        subBase = data->data;
        data->groups = (PGroup *) subBase;
        subBase += data->groupCount * sizeof(PGroup);
        subs = (PSub *) subBase;
        /* Give each group its part of the sub-groups and count them all. */
        total = 0;
        for (s32 i = 0; i < self->data->groupCount; i++) {
            PGroup *group = &self->data->groups[i];
            group->subs = subs;
            total += group->count;
            subs += group->count;
        }
        /* Behind the sub-groups lies the table of all texts; each sub-group gets its part. */
        textBase = (u8 *) (subBase + total * sizeof(PSub));
        texts = (PText *) textBase;
        total = 0;
        for (s32 i = 0; i < self->data->groupCount; i++) {
            PGroup *group = &self->data->groups[i];
            for (s32 j = 0; j < group->count; j++) {
                PSub *sub = &group->subs[j];
                sub->texts = texts;
                total += sub->count;
                texts += sub->count;
            }
        }
        /* The characters lie at the end, one text directly behind the other. */
        next = (u16 *) (textBase + total * sizeof(PText));
        for (s32 i = 0; i < self->data->groupCount; i++) {
            PGroup *group = &self->data->groups[i];
            for (s32 j = 0; j < group->count; j++) {
                PSub *sub = &group->subs[j];
                for (s32 k = 0; k < sub->count; k++) {
                    PText *text = &sub->texts[k];
                    text->text = (u16 *) next;
                    next = (u16 *) ((u8 *) next + text->count);
                }
            }
        }
        /* Keep the starts of the tables. */
        self->groups = self->data->groups;
        self->firstSubs = self->groups->subs;
        self->firstTexts = self->firstSubs->texts;
        self->isReady = 1;
    }
}
}
#pragma cplusplus reset
#endif
