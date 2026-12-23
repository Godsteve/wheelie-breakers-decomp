/* game/menu/race_racer_status_hud_2p__801048D8.c: RacerStatusHud2P_SetResultLabel. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 801048D8 size 0xD8 tested: live test: Confirmed live with pictures: 0 RETIRE in red, 1 and 2 Finish in blue, -1 nothing. Same name as the wrapper 8008C714. | was RacerStatusHud2P_SetUnk1290 */
#include "wb/menu.h"

void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

typedef struct RacerStatusHud2P {
    u8 unk0[0x44C];
    void *models44C[2];
    u8 unk454[0x1D8];
    void *anims62C[4];      /* two per racer */
    u8 unk63C[0xC54];
    s32 value1290[2];
} RacerStatusHud2P;

/* Sets the result label of a racer: -1 nothing, 0 RETIRE, 1 and 2 Finish. The value picks the frame of both
 * label animations. */
void RacerStatusHud2P_SetResultLabel(RacerStatusHud2P *self, s32 racer, s32 value) {
    if (value != -1) {
        Anm_SetFrame(self->anims62C[racer * 2], (f32)value);
        Model_SetAnim(self->models44C[racer], Anm_GetObj(self->anims62C[racer * 2]));
        Anm_SetFrame(self->anims62C[racer * 2 + 1], (f32)value);
        Model_SetAnim(self->models44C[racer], Anm_GetObj(self->anims62C[racer * 2 + 1]));
    }
    self->value1290[racer] = value;
}
