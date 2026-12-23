/* game/race1/system_font_mgr_part4.c  0x80075AD8-0x8007621C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 FontMgr_CountBytes(FontLines *self, u8 *text, s32 byteCount);
s32 FontMgr_CountChars(FontLines *self, u8 *text, s32 byteCount);
void FontMgr_SetLine(FontLines *self, s32 isRuby, s32 lineNo, s32 color, s32 charCount, s32 fontKind, f32 x, f32 y, f32 z, f32 w);
s32 GameData_Get(void);
extern s32 gGameData;

/* 80075AD8 size 0x8 proven: returns gGameData */
s32 GameData_Get(void) {
    return gGameData;
}

/* 80075AE0 size 0x224 proven: inlined asserts of TextWriterBase.h, strlen, then the length version */
#pragma push
extern const char lbl_802684B0[]; /* "NW4R:Pointer Error\nstr(=%p) is not valid pointer." */
extern const char lbl_802684E4[]; /* "TextWriterBase.h" */
extern const char lbl_802684F8[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_8026852C[]; /* "TextWriterBase.h" */
u32 strlen(const char *str);
f32 nw4r_ut_TextWriterBase_CalcStringWidth(void *self, const char *str, s32 length);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

/* true for addresses in cached or uncached MEM1, MEM2 or the locked cache */
#define IS_VALID_POINTER(p)                    \
    (((u32) (p) & 0xFF000000) == 0x80000000 || \
     ((u32) (p) & 0xFF800000) == 0x81000000 || \
     ((u32) (p) & 0xF8000000) == 0x90000000 || \
     ((u32) (p) & 0xFF000000) == 0xC0000000 || \
     ((u32) (p) & 0xFF800000) == 0xC1000000 || \
     ((u32) (p) & 0xF8000000) == 0xD0000000 || \
     ((u32) (p) & 0xFFFFC000) == 0xE0000000)

#pragma dont_inline off
#pragma inline_depth(8)
static inline s32 IsValidPointer(const void *p) {
    return IS_VALID_POINTER(p);
}

/* nw4r::ut::TextWriterBase::CalcStringWidth(const char *) */
f32 TextWriter_CalcStringWidth(void *self, const char *str) {
    if (!IsValidPointer(self)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_8026852C, 212, lbl_802684F8, self);
    }
    if (!IsValidPointer(str)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802684E4, 213, lbl_802684B0, str);
    }
    return nw4r_ut_TextWriterBase_CalcStringWidth(self, str, strlen(str));
}
#pragma pop

/* 80075D04 size 0x58 likely: writes position, scale and colour of a base or ruby line | live: ran only where expected */
/* Fills in one entry of the text line list, or of the ruby line list (small reading aid above the text) when
 * isRuby is set. The ruby list does not store the font. */
void FontMgr_SetLine(FontLines *self, s32 isRuby, s32 lineNo, s32 color, s32 charCount, s32 fontKind, f32 x, f32 y, f32 z, f32 w) {
    if (isRuby == 0) {
        self->lines[lineNo].x = x;
        self->lines[lineNo].y = y;
        self->lines[lineNo].z = z;
        self->lines[lineNo].unkC = w;
        self->lines[lineNo].color = color;
        self->lines[lineNo].charCount = charCount;
        self->lines[lineNo].fontKind = fontKind;
    } else {
        self->rubyLines[lineNo].x = x;
        self->rubyLines[lineNo].y = y;
        self->rubyLines[lineNo].z = z;
        self->rubyLines[lineNo].unkC = w;
        self->rubyLines[lineNo].color = color;
        self->rubyLines[lineNo].charCount = charCount;
    }
}

/* 80075D5C size 0x60 proven: counts characters, a two byte character counts once */
/* Counts the letters in a text of at most byteCount bytes. */
s32 FontMgr_CountChars(FontLines *self, u8 *text, s32 byteCount) {
    s32 charCount = 0;
    s32 i;

    for (i = 0; i < byteCount; i++, text++) {
        /* First byte of a two-byte Shift-JIS letter: counts as one. */
        if ((*text >= 0x81 && *text <= 0x9F) || (*text >= 0xE0 && *text <= 0xEF)) {
            charCount++;
            i++;
            text++;
        } else if (*text == 0) {
            break;
        } else {
            charCount++;
        }
    }
    return charCount;
}

/* 80075DBC size 0x60 proven: counts bytes, a two byte character counts twice */
/* Counts the bytes of a text until its end, at most about byteCount. A two-byte letter is never cut in half, so
 * the result can be one more than byteCount. */
s32 FontMgr_CountBytes(FontLines *self, u8 *text, s32 byteCount) {
    s32 length = 0;
    s32 i;

    for (i = 0; i < byteCount; i++, text++) {
        /* First byte of a two-byte Shift-JIS letter. */
        if ((*text >= 0x81 && *text <= 0x9F) || (*text >= 0xE0 && *text <= 0xEF)) {
            length += 2;
            i++;
            text++;
        } else if (*text == 0) {
            break;
        } else {
            length++;
        }
    }
    return length;
}

/* 80075E1C size 0x174 likely: moves a character that may not end a line to the next line | live: ran only where expected */
/* first byte of a two byte Shift JIS character */
#define IS_SJIS_LEAD(c) (((c) >= 0x81 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xEF))
void *memset(void *dst, s32 value, u32 size);
char *strncpy(char *dst, const char *src, u32 count);
char *strncat(char *dst, const char *src, u32 count);
s32 FontMgr_CheckLineBreakRule(FontLines *self, const u8 *chr, s32 size);

/* moves the last character of a line to the next line when it may not end a line; returns 1 if it did */
s32 FontMgr_MoveTrailingChar(FontLines *self, u8 *start, s32 count) {
    char chr[3];
    s32 isWideChar = 0;
    s32 moved = 0;
    s32 length = 0;
    s32 i;
    u8 *text = start;

    for (i = 0; i < count; i++, text++) {
        if (IS_SJIS_LEAD(*text)) {
            isWideChar = 1;
            i++;
            text++;
            length += 2;
        } else {
            if (*text == 0) {
                break;
            }
            isWideChar = 0;
            length++;
        }
    }
    memset(chr, 0, 3);
    if (isWideChar) {
        strncpy(chr, &((char *) start)[length - 2], 2);
        if (FontMgr_CheckLineBreakRule(self, (u8 *) chr, 2) == 1) {
            start[length - 2] = 0;
            start[length - 1] = 0;
            strncat(self->lines[self->lineCount + 1].text, chr, 2);
            moved = 1;
        }
    } else {
        strncpy(chr, &((char *) start)[length - 1], 1);
        if (FontMgr_CheckLineBreakRule(self, (u8 *) chr, 1) == 1) {
            start[length - 1] = 0;
            strncat(self->lines[self->lineCount + 1].text, chr, 1);
            moved = 1;
        }
    }
    return moved;
}

/* 80075F90 size 0x28C proven: Shift-JIS tables: 0 may not start a line, 1 may not end a line, -1 free */
/* first byte of a two byte Shift JIS character */
#define IS_SJIS_LEAD(c) (((c) >= 0x81 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xEF))

/* line break rule of a Shift JIS character: 0 may not start a line, 1 may not end a line (opening bracket), -1 none */
s32 FontMgr_CheckLineBreakRule(FontLines *self, const u8 *chr, s32 size) {
    u8 lead = chr[0];

    if (size >= 2) {
        u8 trail = chr[1];

        if (IS_SJIS_LEAD(lead)) {
            if (lead == 0x81) {
                /* punctuation, 0x41 is listed twice */
                if (trail == 0x41 || trail == 0x42 || trail == 0x48 || trail == 0x49 || trail == 0x52 || trail == 0x53 || trail == 0x58 || trail == 0x5B || trail == 0x70 || trail == 0x41 || trail == 0x6C || trail == 0x72 || trail == 0x74 || trail == 0x76 || trail == 0x78 || trail == 0x66 || trail == 0x68 || trail == 0xE2) {
                    return 0;
                }
                if (trail == 0xE1 || trail == 0x6F || trail == 0x6B || trail == 0x71 || trail == 0x73 || trail == 0x75 || trail == 0x77 || trail == 0x79 || trail == 0x80 || trail == 0x65 || trail == 0x67) {
                    return 1;
                }
            } else if (lead == 0x82) {
                /* small hiragana */
                if (trail == 0x9F || trail == 0xA1 || trail == 0xA3 || trail == 0xA5 || trail == 0xA7 || trail == 0xC1 || trail == 0xE1 || trail == 0xE3 || trail == 0xE5 || trail == 0xEC) {
                    return 0;
                }
            } else if (lead == 0x83) {
                /* small katakana */
                if (trail == 0x40 || trail == 0x42 || trail == 0x44 || trail == 0x46 || trail == 0x48 || trail == 0x62 || trail == 0x83 || trail == 0x85 || trail == 0x87 || trail == 0x8E || trail == 0x95 || trail == 0x96) {
                    return 0;
                }
            } else if (lead == 0x84) {
                if (trail == 0x9F) {
                    return 0;
                }
            } else if (lead == 0x87) {
                if (trail == 0x81) {
                    return 0;
                }
            }
        }
    } else {
        if (lead == ' ' || lead == ',' || lead == ')' || lead == ']' || lead == '!' || lead == '?' || lead == '.') {
            return 0;
        }
        if (lead == '(' || lead == '[') {
            return 1;
        }
    }
    return -1;
}
