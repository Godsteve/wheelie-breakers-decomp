/* game/menu/race_racer_status_hud_2p__801052FC.c: RacerStatusHud2P_PlayStatusLight. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 801052FC size 0x284 tested: live test: By code: handles only 5, 6 and 7, and RacerStatusHud2P_Update starts the same number again when its animation ends; nothing goes to a next one. I saw 5 live as a green light on the bar and  */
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

/* starts one of the three status lights (icon 5, 6 or 7) of a player from the beginning. row 0 uses models6CC,
 * any other row models6EC. The update calls it again when the animation is over, so that the light repeats. */
void RacerStatusHud2P_PlayStatusLight(RacerStatusHud2P *self, s32 row, s32 player, s32 icon) {
    switch (icon) {
    case 5:
        if (row == 0) {
            Anm **anms;
            Anm **next;

            self->state12F0[player] = 5;
            anms = self->anmsA8C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*anms));
            next = &anms[1];
            Anm_Restart(*next);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*next));
        } else {
            Anm **anms;
            Anm **next;

            self->state1310[player] = 5;
            anms = self->anmsB0C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*anms));
            next = &anms[1];
            Anm_Restart(*next);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*next));
        }
        break;
    case 6:
        if (row == 0) {
            Anm **anms;
            Anm **next;

            self->state12F0[player] = 6;
            anms = self->anmsA8C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*anms));
            next = &anms[2];
            Anm_Restart(*next);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*next));
        } else {
            Anm **anms;
            Anm **next;

            self->state1310[player] = 6;
            anms = self->anmsB0C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*anms));
            next = &anms[2];
            Anm_Restart(*next);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*next));
        }
        break;
    case 7:
        if (row == 0) {
            Anm **anms;
            Anm **next;

            self->state12F0[player] = 7;
            anms = self->anmsA8C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*anms));
            next = &anms[3];
            Anm_Restart(*next);
            Model_SetAnim(self->models6CC[player], Anm_GetObj(*next));
        } else {
            Anm **anms;
            Anm **next;

            self->state1310[player] = 7;
            anms = self->anmsB0C[player];
            Anm_Restart(*anms);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*anms));
            next = &anms[3];
            Anm_Restart(*next);
            Model_SetAnim(self->models6EC[player], Anm_GetObj(*next));
        }
        break;
    }
}
