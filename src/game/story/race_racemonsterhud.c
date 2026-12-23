/* game/story/race_racemonsterhud.c  0x800BB1C4-0x800BB454. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

RaceMonsterHud *RaceMonsterHud_ctor(RaceMonsterHud *self);

/* 800BB1C4 size 0xAC tested: slot +34 of the HUD manager 80067968 | live: off: fields stay 4C / memory not freed on leaving the race */
RaceMonsterHud *RaceMonsterHud_ctor(RaceMonsterHud *self) {
    self->plateModel = NULL;
    M2C_FIELD(self, s32 *, 0x34) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 0x38) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, s32 *, 0x3C) = 0;
    M2C_FIELD(self, s32 *, 0xC) = 0;
    M2C_FIELD(self, s32 *, 0x40) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x44) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x48) = 0;
    M2C_FIELD(self, s32 *, 0x18) = 0;
    M2C_FIELD(self, s32 *, 0x4C) = 0;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    M2C_FIELD(self, s32 *, 0x50) = 0;
    M2C_FIELD(self, s32 *, 0x20) = 0;
    M2C_FIELD(self, s32 *, 0x54) = 0;
    M2C_FIELD(self, s32 *, 0x24) = 0;
    self->plateAnims[0] = NULL;
    self->plateAnims[1] = NULL;
    self->plateAnims[2] = NULL;
    self->plateAnims[3] = NULL;
    M2C_FIELD(self, s32 *, 0x68) = 0;
    M2C_FIELD(self, s32 *, 0x6C) = 0;
    M2C_FIELD(self, s32 *, 0x70) = 0;
    M2C_FIELD(self, s32 *, 0x74) = 0;
    M2C_FIELD(self, s32 *, 0x78) = 0;
    M2C_FIELD(self, s32 *, 0x7C) = 0;
    M2C_FIELD(self, s32 *, 0x80) = 0;
    M2C_FIELD(self, s32 *, 0x84) = 0;
    M2C_FIELD(self, s32 *, 0x88) = 0;
    M2C_FIELD(self, s32 *, 0x8C) = 0;
    M2C_FIELD(self, s32 *, 0x90) = 0;
    M2C_FIELD(self, s32 *, 0x94) = 0;
    M2C_FIELD(self, s32 *, 0x98) = 0;
    M2C_FIELD(self, s32 *, 0x9C) = 0;
    M2C_FIELD(self, s32 *, 0xA0) = 0;
    M2C_FIELD(self, s32 *, 0xA4) = 0;
    M2C_FIELD(self, s32 *, 0xA8) = 0;
    return self;
}

/* 800BB270 size 0x1E4 tested: frees models and anims | live: off: fields stay 4C / memory not freed on leaving the race */
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);
void operator_delete_array(void *ptr);

typedef struct MonsterHud {
    void *frameData;            /* 0x000 */
    void *gaugeData;            /* 0x004 */
    void *digitData[2][4];      /* 0x008 */
    void *frameRes;             /* 0x028 */
    void *digitRes;             /* 0x02C */
    void *frameModel;           /* 0x030 */
    void *gaugeModel;           /* 0x034 */
    void *digitModels[2][4];    /* 0x038 */
    void *frameAnims[4];        /* 0x058 */
    void *gaugeAnims[1];        /* 0x068 */
    void *digitAnims[2][8];     /* 0x06C */
    s32 isVisible;              /* 0x0AC */
} MonsterHud;

/* Destructor of the display over a monster (attack, defence and gauge). Frees all models, animations and file
 * buffers it owns; the memory of the object itself is freed only when flag is above 0. */
MonsterHud *RaceMonsterHud_dtor(MonsterHud *self, s32 flag) {
    s32 i;
    s32 j;

    if (self != NULL) {
        /* Frame and gauge. */
        if (self->frameModel != NULL) {
            Model_dtor(self->frameModel, 1);
            self->frameModel = NULL;
        }
        if (self->gaugeModel != NULL) {
            Model_dtor(self->gaugeModel, 1);
            self->gaugeModel = NULL;
        }
        /* The file data the models were made from. */
        if (self->gaugeData != NULL) {
            operator_delete_array(self->gaugeData);
            self->gaugeData = NULL;
        }
        if (self->frameData != NULL) {
            operator_delete_array(self->frameData);
            self->frameData = NULL;
        }
        /* Two numbers with four digits each. */
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                if (self->digitModels[i][j] != NULL) {
                    Model_dtor(self->digitModels[i][j], 1);
                    self->digitModels[i][j] = NULL;
                }
                if (self->digitData[i][j] != NULL) {
                    operator_delete_array(self->digitData[i][j]);
                    self->digitData[i][j] = NULL;
                }
            }
        }
        /* Animations of the frame, the gauge and the digits. */
        for (i = 0; i < 4; i++) {
            if (self->frameAnims[i] != NULL) {
                Anm_dtor(self->frameAnims[i], 1);
                self->frameAnims[i] = NULL;
            }
        }
        for (i = 0; i < 1; i++) {
            if (self->gaugeAnims[i] != NULL) {
                Anm_dtor(self->gaugeAnims[i], 1);
                self->gaugeAnims[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                if (self->digitAnims[i][j] != NULL) {
                    Anm_dtor(self->digitAnims[i][j], 1);
                    self->digitAnims[i][j] = NULL;
                }
            }
        }
        /* The two layout files. */
        if (self->frameRes != NULL) {
            G3dResource_dtor(self->frameRes, 1);
            self->frameRes = NULL;
        }
        if (self->digitRes != NULL) {
            G3dResource_dtor(self->digitRes, 1);
            self->digitRes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
