/* Looks for a text pane by name and returns it, or NULL. Only the length of the pane's own name is compared, so
 * a longer search name with the same beginning also fits. */
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name) {
    s32 same;
    CTextPane *pane;
    u32 i;
    s32 j;

    if (name == NULL) {
        return NULL;
    }
    for (i = 0; i < self->count; i++) {

        pane = &self->panes[i];
        same = 0;
        /* count the letters that are the same */
        for (j = 0; j < pane->nameLength; j++) {
            if (pane->name[j] == name[j]) {
                same++;
            }
        }
        if (pane->nameLength == same) {
            return pane;
        }
    }
    return NULL;
}
