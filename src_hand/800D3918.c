/* Returns the item at the cursor. For an empty list it returns the first value of the item array, or 0 if there
 * is no array. */
s32 CScrollList_GetCursorItem(CScrollList *self) {
    s32 *items;

    if (self->count == 0) {
        items = self->items;
        if (items != NULL) {
            return items[0];
        }
        return 0;
    }
    return ((s32 *)self->items)[self->top + self->cursor];
}
