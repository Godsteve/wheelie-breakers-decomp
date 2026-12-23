/* game/menu/race_race_hud_map__800E3C74.c: CRaceMapHud_SetIconPos. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3C74 size 0x124 proven: world x,z to map position with rotation 0..3 and scale */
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
/* Changes a position on the course into the position of the racer's icon on the map: scaled, and turned by 0 to
 * 3 quarter turns. The height (y) is not used. */
void CRaceMapHud_SetIconPos(CRaceMapHud *self, s32 slot, const Vec3f *pos) {
    f32 z = pos->z;
    f32 x = pos->x;

    switch (self->rotation) {
        /* not turned */
        case 0:
            self->iconPos[slot].x = self->scale.x * (self->mapScale * (10.0f * x));
            self->iconPos[slot].z = self->mapScale * (10.0f * z);
            break;
        /* a quarter turn: x and z change places */
        case 1:
            self->iconPos[slot].x = self->scale.x * (self->mapScale * (10.0f * z));
            self->iconPos[slot].z = self->mapScale * (10.0f * -x);
            break;
        /* half a turn */
        case 2:
            self->iconPos[slot].x = self->scale.x * (self->mapScale * (10.0f * -x));
            self->iconPos[slot].z = self->mapScale * (10.0f * -z);
            break;
        /* a quarter turn the other way */
        case 3:
            self->iconPos[slot].x = self->scale.x * (self->mapScale * (10.0f * -z));
            self->iconPos[slot].z = self->mapScale * (10.0f * x);
            break;
    }
}
