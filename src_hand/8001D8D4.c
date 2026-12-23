extern CLwGraphics *g_graphics;
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void ScreenFilter_FillRect(ScreenFilter *filter, ColorRGBA color, f32 left, f32 right, f32 top, f32 bottom);

/* Covers the whole screen with the fade colour when a fade is active. The alpha value of the colour sets how
 * strong it is. */
void SceneManager_DrawFade(SceneManager *self) {
    if (self->fadeEnabled) {
        u16 width = g_graphics->width;
        u16 height = g_graphics->height;
        f32 right = width;
        f32 bottom = height;
        ColorRGBA color;

        /* Draw over the full screen, whatever the last layer used. */
        GXSetViewport(0.0f, 0.0f, right, bottom, 0.0f, 1.0f);
        GXSetScissor(0, 0, width, height);
        color.r = self->fadeR;
        color.g = self->fadeG;
        color.b = self->fadeB;
        color.a = self->fadeA;
        ScreenFilter_FillRect(self->filter, color, 0.0f, right, 0.0f, bottom);
    }
}
