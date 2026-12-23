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
