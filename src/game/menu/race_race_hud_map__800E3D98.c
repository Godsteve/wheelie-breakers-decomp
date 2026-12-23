/* game/menu/race_race_hud_map__800E3D98.c: CRaceMapHud_SetLapCount. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3D98 size 0xCC tested: live test: The caller passes setup->lapCount. Live, a call with 5 changed 1/3 to 1/5. | was CRaceMapHud_SetPlayerNo */
#include "wb/menu.h"

typedef struct RaceMapHud {
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ void *numberModels[4][2];
    /* 0x70 */ u8 unk70[0x3C];
    /* 0xAC */ void *numberAnims[4][2];
    /* 0xCC */ u8 unkCC[0x30];
    /* 0xFC */ s32 playerNo;
} RaceMapHud;

void Anm_SetFrame(void *anim, f32 frame);
void *Anm_GetObj(void *anim);
void Model_SetAnim(void *model, void *animObj);

/* Sets the number of laps on the lap display of all four players. At most 9 is shown; a negative number hides
 * the display. The parameter and the field playerNo hold this number of laps, in spite of their name. */
void CRaceMapHud_SetLapCount(RaceMapHud *self, s32 playerNo) {
    s32 i;

    self->playerNo = playerNo;
    if (playerNo < 0) {
        return;
    }
    if (playerNo > 9) {
        self->playerNo = 9;
    }
    for (i = 0; i < 4; i++) {
        if (self->numberModels[i][0] != NULL) {
            /* the frame of the animation is the digit */
            Anm_SetFrame(self->numberAnims[i][0], self->playerNo);
            Model_SetAnim(self->numberModels[i][0], Anm_GetObj(self->numberAnims[i][0]));
        }
    }
}
