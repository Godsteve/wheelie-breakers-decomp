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
