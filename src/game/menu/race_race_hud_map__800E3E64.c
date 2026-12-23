/* game/menu/race_race_hud_map__800E3E64.c: CRaceMapHud_SetLap. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3E64 size 0xC0 tested: live test: Repeated live: 1/3 becomes 2/3 and 3/3. The callers pass the lap. 800E3D98 (CRaceMapHud_SetPlayerNo) sets the number after the slash (5 gave x/5) and receives lapCount, so it should be CRac */
#include "wb/menu.h"

typedef struct RaceMapHud {
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ void *models[4][2]; /* player, lap */
    /* 0x70 */ u8 unk70[0x3C];
    /* 0xAC */ void *anims[4][2];
    /* 0xCC */ u8 unkCC[0x20];
    /* 0xEC */ s32 characters[4];
    /* 0xFC */ s32 maxCharacter;
} RaceMapHud;

void Anm_SetFrame(void *anim, f32 frame);
void *Anm_GetObj(void *anim);
void Model_SetAnim(void *model, void *animObj);

/* Sets the current lap on the lap display of one player. It is never higher than the number of laps and at most
 * 9. The fields characters and maxCharacter hold the lap and the number of laps. */
void CRaceMapHud_SetLap(RaceMapHud *self, s32 player, s32 lap) {
    if (self->models[player][1] != NULL) {
        if (lap > self->maxCharacter) {
            lap = self->maxCharacter;
        }
        /* only when the lap has changed */
        if (lap != self->characters[player]) {
            self->characters[player] = lap;
            if (lap >= 0) {
                if (lap > 9) {
                    self->characters[player] = 9;
                }
                Anm_SetFrame(self->anims[player][1], self->characters[player]);
                Model_SetAnim(self->models[player][1], Anm_GetObj(self->anims[player][1]));
            }
        }
    }
}
