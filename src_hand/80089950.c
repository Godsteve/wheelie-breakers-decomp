void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);

/* shows a number of up to four digits; leading digits that are not used get the blank frame 10 */
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 value) {
    s32 digit;

    if (value < 0) {
        value = 0;
    }
    digit = 0;
    if (value >= 1000) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 10000 / 1000);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 1;
    if (value >= 100) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 1000 / 100);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 2;
    if (value >= 10) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 100 / 10);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 3;
    Anm_SetFrame(self->digitAnm[digit][2], value % 10);
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
}
