/* Stops the racer effect: deletes its effects and its model. */
void RacerEffect_Stop(RacerEffect *self) {
    RacerEffect *effectSlot;
    s32 effectNo;
    void *oldEffect;
    void *oldModel;

    effectNo = 0;
    effectSlot = self;
    do {
        oldEffect = effectSlot->effect[0];
        if (oldEffect != NULL) {
            Effect_dtor((s32 *) oldEffect, 1);
            effectSlot->effect[0] = NULL;
        }
        effectNo += 1;
        effectSlot = (RacerEffect *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
    oldModel = self->model;
    if (oldModel != NULL) {
        Model_dtor(oldModel, 1);
        self->model = NULL;
    }
    self->seHandle = 0;
}
