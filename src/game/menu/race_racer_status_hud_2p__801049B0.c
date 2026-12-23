/* game/menu/race_racer_status_hud_2p__801049B0.c: RacerStatusHud2P_SetStatusIcon. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 801049B0 size 0x94C proven: 27-case switch, row a1, player a2 */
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

/* Starts or stops a status effect of a racer in the display for one or two views. row 0 is the bar of the
 * racer, any other row the emblem of his monster. icon chooses the effect; the number before a group of effects
 * switches it off. Nothing happens if the racer is not shown. */
void RacerStatusHud2P_SetStatusIcon(RacerStatusHud2P *self, s32 row, s32 player, s32 icon) {
    if (self->visible[player] != 0) {
        switch (icon) {
        /* 0 off, 1 to 3: ring bursts for hits (three kinds) */
        case 0:
            if (row == 0) {
                self->state12B0[player] = 0;
            } else {
                self->state12D0[player] = 0;
            }
            break;
        case 1:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state12B0[player] = 2;
                anms = self->anms98C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*next));
            } else {
                Anm **anms;
                Anm **next;

                self->state12D0[player] = 2;
                anms = self->anmsA0C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*next));
            }
            break;
        case 2:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state12B0[player] = 3;
                anms = self->anms98C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*anms));
                next = &anms[2];
                Anm_Restart(*next);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*next));
            } else {
                Anm **anms;
                Anm **next;

                self->state12D0[player] = 3;
                anms = self->anmsA0C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*anms));
                next = &anms[2];
                Anm_Restart(*next);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*next));
            }
            break;
        case 3:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state12B0[player] = 4;
                anms = self->anms98C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*anms));
                next = &anms[3];
                Anm_Restart(*next);
                Model_SetAnim(self->models68C[player], Anm_GetObj(*next));
            } else {
                Anm **anms;
                Anm **next;

                self->state12D0[player] = 4;
                anms = self->anmsA0C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*anms));
                next = &anms[3];
                Anm_Restart(*next);
                Model_SetAnim(self->models6AC[player], Anm_GetObj(*next));
            }
            break;
        /* 4 off, 5 to 7: lights; they are only started if they are not running yet */
        case 4:
            if (row == 0) {
                self->state12F0[player] = 0;
            } else {
                self->state1310[player] = 0;
            }
            break;
        case 5:
            if (row == 0) {
                if (self->state12F0[player] != 5) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            } else {
                if (self->state1310[player] != 5) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            }
            break;
        case 6:
            if (row == 0) {
                if (self->state12F0[player] != 6) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            } else {
                if (self->state1310[player] != 6) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            }
            break;
        case 7:
            if (row == 0) {
                if (self->state12F0[player] != 7) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            } else {
                if (self->state1310[player] != 7) {
                    RacerStatusHud2P_PlayStatusLight(self, row, player, icon);
                }
            }
            break;
        /* 8 off, 9 status up, 10 status down */
        case 8:
            if (row == 0) {
                self->state1330[player] = 0;
            } else {
                self->state1350[player] = 0;
            }
            break;
        case 9:
            if (row == 0) {
                Anm **anms;
                Anm **next;
                Anm **next2;

                self->state1330[player] = 8;
                anms = self->anmsB8C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*next));
                next2 = &anms[2];
                Anm_Restart(*next2);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*next2));
            } else {
                Anm **anms;
                Anm **next;

                self->state1350[player] = 8;
                anms = self->anmsC4C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models72C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models72C[player], Anm_GetObj(*next));
            }
            break;
        case 10:
            if (row == 0) {
                Anm **anms;
                Anm **next;
                Anm **next2;
                Anm **next3;

                self->state1330[player] = 9;
                anms = self->anmsB8C[player];
                next = &anms[3];
                Anm_Restart(*next);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*next));
                next2 = &anms[4];
                Anm_Restart(*next2);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*next2));
                next3 = &anms[5];
                Anm_Restart(*next3);
                Model_SetAnim(self->models70C[player], Anm_GetObj(*next3));
            } else {
                Anm **anms;
                Anm **next;

                self->state1350[player] = 9;
                anms = self->anmsC4C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models72C[player], Anm_GetObj(*anms));
                next = &anms[2];
                Anm_Restart(*next);
                Model_SetAnim(self->models72C[player], Anm_GetObj(*next));
            }
            break;
        /* 11 off, 12 summon */
        case 11:
            if (row == 0) {
                self->state1370[player] = 0;
            } else {
                self->state1390[player] = 0;
            }
            break;
        case 12:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1370[player] = 1;
                anms = self->anmsCAC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models74C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models74C[player], Anm_GetObj(*next));
            } else {
                Anm **anms;
                Anm **next;

                self->state1390[player] = 1;
                anms = self->anmsCEC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models76C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models76C[player], Anm_GetObj(*next));
            }
            break;
        /* 13 off, 14: two more summon effects */
        case 13:
            if (row == 0) {
                self->state13B0[player] = 0;
            } else {
                self->state13D0[player] = 0;
            }
            break;
        case 14:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state13B0[player] = 1;
                anms = self->anmsD2C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models78C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models78C[player], Anm_GetObj(*next));
            } else {
                Anm **anms;
                Anm **next;

                self->state13D0[player] = 1;
                anms = self->anmsD6C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models7AC[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models7AC[player], Anm_GetObj(*next));
            }
            break;
        /* 15 off, 16: effect with the animation attack01_01, only for the bar */
        case 15:
            if (row == 0) {
                self->state13F0[player] = 0;
            }
            break;
        case 16:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state13F0[player] = 1;
                anms = self->anmsDAC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models7CC[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models7CC[player], Anm_GetObj(*next));
            }
            break;
        /* 17 off, 18 magic */
        case 17:
            if (row == 0) {
                self->state1410[player] = 0;
            }
            break;
        case 18:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1410[player] = 1;
                anms = self->anmsDEC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models7EC[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models7EC[player], Anm_GetObj(*next));
            }
            break;
        /* 19 off, 20 trap */
        case 19:
            if (row == 0) {
                self->state1430[player] = 0;
            }
            break;
        case 20:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1430[player] = 1;
                anms = self->anmsE2C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models80C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models80C[player], Anm_GetObj(*next));
            }
            break;
        /* 21 off, 22: effect with the animation Crash01_01, only for the monster emblem */
        case 21:
            if (row != 0) {
                self->state1450[player] = 0;
            }
            break;
        case 22:
            if (row != 0) {
                Anm **anms;
                Anm **next;

                self->state1450[player] = 1;
                anms = self->anmsE6C[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models82C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models82C[player], Anm_GetObj(*next));
            }
            break;
        /* 23 off, 24 to 26: animations of the used card, only for the bar */
        case 23:
            if (row == 0) {
                self->state1590[player] = 0;
            }
            break;
        case 24:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1590[player] = 10;
                anms = self->anms10EC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*anms));
                next = &anms[1];
                Anm_Restart(*next);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*next));
            }
            break;
        case 25:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1590[player] = 11;
                anms = self->anms10EC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*anms));
                next = &anms[2];
                Anm_Restart(*next);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*next));
            }
            break;
        case 26:
            if (row == 0) {
                Anm **anms;
                Anm **next;

                self->state1590[player] = 12;
                anms = self->anms10EC[player];
                Anm_Restart(*anms);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*anms));
                next = &anms[3];
                Anm_Restart(*next);
                Model_SetAnim(self->models96C[player], Anm_GetObj(*next));
            }
            break;
        }
    }
}
