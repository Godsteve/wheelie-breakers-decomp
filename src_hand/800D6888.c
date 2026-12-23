s32 CScrollList_GetCursorIndex(void *list);

/* Returns the number of the recipe at the cursor, counted from the start of the list. */
s16 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self) {
    return CScrollList_GetCursorIndex(self->list);
}
