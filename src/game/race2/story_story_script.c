/* game/race2/story_story_script.c  0x8009F6A8-0x8009F900. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
s32 File_GetSize(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
s32 ScriptReader_GetNext(ScriptReader *self);
s32 ScriptReader_IsEnd(ScriptReader *self);
s32 ScriptReader_IsReady(ScriptReader *self);
s32 ScriptReader_Load(s32 *arg0, s32 arg1);
s32 ScriptReader_Next(ScriptReader *self);
ScriptReader *ScriptReader_ctor(ScriptReader *self);
s32 *ScriptReader_dtor(s32 *arg0, s32 arg1);
M2C_UNK StoryScript_Init();
void StoryScript_Release(StoryScript *self);
s32 StoryScript_ctor(s32 arg0);
s32 StoryScript_dtor(StoryScript *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 8009F6A8 size 0x1C proven: clears 0x18 object */
ScriptReader *ScriptReader_ctor(ScriptReader *self) {
    self->file = NULL;
    self->next = NULL;
    self->data = NULL;
    self->header = NULL;
    self->offset = 0;
    return self;
}

/* 8009F6C4 size 0x6C proven: closes file */
s32 *ScriptReader_dtor(s32 *arg0, s32 arg1) {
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

/* 8009F730 size 0x60 proven: opens script file */
s32 ScriptReader_Load(s32 *arg0, s32 arg1) {
    s32 var_r3;

    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, arg1, 1, 1);
    }
    *arg0 = var_r3;
    return 1;
}

/* 8009F790 size 0x7C proven: sets pointers, first op after 0xC header */
s32 ScriptReader_IsReady(ScriptReader *self) {
    s32 temp_r31;
    s32 temp_r3;

    if (File_IsLoaded(self->file) != 0) {
        temp_r31 = File_GetSize(self->file);
        temp_r3 = File_GetData(self->file);
        if (temp_r31 != 0) {
            self->current = (u8 *) temp_r3;
            self->data = (void *) temp_r3;
            self->header = (void *) temp_r3;
            self->next = temp_r3 + 0xC;
        }
        return 1;
    }
    return 0;
}

/* 8009F80C size 0x44 proven: moves by op length byte +1 */
s32 ScriptReader_Next(ScriptReader *self) {
    u32 temp_r5;
    u8 *temp_r4;

    temp_r5 = self->offset;
    if (temp_r5 >= (u32) M2C_FIELD(self->header, u32 *, 8)) {
        return 0;
    }
    temp_r4 = self->next;
    self->current = temp_r4;
    self->next = &temp_r4[M2C_FIELD(temp_r4, u8 *, 1)];
    self->offset = temp_r5 + M2C_FIELD(temp_r4, u8 *, 1);
    return 1;
}

/* 8009F850 size 0x24 proven: offset >= size at header+8 */
/* Returns 1 when the whole story script has been read. */
s32 ScriptReader_IsEnd(ScriptReader *self) {
    return self->offset >= M2C_FIELD(self->header, u32 *, 8);
}

/* 8009F874 size 0x8 likely: getter +4 | live: ran only where expected */
s32 ScriptReader_GetNext(ScriptReader *self) {
    return (s32) self->next;
}

/* 8009F87C size 0x30 proven: calls StoryScript_Init */
s32 StoryScript_ctor(s32 arg0) {
    StoryScript_Init();
    return arg0;
}

/* 8009F8AC size 0x54 proven: calls StoryScript_Release */
s32 StoryScript_dtor(StoryScript *self, s32 arg1) {
    if (self != NULL) {
        StoryScript_Release(self);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
