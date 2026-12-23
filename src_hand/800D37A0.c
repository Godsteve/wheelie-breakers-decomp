/* Moves the cursor of a scrolling list one line up. At the first visible row the list scrolls instead, and
 * before the first item it jumps to the end. */
void CScrollList_Up(CScrollList *self) {
    if (self->count == 0) {
        return;
    }
    if (self->visible == 0) {
        return;
    }
    if (--self->cursor < 0) {
        /* everything fits on the screen: jump to the last row */
        if (self->count <= self->visible) {
            self->cursor = self->visible - 1;
        } else {
            self->cursor = 0;
        }
        /* above the first item: show the end of the list, cursor on the last row */
        if (--self->top < 0) {
            self->top = self->count - self->visible;
            if (self->top < 0) {
                self->top = 0;
            }
            self->cursor = self->visible - 1;
        }
    }
}
