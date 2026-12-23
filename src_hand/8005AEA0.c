/* Lets the computer drive for a human for a short time, for example during a summon. The place on the course is
 * searched for again. */
void CRaceAICtrl_SetTemporary(CRaceAICtrl *self, s32 enable) {
    self->temporary = enable;
    if (enable) {
        self->segment = -1;
    }
}
