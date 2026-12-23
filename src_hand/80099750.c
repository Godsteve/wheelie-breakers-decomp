/* Stops the action: deletes its effects, model and animations and forgets the handles of its sounds (the sounds
 * are not stopped). */
void MonsterAction_Stop(MonsterAction *self) {
    AnmSet *oldAnmSet;
    MonsterAction *effectSlot;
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
        effectSlot = (MonsterAction *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
    oldModel = self->model;
    if (oldModel != NULL) {
        Model_dtor(oldModel, 1);
        self->model = NULL;
    }
    oldAnmSet = self->anmSet;
    if (oldAnmSet != NULL) {
        AnmSet_dtor(oldAnmSet, 1);
        self->anmSet = NULL;
    }
    self->seHandle[0] = 0;
    self->seHandle[1] = 0;
    self->seHandle[2] = 0;
    self->seHandle[3] = 0;
    self->seHandle[4] = 0;
    self->seHandle[5] = 0;
}
