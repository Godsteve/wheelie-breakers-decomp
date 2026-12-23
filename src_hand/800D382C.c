/* Returns the next visible item of the list and moves the reading position on, or -1 after the last visible
 * item. The caller sets iter to the top line before the first call. */
s32 CScrollList_NextVisible(CScrollList *self) {
    CScrollList *list = self;
    s32 index = list->iter;

    if (index < 0) {
        return -1;
    }
    /* below the visible part of the list */
    if (index >= (s16)(self->top + self->visible)) {
        return -1;
    }
    if (index >= self->count) {
        return -1;
    }
    {
    s32 *items = self->items;
    s32 item = items[index];
    self->iter = index + 1;
    return item;
    }
}
