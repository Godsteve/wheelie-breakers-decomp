void Model_SetAnim(void *model, void *anmObj);

/* Connects all animations of the set with a model. */
void AnmSet_Attach(AnmSet *self, void *model) {
    if (self->anmObj[0] != NULL) {
        Model_SetAnim(model, self->anmObj[0]);
    }
    if (self->anmObj[1] != NULL) {
        Model_SetAnim(model, self->anmObj[1]);
    }
    if (self->anmObj[2] != NULL) {
        Model_SetAnim(model, self->anmObj[2]);
    }
    if (self->anmObj[3] != NULL) {
        Model_SetAnim(model, self->anmObj[3]);
    }
    if (self->anmObj[4] != NULL) {
        Model_SetAnim(model, self->anmObj[4]);
    }
    if (self->anmObj[5] != NULL) {
        Model_SetAnim(model, self->anmObj[5]);
    }
}
