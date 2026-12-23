/* game/race1/race_race_ai_ctrl_part4.c  0x8005AE88-0x8005AEB8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CRaceAICtrl_SetAutoDrive(CRaceAICtrl *self, s32 enable);
void CRaceAICtrl_SetTemporary(CRaceAICtrl *self, s32 enable);

/* 8005AE88 size 0x18 tested: writes byte +0x20 and forgets the course segment; called by the racer auto drive switch | live: after the goal +0x20 is 1 for all; off: 0 for those that finish afterwards */
/* Switches the automatic driver on or off. It is used after the goal and in replays. The place on the course is
 * searched for again. */
void CRaceAICtrl_SetAutoDrive(CRaceAICtrl *self, s32 enable) {
    self->autoDrive = enable;
    if (enable) {
        self->segment = -1;
    }
}

/* 8005AEA0 size 0x18 tested: writes byte +0x21 and forgets the course segment; called when a human racer gets AI for a short time | live: human summons: +0x21 0,1,0; off: stays 0 */
/* Lets the computer drive for a human for a short time, for example during a summon. The place on the course is
 * searched for again. */
void CRaceAICtrl_SetTemporary(CRaceAICtrl *self, s32 enable) {
    self->temporary = enable;
    if (enable) {
        self->segment = -1;
    }
}
