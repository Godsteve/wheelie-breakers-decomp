extern void *g_sceneManager;

/* Sets the text pane for the type line of a monster and moves it for a wide screen. NULL leaves the old pane. */
void CCardDetailPanel_SetMonsterTypePane(CCardDetailPanel *self, CTextPane *pane) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* scale the distance to the middle of the screen */
    centre = (left + right) / 2;
    if (pane != NULL) {
        pane->pos.x = self->scale.x * (pane->pos.x - (f32)centre) + (f32)centre;
        self->paneBC = pane;
    }
}
