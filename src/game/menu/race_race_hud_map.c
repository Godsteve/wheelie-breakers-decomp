/* game/menu/race_race_hud_map.c  0x800E2584-0x800E2800. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CRaceMapHud_ctor(void *arg0);

/* 800E2584 size 0xD0 tested: clears members of course map HUD part | live: one call from RaceHud_Init per race load; the object is the one that Create, Update, Draw and the dtor get later */
s32 CRaceMapHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    return (s32) arg0;
}

/* 800E2654 size 0x1AC tested: deletes 7 map models and icons | live: one call from RaceHud_dtor when the race is left with Exit, on the object that Update and Draw got each frame, with delete flag 1; never at any other time */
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
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);
void G3dResource_dtor(void *self, s32 flag);

/* Destructor of the course map of the race HUD: frees the map models, the lap displays of four players, the
 * racer icons, the animations and the archive. flag > 0 also frees the object itself. */
CRaceMapHud *CRaceMapHud_dtor(CRaceMapHud *self, s16 flag) {
    s32 i4;
    s32 i;
    s32 j6;
    s32 i5;
    s32 j;
    s32 j3;
    s32 i2;
    s32 i1;

    if (self != NULL) {
        /* one map model for each of the seven courses */
        for (i1 = 0; i1 < 7; i1++) {
            if (self->mapModels[i1] != NULL) {
                Model_dtor(self->mapModels[i1], 1);
                self->mapModels[i1] = NULL;
            }
        }
        /* for each player: two number models with their data and one more model ("road" in the names, drawn behind the numbers) */
        for (i2 = 0; i2 < 4; i2++) {
            for (j3 = 0; j3 < 2; j3++) {
                if (self->numberModels[i2][j3] != NULL) {
                    Model_dtor(self->numberModels[i2][j3], 1);
                    self->numberModels[i2][j3] = NULL;
                }
                if (self->numberData[i2][j3] != NULL) {
                    operator_delete_array(self->numberData[i2][j3]);
                    self->numberData[i2][j3] = NULL;
                }
            }
            if (self->roadData[i2] != NULL) {
                operator_delete_array(self->roadData[i2]);
                self->roadData[i2] = NULL;
            }
            if (self->roadModels[i2] != NULL) {
                Model_dtor(self->roadModels[i2], 1);
                self->roadModels[i2] = NULL;
            }
        }
        /* racer icons */
        for (i4 = 0; i4 < 11; i4++) {
            if (self->iconModels[i4] != NULL) {
                Model_dtor(self->iconModels[i4], 1);
                self->iconModels[i4] = NULL;
            }
        }
        /* animations of the numbers */
        for (i5 = 0; i5 < 4; i5++) {
            for (j6 = 0; j6 < 2; j6++) {
                if (self->numberAnims[i5][j6] != NULL) {
                    Anm_dtor(self->numberAnims[i5][j6], 1);
                    self->numberAnims[i5][j6] = NULL;
                }
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
