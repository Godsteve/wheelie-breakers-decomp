/* Moves the cursor of a scrolling list one line down. At the last visible row the list scrolls instead, and
 * after the last item it starts again at the top. */
void CScrollList_Down(CScrollList *self) {
    if (self->count == 0) {
        return;
    }
    if (self->visible == 0) {
        return;
    }
    /* below the last visible row: scroll */
    if (++self->cursor >= self->visible) {
        self->cursor = self->visible - 1;
        self->top++;
        /* past the last item: back to the first */
        if (self->top + self->cursor >= self->count) {
            self->cursor = 0;
            self->top = 0;
        }
    }
}
