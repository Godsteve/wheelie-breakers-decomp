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
