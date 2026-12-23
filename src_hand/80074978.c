f32 FontMgr_AddText(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text);

/* returns the x where the text ends */
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text) {
    return FontMgr_AddText(self, wrap, color, x, y, -0.39f, width, fontKind, text);
}
