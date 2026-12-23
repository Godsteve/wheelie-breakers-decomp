void GXSetCopyClear(ColorRGBA color, u32 depth);

/* Sets the colour the screen is cleared with and notes that it was changed. */
void CLwGraphics_SetClearColor(CLwGraphics *self, u8 r, u8 g, u8 b) {
    self->clearColor.r = r;
    self->clearColor.g = g;
    self->clearColor.b = b;
    GXSetCopyClear(self->clearColor, 0xFFFFFF);
    self->clearChanged = 1;
}
