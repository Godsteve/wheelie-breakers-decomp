/* game/menu/race_race_hud_map__800E34B0.c: CRaceMapHud_Reset. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E34B0 size 0x198 likely: icon values -1, icon heights, calls SetCourse | live: ran only where expected */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
#define Vec3f VEC3
extern "C" {
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void *Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void *Model_dtor(void *self, s32 flag);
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
void CRaceMapHud_SetCourse(CRaceMapHud *self, s32 course);

/* the constructor stands before this function in the original file; without a function in front of it the compiler
   numbers the registers of the unrolled loop below differently */
CRaceMapHud *CRaceMapHud_ctor(CRaceMapHud *self);
CRaceMapHud *CRaceMapHud_ctor(CRaceMapHud *self) {
    s32 i, j;

    for (i = 0; i < 7; i++) {
        self->mapModels[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            self->numberModels[i][j] = NULL;
            self->numberData[i][j] = NULL;
        }
        self->roadModels[i] = NULL;
        self->roadData[i] = NULL;
    }
    for (i = 0; i < 11; i++) {
        self->iconModels[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            self->numberAnims[i][j] = 0;
        }
    }
    return self;
}

/* Resets the course map: all five lap values to -1 (not shown), no racer icons, and the map of course 0. */
void CRaceMapHud_Reset(CRaceMapHud *self) {
    s32 i;

    for (i = 0; i < 5; i++) {
        self->roads[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        self->icons[i] = NULL;
        self->iconPos[i].x = self->iconPos[i].z = 0.0f;
        /* each icon gets its own drawing depth, so they do not flicker when they overlap */
        self->iconPos[i].y = 0.08f - i * 0.01f;
    }
    CRaceMapHud_SetCourse(self, 0);
}
}
#pragma cplusplus reset
