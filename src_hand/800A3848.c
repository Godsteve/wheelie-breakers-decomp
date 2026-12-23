extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);
void ScriptTextLine_Draw(ScriptTextLine *line);
void Mtx34_dtor(void *mtx, s32 flag);

/* Draws the message window, and its text lines once it is fully open. */
void CScriptTextWindow_Draw(CScriptTextWindow *self) {
    f32 mtx[3][4];
    void *layer;
    s32 i;

    if (self->base.visible != 0) {
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34_ctor(mtx);
        Mtx34_SetTrans(mtx, &self->base.pos);
        Model_DrawMtx(self->base.model, layer, mtx, NULL);
        if (self->opened != 0) {
            for (i = 0; i < self->lineCount; i++) {
                ScriptTextLine_Draw(&self->lines[i]);
            }
        }
        Mtx34_dtor(mtx, -1);
    }
}
