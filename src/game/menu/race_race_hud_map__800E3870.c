/* game/menu/race_race_hud_map__800E3870.c: CRaceMapHud_SetRacerIcon. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3870 size 0x124 tested: live test: Repeated live: values 1, 2 and 4 change the colour of the racer's dot on the map. By code 0-3 are the player icons and 4 takes the next free computer icon. | was CRaceMapHud_SetIconSlot */
#include "wb/menu.h"

typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CRaceMapHud {
    /* 0x000 */ void *roadData[4];
    /* 0x010 */ void *numberData[4][2];
    /* 0x030 */ void *res;
    /* 0x034 */ void *mapModels[7];
    /* 0x050 */ void *numberModels[4][2];
    /* 0x070 */ void *roadModels[4];
    /* 0x080 */ void *iconModels[11];  /* 0 to 3 one per racer, 4 to 10 free ones */
    /* 0x0AC */ Anm *numberAnims[4][2];
    /* 0x0CC */ s32 visible;
    /* 0x0D0 */ s32 ready;
    /* 0x0D4 */ s32 mapIndex;
    /* 0x0D8 */ s32 rotation;  /* quarter turns */
    /* 0x0DC */ f32 mapScale;
    /* 0x0E0 */ Vec3f mapOffset;
    /* 0x0EC */ s32 roads[5];
    /* 0x100 */ void *icons[8];
    /* 0x120 */ Vec3f iconPos[8];
    /* 0x180 */ Vec3f pos;
    /* 0x18C */ Vec3f numberPos[4][2];
    /* 0x1EC */ Vec3f roadPos[4];
    /* 0x21C */ u8 unk21C[0x30];
    /* 0x24C */ Vec3f scale;
} CRaceMapHud;
/* Chooses the map icon of a racer. kind 0 to 3 are the fixed icons (probably the players); kind 4 takes the
 * first of the other seven icons that no racer uses yet. */
void CRaceMapHud_SetRacerIcon(CRaceMapHud *self, s32 slot, s32 kind) {
    s32 i;
    s32 j;

    switch (kind) {
        case 0:
        case 1:
        case 2:
        case 3:
            self->icons[slot] = self->iconModels[kind];
            break;
        case 4:
            self->icons[slot] = NULL;
            /* look for a free icon */
            for (i = 4; i < 11; i++) {
                s32 used = 0;

                for (j = 0; j < 8; j++) {
                    if (self->icons[j] == self->iconModels[i]) {
                        used = 1;
                        break;
                    }
                }
                if (!used) {
                    self->icons[slot] = self->iconModels[i];
                    break;
                }
            }
            break;
    }
}
