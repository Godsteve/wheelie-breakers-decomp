/* Switches the automatic driver on or off. It is used after the goal and in replays. The place on the course is
 * searched for again. */
void CRaceAICtrl_SetAutoDrive(CRaceAICtrl *self, s32 enable) {
    self->autoDrive = enable;
    if (enable) {
        self->segment = -1;
    }
}
