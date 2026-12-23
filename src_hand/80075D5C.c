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
