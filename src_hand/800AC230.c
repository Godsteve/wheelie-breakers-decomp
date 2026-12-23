extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void MenuData_Draw(void *self);
void OptionTopView_Draw(void *view, void *layer, s32 active);
void OptionSoundView_Draw(void *view, void *layer);
void OptionEditView_Draw(void *view, void *layer);
void OptionDestinyDrawView_Draw(void *view, void *layer);
void OptionSummonCameraView_Draw(void *view, void *layer);
void OptionDsLinkView_Draw(void *view, void *layer);

/* Draws the menu frame, the list of option pages and one page. While the list has the focus (page 0), the page
 * under the cursor is shown as a preview. */
void OptionCtrl_Draw(OptionCtrl *self) {
    void *layer;

    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(self->menuBase);
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    OptionTopView_Draw(self->topView, layer, self->topActive);
    if (self->page == 0) {
        /* Pages are counted from 1, the cursor from 0. */
        switch (self->cursor + 1) {
        case 1:
            OptionSoundView_Draw(self->soundView, layer);
            break;
        case 2:
            OptionEditView_Draw(self->editView, layer);
            break;
        case 3:
            OptionDestinyDrawView_Draw(self->destinyView, layer);
            break;
        case 4:
            OptionSummonCameraView_Draw(self->cameraView, layer);
            break;
        case 5:
            OptionDsLinkView_Draw(self->dsLinkView, layer);
            break;
        }
    } else {
        /* A page has been entered: draw that one. */
        switch (self->page) {
        case 1:
            OptionSoundView_Draw(self->soundView, layer);
            break;
        case 2:
            OptionEditView_Draw(self->editView, layer);
            break;
        case 3:
            OptionDestinyDrawView_Draw(self->destinyView, layer);
            break;
        case 4:
            OptionSummonCameraView_Draw(self->cameraView, layer);
            break;
        case 5:
            OptionDsLinkView_Draw(self->dsLinkView, layer);
            break;
        }
    }
}
