#pragma use_lmw_stmw off
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);
void Anm_SetRate(Anm *anm, f32 rate);
void Anm_SetFrame(Anm *anm, f32 frame);

/* Starts one phase of the life point display: 0 opening, 1 counting, 2 ending, 3 shown at once without
 * movement. self->state gets the number plus 1. */
void RaceLifeHud_SetState(RaceLifeHud *self, s32 state) {
    s32 i;
    s32 index;

    switch (state) {
    case 0:
        /* Opening: start the background animations; the counting animation 3 stands still. */
        self->state = 1;
        if (self->anm34[0] != NULL) {
            Anm_Restart(self->anm34[0]);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[0]));
        }
        Anm_Restart(self->anm34[1]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[1]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 1;
            index = i * 7;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
            /* i * 7 + (3 + i): each digit has its own version, animations 3 to 6. */
            index = i * 8 + 3;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    case 1:
        /* Counting: animation 3 now runs. */
        self->state = 2;
        if (self->anm34[2] != NULL) {
            Anm_Restart(self->anm34[2]);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[2]));
        }
        Anm_Restart(self->anm34[3]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        self->digitState[0] = 2;
        self->digitState[1] = 2;
        self->digitState[2] = 2;
        self->digitState[3] = 2;
        break;
    case 2:
        /* Ending. */
        self->state = 3;
        Anm_Restart(self->anm34[4]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[4]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 3;
            /* Animation 1 of each digit. */
            index = i * 7 + 1;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    case 3:
        /* Shown at once: every opening animation jumps to its last frame. */
        self->state = 4;
        if (self->anm34[0] != NULL) {
            Anm_SetFrame(self->anm34[0], self->anm34[0]->maxFrame - 1);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[0]));
        }
        Anm_SetFrame(self->anm34[1], self->anm34[1]->maxFrame - 1);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[1]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 4;
            index = i * 7;
            if (self->digitAnm[0][index] != NULL) {
                Anm_SetFrame(self->digitAnm[0][index], self->digitAnm[0][index]->maxFrame - 1);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
            index = i * 8 + 3;
            if (self->digitAnm[0][index] != NULL) {
                Anm_SetFrame(self->digitAnm[0][index], self->digitAnm[0][index]->maxFrame - 1);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    }
}
