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
