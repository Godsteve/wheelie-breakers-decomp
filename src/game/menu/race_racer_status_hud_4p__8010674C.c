/* game/menu/race_racer_status_hud_4p__8010674C.c: RacerStatusHud4P_Start. Belongs to game/menu/race_racer_status_hud_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010674C size 0xB4 proven: visible flag and frames */
#include "wb/menu.h"

typedef struct StatusHud4P {
    void *res;
    void *panelModels[4];
    void *rankModels[4];  /* 0x14 */
    void *frameModel;
    void *panelAnims[4];
    void *rankAnims[4];   /* 0x38 */
    s32 visible[4];       /* 0x48 */
    s32 panelOn[4];       /* 0x58 */
    s32 racerCount;       /* 0x68 */
} StatusHud4P;

void *Anm_GetObj(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);

/* Puts the race status display for three or four views in its start state: all panels are allowed but off, and
 * each racer starts with his own number as rank. */
void RacerStatusHud4P_Start(StatusHud4P *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->visible[i] = 1;
        self->panelOn[i] = 0;
        /* only for views that are in use */
        if (i >= 0 && i < self->racerCount) {
            Anm_SetFrame(self->rankAnims[i], i);
            Model_SetAnim(self->rankModels[i], Anm_GetObj(self->rankAnims[i]));
        }
    }
}
