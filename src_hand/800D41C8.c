extern void *gFontMgr;
f32 FontMgr_AddText(void *self, f32 x, f32 y, f32 z, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintRightZ(void *self, f32 x, f32 y, f32 z, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, f32 left, f32 y, f32 z, f32 right, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);

/* Prints a text at the position of a text pane, with the font size and alignment that the pane got from the
 * layout. Returns the value of the font function, 0 if nothing was printed. */
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color) {
    f32 result = 0.0f;
    f32 x;
    f32 depth;
    f32 width;
    void *fontMgr;
    s32 fontSize;

    if (text != NULL && self != NULL) {
        fontMgr = gFontMgr;
        fontSize = self->fontSize;
        /* the y value of the layout is the drawing depth */
        depth = (self->pos.y - 20.0f) / 50.0f;
        /* 0 left, 1 right, 2 centred */
        switch (self->align) {
        case 0:
            result = FontMgr_AddText(fontMgr, self->pos.x, self->pos.z, depth, self->scale.x, wrap, color, fontSize, text);
            break;
        case 1:
            result = FontMgr_PrintRightZ(fontMgr, self->pos.x, self->pos.z, depth, self->scale.x, wrap, color, fontSize, text);
            break;
        case 2:
            width = self->scale.x;
            /* centred: the pane position is the middle of the text */
            x = self->pos.x - width / 2.0f;
            result = FontMgr_PrintAlignedZ(fontMgr, x, self->pos.z, depth, x + width, width, wrap, color, fontSize, text);
            break;
        }
    }
    return result;
}
