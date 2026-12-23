typedef struct DeckViewScroll {
    u8 unk0[0x3334];
    void *scrollAnim;       /* 0x3334 */
} DeckViewScroll;
void Anm_SetFrame(void *anm, f32 frame);

/* Moves the scroll bar of the deck view. The scroll bar is an animation with frames 0 to 99; position is the
 * chosen line and count the number of lines. */
void CDeckView_SetScrollRate(DeckViewScroll *self, s32 position, s32 count) {
    if (position == 0 || count == 0) {
        Anm_SetFrame(self->scrollAnim, 0.0f);
    } else {
        Anm_SetFrame(self->scrollAnim, 99.0f * ((f32)position / (f32)(count - 1)));
    }
}
