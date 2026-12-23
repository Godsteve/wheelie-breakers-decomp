void SceneLayer_RebuildList(SceneLayer *layer);
void SceneLayer_Calc(SceneLayer *layer);
void UpdateFrame__Q34nw4r3g3d7ScnRootFv(void *scnRoot);

/* Calculates the late layers (20 and 24 to 27) and moves their scene roots on. The main loop does this only
 * when the game is not paused. */
void SceneManager_CalcLate(SceneManager *self) {
    s32 i;

    SceneLayer_RebuildList(&self->layers[20]);
    SceneLayer_Calc(&self->layers[20]);
    for (i = 24; i <= 27; i++) {
        SceneLayer_RebuildList(&self->layers[i]);
        SceneLayer_Calc(&self->layers[i]);
    }
    if (self->calcEnabled) {
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[5]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[7]);
    }
}
