extern void *g_graphics;
typedef struct MenuHelpScroll {
    u8 unk0[0xBD];
    u8 scrolling;  /* 0xBD */
    u8 unkBE[2];
    f32 textX;     /* 0xC0 */
    f32 textRight; /* 0xC4 */
    s32 waitCount; /* 0xC8 */
} MenuHelpScroll;

/* Moves the help line when it is too long for the screen. It rests for 60 frames, then runs to the left and
 * comes back in from the right edge. */
void MenuBaseView_Update(MenuHelpScroll *self) {
    /* The right end of the text lies outside the screen. */
    if (self->textRight >= M2C_FIELD(g_graphics, u16 *, 0x1A)) {
        if (self->waitCount >= 60) {
            self->scrolling = 1;
        } else {
            self->waitCount++;
        }
    }
    if (self->scrolling != 0) {
        /* Two pixels to the left in every frame. */
        self->textX -= 2.0f;
        /* All of it has left the screen, so it starts again at the right edge. */
        if (self->textRight <= 0.0f) {
            self->waitCount = 0;
            self->textX = 640.0f;
        }
    }
}
