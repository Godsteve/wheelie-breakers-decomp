/* game/race1/system_font_mgr__80074B0C.c: FontMgr_AddText. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 80074B0C size 0xFCC tested: splits text in lines, line breaks, ruby and colour marks into the two line lists | live: main menu, off: every text disappears, boxes stay */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* the font manager with the fields used here */
typedef struct FontMgrText {
    s32 lineCount; /* 0x0 */
    s32 rubyCount; /* 0x4 */
    FontLine lines[256]; /* 0x8 */
    FontLine rubyLines[256]; /* 0x21C08 */
    u8 visible; /* 0x43808 */
    u8 ready; /* 0x43809 */
    u8 unk4380A[0x16];
    void *rubyWriter; /* 0x43820 nw4r::ut::TextWriterBase */
    u8 unk43824[0x45];
    char text[0x200]; /* 0x43869 the text with the player name filled in */
    char chr[8]; /* 0x43A69 the character being added */
    char tag[0x20]; /* 0x43A71 colour name between { and } */
    u8 unk43A91[0x3];
    u32 color; /* 0x43A94 */
    s32 lineSpacing; /* 0x43A98 */
    u8 unk43A9C[0x2C];
    s32 rubyGap; /* 0x43AC8 distance from a ruby line to its text line */
    f32 lineX; /* 0x43ACC where the next character goes */
} FontMgrText;

/* what the characters read next belong to */
enum TextMode {
    TEXT_NORMAL,
    TEXT_RUBY, /* after ^, ruby centred over the text before it */
    TEXT_RUBY_SPREAD, /* after `, the text is spread to the width of the ruby */
    TEXT_TAG /* after {, a colour name */
};

extern "C" {
extern const char sFontPath[]; /* first of the strings of this file: 0x19 the mark for the player name, 0x29 WHITE, 0x2F BLACK, 0x35 RED, 0x39 GREEN, 0x3F BLUE, 0x44 YELLOW */
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, int value, u32 size);
char *strncat(char *dst, const char *src, u32 count);
char *strncpy(char *dst, const char *src, u32 count);
int strcmp(const char *a, const char *b);
u32 strlen(const char *text);
void *GameData_Get();
u8 *GameData_GetActiveSlot(void *self);
char *String_ReplaceAll(void *self, char *str, const char *from, const char *to);
f32 TextWriter_CalcStringWidth(void *self, const char *str);
f32 FontMgr_CalcStringWidth(FontMgrText *self, const char *str, s32 fontKind);
f32 FontMgr_GetLineHeight(FontMgrText *self, bool wide, s32 fontKind);
s32 FontMgr_MoveTrailingChar(FontMgrText *self, char *start, s32 count);
s32 FontMgr_CheckLineBreakRule(FontMgrText *self, const char *chr, s32 size);
s32 FontMgr_CountChars(FontMgrText *self, char *text, s32 byteCount);
s32 FontMgr_CountBytes(FontMgrText *self, char *text, s32 byteCount);
void FontMgr_SetLine(FontMgrText *self, s32 isRuby, s32 lineNo, s32 color, s32 charCount, s32 fontKind, f32 x, f32 y, f32 z, f32 w);
void FontMgr_SetUnk43A9C(FontMgrText *self, f32 x);
void FontMgr_SetNextLineY(FontMgrText *self, f32 y);

/* first byte of a two byte Shift-JIS character */
#define IS_LEAD_BYTE(c) (((u8)(c) >= 0x81 && (u8)(c) <= 0x9F) || ((u8)(c) >= 0xE0 && (u8)(c) <= 0xEF))
/* digit or letter; such characters stay together at the end of a line */
#define IS_ALNUM(c) (((c) >= 0x30u && (c) <= 0x39u) || ((c) >= 0x41u && (c) <= 0x5Au) || ((c) >= 0x61u && (c) <= 0x7Au))

/* splits the text into lines and pieces of one colour and adds them; returns the x where the last piece ends */
f32 FontMgr_AddText(FontMgrText *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text) {
    if (fontKind != 3) {
        y += self->rubyGap - 5;
    }
    self->color = color;
    if (!self->visible) {
        return 0.0f;
    }
    if (!self->ready) {
        return 0.0f;
    }
    if (self->lineCount >= 256) {
        return 0.0f;
    }
    memcpy(self->text, text, 0x200);
    String_ReplaceAll(self, self->text, sFontPath + 0x19, (char *)GameData_GetActiveSlot(GameData_Get()) + 4);
    memcpy(self->chr, text, 2);
    memset(self->tag, 0, 0x20);

    char *tag;
    s32 length;
    s32 i;
    s32 count;
    s32 mode;
    s32 inWord;
    s32 wide;
    f32 startX;
    s32 wrapped;

    startX = x;
    count = 0;
    mode = TEXT_NORMAL;
    inWord = 0;
    wrapped = 0;
    wide = 1;

    if (self->lineSpacing == 1 && fontKind != 3) {
        wide = 0;
    }
    width += x;
    self->lineX = x;
    length = strlen(self->text);
    tag = self->tag;

    for (i = 0; i < length; i++) {
        u8 c = self->text[i];
        char *p = &self->text[i];

        if (IS_LEAD_BYTE(c)) {
            if (mode == TEXT_RUBY || mode == TEXT_RUBY_SPREAD) {
                strncat(self->rubyLines[self->rubyCount].text, &self->text[i], 2);
            } else if (mode == TEXT_TAG) {
                strncat(self->tag, &self->text[i], 2);
            } else {
                inWord = 0;
                memset(self->chr, 0, 3);
                strncpy(self->chr, &self->text[i], 2);
                if (wrap && self->lineX + FontMgr_CalcStringWidth(self, self->chr, fontKind) > width) {
                    FontMgr_MoveTrailingChar(self, self->lines[self->lineCount].text, 0x200);
                    if (FontMgr_CheckLineBreakRule(self, self->chr, 2) == -1) {
                        FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                        self->lineCount++;
                        x = startX;
                        y += FontMgr_GetLineHeight(self, wide, fontKind);
                        self->lineX = x;
                        mode = TEXT_NORMAL;
                        wrapped = 1;
                    }
                }
                strncat(self->lines[self->lineCount].text, &self->text[i], 2);
                self->lineX += FontMgr_CalcStringWidth(self, self->chr, fontKind);
            }
            i++;
        } else if ((char)c == '\r' || (char)c == '\n') {
            if (p[1] == '\n' || p[1] == '\r') {
                i++;
            }
            count = FontMgr_CountChars(self, self->lines[self->lineCount].text, 0x200);
            if (count != 0) {
                FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                x += FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                self->lineCount++;
            }
            if (wrap) {
                x = startX;
                wrapped = 0;
                y += FontMgr_GetLineHeight(self, wide, fontKind);
                self->lineX = x;
            }
            mode = TEXT_NORMAL;
        } else if ((char)c == '^' || (char)c == '{' || (char)c == '\\' || (char)c == '`') {
            if ((char)c == '^') {
                mode = TEXT_RUBY;
            } else if ((char)c == '{') {
                mode = TEXT_TAG;
                wrapped = 0;
            } else if ((char)c == '\\') {
                mode = TEXT_NORMAL;
                wrapped = 0;
            } else if ((char)c == '`') {
                mode = TEXT_RUBY_SPREAD;
            }
            count = FontMgr_CountChars(self, self->lines[self->lineCount].text, 0x200);
            if (count != 0) {
                if ((*p == '^' || *p == '`') && wrapped) {
                    /* the text of the ruby went to a new line: put it back behind the line before */
                    wrapped = 0;
                    strncat(self->lines[self->lineCount - 1].text, self->lines[self->lineCount].text, FontMgr_CountBytes(self, self->lines[self->lineCount].text, 0x200));
                    memset(self->lines[self->lineCount].text, 0, 0x200);
                    self->lineCount--;
                    count = FontMgr_CountChars(self, self->lines[self->lineCount].text, 0x200);
                    self->lineX -= FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                    if (self->lineX < 0.0f) {
                        self->lineX = startX;
                    }
                }
                FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                x += FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                self->lineCount++;
            }
        } else if ((char)c == '_' || (char)c == '|') {
            count = FontMgr_CountChars(self, self->rubyLines[self->rubyCount].text, 0x200);
            if (count != 0) {
                f32 rubyX = self->lines[self->lineCount - 1].x;
                s32 textWidth = FontMgr_CalcStringWidth(self, self->lines[self->lineCount - 1].text, fontKind);
                s32 rubyWidth = TextWriter_CalcStringWidth(self->rubyWriter, self->rubyLines[self->rubyCount].text);

                if (rubyWidth > textWidth) {
                    if (wrap && rubyX + rubyWidth > width) {
                        self->lineX = startX;
                        wrapped = 0;
                        y += FontMgr_GetLineHeight(self, wide, fontKind);
                        rubyX = startX;
                        self->lines[self->lineCount - 1].y = y;
                        self->lines[self->lineCount - 1].x = rubyX;
                        x = startX + FontMgr_CalcStringWidth(self, self->lines[self->lineCount - 1].text, fontKind);
                        self->lineX += FontMgr_CalcStringWidth(self, self->lines[self->lineCount - 1].text, fontKind);
                    }
                    s32 newX = rubyX + (rubyWidth / 2 - textWidth / 2);

                    if (mode == TEXT_RUBY) {
                        self->lines[self->lineCount - 1].x = newX;
                        x += 2.0f * (newX - rubyX);
                        self->lineX += 2.0f * (newX - rubyX);
                    }
                } else {
                    mode = TEXT_RUBY;
                    rubyX += textWidth / 2 - rubyWidth / 2;
                }
                FontMgr_SetLine(self, 1, self->rubyCount, self->color, count, fontKind, rubyX, y - self->rubyGap, z, 1.0f);
                if (mode == TEXT_RUBY_SPREAD) {
                    /* every character of the text becomes a piece of its own */
                    char chars[0x200];

                    self->lineCount--;
                    s32 charCount = self->lines[self->lineCount].charCount;
                    f32 lineWidth = FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                    f32 gap = (TextWriter_CalcStringWidth(self->rubyWriter, self->rubyLines[self->rubyCount].text) - lineWidth) / (charCount - 1);
                    s32 done = 0;

                    memcpy(chars, self->lines[self->lineCount].text, 0x200);
                    memset(self->lines[self->lineCount].text, 0, 0x200);
                    x = self->rubyLines[self->rubyCount].x;
                    for (s32 j = 0; j < 0x200; j++) {
                        if (IS_LEAD_BYTE(chars[j])) {
                            memcpy(self->lines[self->lineCount].text, &chars[j], 2);
                            j++;
                            done++;
                        } else {
                            memcpy(self->lines[self->lineCount].text, &chars[j], 1);
                            done++;
                        }
                        FontMgr_SetLine(self, 0, self->lineCount, self->color, 1, fontKind, x, y, z, 1.0f);
                        if (done == charCount) {
                            x += FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                            self->lineX = x;
                            self->lineCount++;
                            break;
                        }
                        x += gap + FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                        self->lineCount++;
                        self->lineX = x;
                    }
                }
                self->rubyCount++;
            }
            mode = TEXT_NORMAL;
        } else if ((char)c == '}') {

            if (strlen(tag) != 0) {
                if (strcmp(self->tag, sFontPath + 0x29) == 0) {
                    self->color = 0xFFFFFFFF;
                } else if (strcmp(self->tag, sFontPath + 0x2F) == 0) {
                    self->color = 0x000000FF;
                } else if (strcmp(self->tag, sFontPath + 0x35) == 0) {
                    self->color = 0xFF7FBFFF;
                } else if (strcmp(self->tag, sFontPath + 0x39) == 0) {
                    self->color = 0x7FFFBFFF;
                } else if (strcmp(self->tag, sFontPath + 0x3F) == 0) {
                    self->color = 0x7FBFFFFF;
                } else if (strcmp(self->tag, sFontPath + 0x44) == 0) {
                    self->color = 0xFFFF7FFF;
                }
            }
            memset(self->tag, 0, 0x20);
            mode = TEXT_NORMAL;
        } else if (mode == TEXT_RUBY || mode == TEXT_RUBY_SPREAD) {
            strncat(self->rubyLines[self->rubyCount].text, &self->text[i], 1);
        } else if (mode == TEXT_TAG) {
            strncat(self->tag, &self->text[i], 1);
        } else {
            if (IS_ALNUM(c)) {
                if (!inWord) {
                    FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                    x += FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                    inWord = 1;
                    self->lineCount++;
                }
            } else {
                inWord = 0;
            }
            memset(self->chr, 0, 8);
            strncpy(self->chr, &self->text[i], 1);
            if (wrap && self->lineX + FontMgr_CalcStringWidth(self, self->chr, fontKind) > width) {
                FontMgr_MoveTrailingChar(self, self->lines[self->lineCount].text, 0x200);
                if (FontMgr_CheckLineBreakRule(self, self->chr, 1) == -1) {
                    if (inWord) {
                        x = startX;
                        y += FontMgr_GetLineHeight(self, wide, fontKind);
                        FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                        mode = TEXT_NORMAL;
                        self->lineX = startX + FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
                    } else {
                        FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
                        self->lineCount++;
                        x = startX;
                        y += FontMgr_GetLineHeight(self, wide, fontKind);
                        self->lineX = x;
                        mode = TEXT_NORMAL;
                        wrapped = 1;
                    }
                }
            }
            strncat(self->lines[self->lineCount].text, &self->text[i], 1);
            self->lineX += FontMgr_CalcStringWidth(self, self->chr, fontKind);
        }
    }
    if (mode == TEXT_NORMAL) {
        s32 count = FontMgr_CountChars(self, self->lines[self->lineCount].text, 0x200);

        if (count != 0) {
            FontMgr_SetLine(self, 0, self->lineCount, self->color, count, fontKind, x, y, z, 1.0f);
            x += FontMgr_CalcStringWidth(self, self->lines[self->lineCount].text, fontKind);
            self->lineCount++;
        }
    }
    FontMgr_SetUnk43A9C(self, x);
    FontMgr_SetNextLineY(self, y);
    return x;
}
}
#pragma cplusplus reset
