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
