extern void *g_sceneManager;

/* Sets the text panes for the labels of the three icons and moves them for a wide screen. Text data suggests
 * that the labels are "Summon Cost", "Attack Cost" and "Type". A NULL pane leaves the old one. */
void CCardDetailPanel_SetLabelPanes(CCardDetailPanel *self, CTextPane *first, CTextPane *second, CTextPane *third) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* middle of the screen */
    centre = (left + right) / 2;
    /* scale the distance to the middle */
    if (first != NULL) {
        first->pos.x = self->scale.x * (first->pos.x - (f32)centre) + (f32)centre;
        self->pane8C = first;
    }
    if (second != NULL) {
        second->pos.x = self->scale.x * (second->pos.x - (f32)centre) + (f32)centre;
        self->pane94 = second;
    }
    if (third != NULL) {
        third->pos.x = self->scale.x * (third->pos.x - (f32)centre) + (f32)centre;
        self->pane9C = third;
    }
}
