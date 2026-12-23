/* game/menu/race_racer_status_hud_2p__8010443C.c: RacerStatusHud2P_SetRacer. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010443C size 0x18C proven: wrapper RacerStatusHud_SetRacer */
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

typedef struct FaceBaseTable {
    s32 base[16];
} FaceBaseTable;
extern const FaceBaseTable lbl_8025B280;

/* shows the face of a character; a negative character hides the player's part */
void RacerStatusHud2P_SetRacer(RacerStatusHud2P *self, s32 player, s32 character, s32 mood) {
    if (character < 0) {
        self->visible[player] = 0;
    } else {
        s32 faces[16] = {45, 0, 3, 15, 6, 9, 12, 21, 24, 27, 30, 33, 18, 36, 39, 42};

        self->visible[player] = 1;
        self->faceBase[player] = faces[character];
        self->mood[player] = mood;
        Anm_SetFrame(self->faceAnms[player][6], (f32)faces[character]);
        Model_SetAnim(self->faceModels[player], Anm_GetObj(self->faceAnms[player][6]));
        AnmBlend_Clear(self->faceBlends[player]);
        Anm_Restart((*self->faceAnms)[player * 10 + mood]);
        AnmBlend_Add(self->faceBlends[player], Anm_GetObj((*self->faceAnms)[player * 10 + mood]));
        Model_SetAnim(self->faceModels[player], AnmBlend_GetObj(self->faceBlends[player]));
    }
}
