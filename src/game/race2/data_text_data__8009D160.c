/* game/race2/data_text_data__8009D160.c: TextData_Create. Belongs to game/race2/data_text_data.c, kept apart because its declarations differ from its neighbours'. */
/* 8009D160 size 0x118 proven: allocates gTextData and opens /Text/TextDataUs.dat */
#include "wb/race2.h"

s32 TextData_Load(TextData *self);
void *operator_new(u32 size, s32 heap);
void *File_ctorPriority(void *self, const char *path, u8 heap, s8 priority);
extern TextData *gTextData;
extern const char sTextDataPath[];
void *File_dtor(void *self, s32 flags);

#pragma dont_inline off
#pragma inline_depth(8)
inline TextData *TextData_ctor(TextData *self) {
    self->file = NULL;
    return self;
}

inline s32 TextData_Load(TextData *self) {
    void *file;

    if (self->file != NULL) {
        return 1;
    }
    self->file = NULL;
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorPriority(file, sTextDataPath, 1, 1);
    }
    self->file = file;
    self->data = NULL;
    self->parsed = 0;
    if (self->file != NULL) {
        return 1;
    }
    self->unkC = NULL;
    self->unk10 = NULL;
    self->groups = NULL;
    return 0;
}

inline void TextData_Release(TextData *self) {
    if (self->file != NULL) {
        if (self->file != NULL) {
            File_dtor(self->file, 1);
            self->file = NULL;
        }
    }
}

/* Creates the text data once and starts loading its file. Returns 1 when that worked; 0 on failure or if the
 * text data already exists. */
s32 TextData_Create(void) {
    if (gTextData == NULL) {
        TextData *self = operator_new(sizeof(TextData), 0);
        if (self != NULL) {
            TextData_ctor(self);
        }
        gTextData = self;
        if (TextData_Load(self) == 0) {
            self = gTextData;
            if (self != NULL) {
                TextData_Release(self);
                gTextData = NULL;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
