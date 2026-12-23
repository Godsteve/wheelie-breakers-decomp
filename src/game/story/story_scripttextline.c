/* game/story/story_scripttextline.c  0x800A3124-0x800A327C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

f32 CTextPane_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 ScriptTextLine_Clear(ScriptTextLine *self);
void ScriptTextLine_Draw(ScriptTextLine *self);
s32 ScriptTextLine_IsFinished(ScriptTextLine *self);
void ScriptTextLine_Set(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 arg5, s8 arg6, s8 arg7, f32 farg0, u8 arg_sp8, u8 arg_spC);
void ScriptTextLine_Update(ScriptTextLine *self);
s32 TextData_GetTextAndSize(s32, s32, s32, s32, s32);
extern s32 gTextData;
void *memset(void *dst, s32 value, u32 size);

/* 800A3124 size 0x54 tested: clears all fields | live: text line memory and off/on in the story talk */
/* Empties a text line. */
s32 ScriptTextLine_Clear(ScriptTextLine *self) {
    self->used = 0;
    memset(self, 0, 0x1C);
    self->typing = 0;
    self->shownLength = -1;
    return 1;
}

/* 800A3178 size 0x34 tested: advances the shown length while typing | live: text line memory and off/on in the story talk */
void ScriptTextLine_Update(ScriptTextLine *self) {
    s32 temp_r0;
    s32 temp_r5;

    if ((s32) self->typing != 0) {
        temp_r5 = self->length;
        temp_r0 = self->shownLength + 1;
        self->shownLength = temp_r0;
        if (temp_r0 >= temp_r5) {
            self->shownLength = temp_r5;
            self->typing = 0;
        }
    }
}

/* 800A31AC size 0x94 tested: text, speed, position, colour | live: text line memory and off/on in the story talk */
void ScriptTextLine_Set(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 arg5, s8 arg6, s8 arg7, f32 farg0, u8 arg_sp8, u8 arg_spC) {
    M2C_FIELD(arg0, s32 *, 0) = TextData_GetTextAndSize(gTextData, arg2, arg3, arg4, arg0 + 0x14);
    M2C_FIELD(arg0, s8 *, 4) = arg5;
    M2C_FIELD(arg0, s8 *, 5) = arg6;
    M2C_FIELD(arg0, s8 *, 6) = arg7;
    M2C_FIELD(arg0, u8 *, 7) = arg_sp8;
    M2C_FIELD(arg0, f32 *, 0x10) = farg0;
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
    M2C_FIELD(arg0, s8 *, 0x1C) = 1;
    M2C_FIELD(arg0, u8 *, 0x1D) = arg_spC;
    M2C_FIELD(arg0, s32 *, 0x20) = -1;
}

/* 800A3240 size 0x2C tested: if used and text set, tail call to the text draw | live: off: this part of the picture vanishes */
void ScriptTextLine_Draw(ScriptTextLine *self) {
    void *temp_r4;

    if ((u8) self->used == 1) {
        temp_r4 = self->text;
        if (temp_r4 != NULL) {
            CTextPane_DrawText(self->unk18, (s32) temp_r4, 1, -1);
        }
    }
}

/* 800A326C size 0x10 tested: typing flag test | live: text line memory and off/on in the story talk */
s32 ScriptTextLine_IsFinished(ScriptTextLine *self) {
    return self->typing == 0;
}
