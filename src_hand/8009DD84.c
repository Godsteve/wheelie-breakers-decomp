/* Gives the racer effect a new record. Effects and model that belong to the old record are deleted first. */
void RacerEffect_SetInfo(RacerEffect *self, void *info) {
    void *model;
    void *effect;
    s32 i;
    RacerEffect *walk;

    if (self->record != NULL) {
        walk = self;
        i = 0;
        do {
            effect = walk->effect[0];
            if (effect != NULL) {
                Effect_dtor(effect, 1);
                walk->effect[0] = NULL;
            }
            i += 1;
            walk = (RacerEffect *)((u8 *)walk + 4);
        } while (i < 2);
        model = self->model;
        if (model != NULL) {
            Model_dtor(model, 1);
            self->model = NULL;
        }
        self->seHandle = 0;
    }
    self->record = info;
}
