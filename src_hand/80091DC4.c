s32 sprintf(char *dst, const char *format, ...);
extern const char lbl_80250FB0[]; /* format strings of this file; "%d%s" is at 0x28 */

/* Writes a number with its unit into one line of the reward list. */
void RaceResultHud_SetRewardValue(RaceResultHud *self, s32 row, s32 value) {
    sprintf(self->rewardText[row], &lbl_80250FB0[0x28], value, self->unitText);
}
