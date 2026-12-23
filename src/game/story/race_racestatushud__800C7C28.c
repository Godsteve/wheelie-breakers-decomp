/* game/story/race_racestatushud__800C7C28.c: RaceStatusHud_SetMessage. Belongs to game/story/race_racestatushud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C7C28 size 0x9C tested: live test: Live, 0 to 3 show the text lines 'Loss of top speed', 'Loss of control', 'No brakes!' and 'D-Gauge slowed down'. The third argument switches the line on or off. | was RaceStatusHud_SetIcon */
#include "wb/story.h"

void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);

typedef struct StatusHud {
    void *resource;   /* 0x00 */
    void *models[4];  /* 0x04 */
    void *anims[4];   /* 0x14 */
    s32 visible;      /* 0x24 */
    s32 iconState[4]; /* 0x28 */
} StatusHud;

/* Switches a status icon off (state 0) or on (state 1). An icon that is already on keeps running; its animation
 * is not restarted. */
void RaceStatusHud_SetMessage(StatusHud *self, s32 icon, s32 state) {
    switch (state) {
    case 0:
        self->iconState[icon] = 0;
        break;
    case 1:
        if (self->iconState[icon] != 1) {
            Anm_Restart(self->anims[icon]);
            Model_SetAnim(self->models[icon], Anm_GetObj(self->anims[icon]));
        }
        self->iconState[icon] = 1;
        break;
    }
}
