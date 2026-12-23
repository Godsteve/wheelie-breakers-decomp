void SceneLayer_RebuildList(SceneLayer *layer);
void SceneLayer_Calc(SceneLayer *layer);
void UpdateFrame__Q34nw4r3g3d7ScnRootFv(void *scnRoot);

/* Calculates layers 0 to 19 for this frame and moves the animations of their scene roots on. The other layers
 * follow later in SceneManager_CalcLate. */
void SceneManager_CalcMain(SceneManager *self) {
    s32 i;

    for (i = 0; i < 28; i++) {
        if (i >= 20) {
            break;
        }
        SceneLayer_RebuildList(&self->layers[i]);
        SceneLayer_Calc(&self->layers[i]);
    }
    /* Animations stand still while calcEnabled is 0. */
    if (self->calcEnabled) {
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[0]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[3]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[4]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[2]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[1]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[6]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[8]);
    }
}
