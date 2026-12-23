/* game/menu/race_race_hud_map__800E3674.c: CRaceMapHud_Draw. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E3674 size 0x1FC tested: draws map model and player icons | live: off: map, dot and lap display disappear */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct RaceMapHud {
    /* 0x000 */ u8 unk0[0x34];
    /* 0x034 */ void *mapModels[7]; /* chosen by mapType */
    /* 0x050 */ void *numberModels[4][2];
    /* 0x070 */ void *roadModels[4];
    /* 0x080 */ u8 unk80[0x2C];
    /* 0x0AC */ void *numberAnims[4][2];
    /* 0x0CC */ s32 loaded;
    /* 0x0D0 */ s32 visible;
    /* 0x0D4 */ s32 mapType;
    /* 0x0D8 */ u8 unkD8[8];
    /* 0x0E0 */ VEC3 markerOffset;
    /* 0x0EC */ s32 characters[4];
    /* 0x0FC */ s32 playerNo;
    /* 0x100 */ void *markerModels[8];
    /* 0x120 */ VEC3 markerPos[8];
    /* 0x180 */ VEC3 pos;
    /* 0x18C */ VEC3 numberPos[4][2];
    /* 0x1EC */ VEC3 roadPos[4];
    /* 0x21C */ u8 unk21C[0x30];
    /* 0x24C */ VEC3 scale;
} RaceMapHud;

extern "C" {
extern void *g_sceneManager;

void *SceneManager_GetLayer(void *self, s32 layer);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);

/* Draws the course map of the race HUD: the map model, the lap display of each player and the icons of the
 * racers. */
void CRaceMapHud_Draw(RaceMapHud *self) {
    void *layer;

    /* only when loaded and switched on */
    if (!self->loaded) {
        return;
    }
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    if (!self->visible) {
        return;
    }
    Mtx34 mtx;

    /* the map of this course */
    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->mapModels[self->mapType], layer, &mtx, NULL);
    /* playerNo is really the number of laps, and characters[i] the current lap of player i; negative = not shown */
    if (self->playerNo >= 0) {
        for (s32 i = 0; i < 4; i++) {
            if (self->characters[i] >= 0) {
                Mtx34_SetTrans(&mtx, &self->roadPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->roadModels[i], layer, &mtx, NULL);
                /* number 0 = number of laps, number 1 = current lap */
                for (s32 j = 0; j < 2; j++) {
                    Mtx34_SetTrans(&mtx, &self->numberPos[i][j]);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->numberModels[i][j], layer, &mtx, NULL);
                }
            }
        }
    }
    /* icons of up to eight racers */
    for (s32 i = 0; i < 8; i++) {
        if (self->markerModels[i] != NULL) {
            VEC3 pos = self->pos + self->markerOffset + self->markerPos[i];

            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->markerModels[i], layer, &mtx, NULL);
        }
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
