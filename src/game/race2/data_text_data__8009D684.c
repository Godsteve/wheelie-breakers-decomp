/* game/race2/data_text_data__8009D684.c: TextData_GetTextAndSize. Belongs to game/race2/data_text_data.c, kept apart because its declarations differ from its neighbours'. */
/* 8009D684 size 0x178 likely: same search, also returns record+4 | live: ran only where expected */
#include "wb/race2.h"

#pragma dont_inline off
#pragma inline_depth(8)
s32 File_IsLoaded(void *self);
void *File_GetData(void *self);
u32 File_GetSize(void *self);
void TextData_Parse(TextData *self, void *data, u32 size);

typedef struct TextFile {
    u8 unk0[0x10];
    s32 groupCount; /* 0x10 */
    TextGroup *groups; /* 0x14 */
} TextFile;

static inline s32 TextData_TryParse(TextData *self) {
    if (File_IsLoaded(self->file) != 0) {
        void *data = File_GetData(self->file);
        TextData_Parse(self, data, File_GetSize(self->file));
        return 1;
    }
    return 0;
}

/* Like TextData_GetText, but also gives the size of the text. size may be NULL. */
const char *TextData_GetTextAndSize(TextData *self, s32 group, s32 sub, s32 id, s32 *size) {
    TextGroup *groups;
    TextGroup *subs;
    TextGroup *texts;
    s32 i;
    s32 j;
    s32 k;

    if (self->parsed == 0 && TextData_TryParse(self) == 0) {
        return NULL;
    }
    groups = ((TextFile *) self->data)->groups;
    /* Level 1: the group. */
    for (i = 0; i < ((TextFile *) self->data)->groupCount; i++) {
        if (group == groups[i].id) {
            subs = groups[i].children;
            /* Level 2: the sub group. */
            for (j = 0; j < groups[i].count; j++) {
                if (sub == subs[j].id) {
                    texts = subs[j].children;
                    /* Level 3: the text itself. */
                    for (k = 0; k < subs[j].count; k++) {
                        if (id == texts[k].id) {
                            if (size != NULL) {
                                *size = texts[k].count;
                            }
                            return texts[k].children;
                        }
                    }
                    break;
                }
            }
            break;
        }
    }
    return NULL;
}
