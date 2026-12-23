/* game/menu/race_racer_status_hud_2p__801036B4.c: RacerStatusHud2P_Update. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 801036B4 size 0x3A8 proven: steps icon anims of both players */
#include "wb/menu.h"

typedef struct Anm Anm;
void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void *Anm_GetObj(Anm *anm);
s32 Anm_IsEnd(Anm *anm);
void Model_SetAnim(void *model, void *obj);
void AnmBlend_Clear(void *blend);
s32 AnmBlend_Add(void *blend, void *obj);
void *AnmBlend_GetObj(void *blend);

/* every array has one entry per player */
typedef struct RacerStatusHud2P {
    u8 unk0[0x26C];
    void *faceModels[8];        /* 0x26C */
    u8 unk28C[0x20];
    void *lifeModels[8][4];     /* 0x2AC one per digit */
    u8 unk32C[0x120];
    void *models44C[8];
    Anm *faceAnms[8][10];       /* 0x46C the first ones are the moods, 6 is the picture */
    Anm *lifeAnms[8][4];        /* 0x5AC */
    Anm *anms62C[8][2];
    void *faceBlends[8];        /* 0x66C */
    void *models68C[8];         /* 0x68C status icons, two rows */
    void *models6AC[8];
    void *models6CC[8];
    void *models6EC[8];
    void *models70C[8];
    void *models72C[8];
    void *models74C[8];
    void *models76C[8];
    void *models78C[8];
    void *models7AC[8];
    void *models7CC[8];
    void *models7EC[8];
    void *models80C[8];
    void *models82C[8];
    void *cardModelsA[8][3];    /* 0x84C */
    void *cardModelsB[8][6];    /* 0x8AC */
    void *models96C[8];
    Anm *anms98C[8][4];         /* 0x98C in all of these [0] is the basic animation */
    Anm *anmsA0C[8][4];
    Anm *anmsA8C[8][4];
    Anm *anmsB0C[8][4];
    Anm *anmsB8C[8][6];         /* two sets of three */
    Anm *anmsC4C[8][3];
    Anm *anmsCAC[8][2];
    Anm *anmsCEC[8][2];
    Anm *anmsD2C[8][2];
    Anm *anmsD6C[8][2];
    Anm *anmsDAC[8][2];
    Anm *anmsDEC[8][2];
    Anm *anmsE2C[8][2];
    Anm *anmsE6C[8][2];
    Anm *cardAnmsA[8][3][2];    /* 0xEAC */
    Anm *cardAnmsB[8][6][2];    /* 0xF6C */
    Anm *anms10EC[8][5];
    s32 isActive;               /* 0x118C */
    s32 visible[8];             /* 0x1190 */
    s32 racer[8];               /* 0x11B0 */
    s32 faceBase[8];            /* 0x11D0 first picture of the character */
    s32 mood[8];                /* 0x11F0 */
    s32 unk1210[8];
    s32 unk1230[8];
    s32 unk1250[8];
    s32 unk1270[8];
    s32 unk1290[8];
    s32 state12B0[8];           /* status icons: 0 hidden, else the running animation */
    s32 state12D0[8];
    s32 state12F0[8];
    s32 state1310[8];
    s32 state1330[8];
    s32 state1350[8];
    s32 state1370[8];
    s32 state1390[8];
    s32 state13B0[8];
    s32 state13D0[8];
    s32 state13F0[8];
    s32 state1410[8];
    s32 state1430[8];
    s32 state1450[8];
    s32 cardVisibleA[8][3];     /* 0x1470 */
    s32 cardVisibleB[8][6];     /* 0x14D0 */
    s32 state1590[8];
} RacerStatusHud2P;

void RacerStatusHud2P_PlayStatusLight(RacerStatusHud2P *self, s32 row, s32 player, s32 icon);

/* hides or continues the icons whose animation is over */
void RacerStatusHud2P_Update(RacerStatusHud2P *self) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        if (self->visible[i] != 0) {
            if (self->state12B0[i] != 0 && Anm_IsEnd(self->anms98C[i][0])) {
                self->state12B0[i] = 0;
            }
            if (self->state12D0[i] != 0 && Anm_IsEnd(self->anmsA0C[i][0])) {
                self->state12D0[i] = 0;
            }
            if (self->state12F0[i] != 0 && Anm_IsEnd(self->anmsA8C[i][0])) {
                if (self->state12F0[i] == 5) {
                    RacerStatusHud2P_PlayStatusLight(self, 0, i, 5);
                } else if (self->state12F0[i] == 6) {
                    RacerStatusHud2P_PlayStatusLight(self, 0, i, 6);
                } else {
                    RacerStatusHud2P_PlayStatusLight(self, 0, i, 7);
                }
            }
            if (self->state1310[i] != 0 && Anm_IsEnd(self->anmsB0C[i][0])) {
                if (self->state1310[i] == 5) {
                    RacerStatusHud2P_PlayStatusLight(self, 1, i, 5);
                } else if (self->state1310[i] == 6) {
                    RacerStatusHud2P_PlayStatusLight(self, 1, i, 6);
                } else {
                    RacerStatusHud2P_PlayStatusLight(self, 1, i, 7);
                }
            }
            if (self->state1330[i] != 0) {
                if (self->state1330[i] == 8) {
                    if (Anm_IsEnd(self->anmsB8C[i][0])) {
                        self->state1330[i] = 0;
                    }
                } else {
                    if (Anm_IsEnd(self->anmsB8C[i][3])) {
                        self->state1330[i] = 0;
                    }
                }
            }
            if (self->state1350[i] != 0 && Anm_IsEnd(self->anmsC4C[i][0])) {
                self->state1350[i] = 0;
            }
            if (self->state1370[i] != 0 && Anm_IsEnd(self->anmsCAC[i][0])) {
                self->state1370[i] = 0;
            }
            if (self->state1390[i] != 0 && Anm_IsEnd(self->anmsCEC[i][0])) {
                self->state1390[i] = 0;
            }
            if (self->state13B0[i] != 0 && Anm_IsEnd(self->anmsD2C[i][0])) {
                self->state13B0[i] = 0;
            }
            if (self->state13D0[i] != 0 && Anm_IsEnd(self->anmsD6C[i][0])) {
                self->state13D0[i] = 0;
            }
            if (self->state13F0[i] != 0 && Anm_IsEnd(self->anmsDAC[i][0])) {
                self->state13F0[i] = 0;
            }
            if (self->state1410[i] != 0 && Anm_IsEnd(self->anmsDEC[i][0])) {
                self->state1410[i] = 0;
            }
            if (self->state1430[i] != 0 && Anm_IsEnd(self->anmsE2C[i][0])) {
                self->state1430[i] = 0;
            }
            if (self->state1450[i] != 0 && Anm_IsEnd(self->anmsE6C[i][0])) {
                self->state1450[i] = 0;
            }
            for (j = 0; j < 3; j++) {
                if (self->cardVisibleA[i][j] != 0 && Anm_IsEnd(self->cardAnmsA[i][j][0])) {
                    self->cardVisibleA[i][j] = 0;
                }
            }
            for (j = 0; j < 6; j++) {
                if (self->cardVisibleB[i][j] != 0 && Anm_IsEnd(self->cardAnmsB[i][j][0])) {
                    self->cardVisibleB[i][j] = 0;
                }
            }
            if (self->state1590[i] != 0 && Anm_IsEnd(self->anms10EC[i][0])) {
                self->state1590[i] = 0;
            }
        }
    }
}
