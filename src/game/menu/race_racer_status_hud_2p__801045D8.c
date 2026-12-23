/* game/menu/race_racer_status_hud_2p__801045D8.c: RacerStatusHud2P_SetFace. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 801045D8 size 0x8C tested: face anim frame | live: 0 normal, 1 happy, 2 angry or shocked face for all eight racers */
#include "wb/menu.h"

void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

typedef struct RacerStatusHud2P {
    u8 unk0[0x26C];
    void *faceModels[2];
    u8 unk274[0x210];
    void *faceAnims[2][10];     /* one row per racer */
    u8 unk4D4[0xCFC];
    s32 faceBase[2];             /* 0x11D0: first picture of the character */
} RacerStatusHud2P;

/* Changes the face of a racer: 0 normal, 1 happy, 2 hurt. The faces of all characters are frames of one
 * animation; faceBase is the first frame of this racer. */
void RacerStatusHud2P_SetFace(RacerStatusHud2P *self, s32 racer, s32 face) {
    Anm_SetFrame(self->faceAnims[racer][0], (f32)(face + self->faceBase[racer]));
    Model_SetAnim(self->faceModels[racer], Anm_GetObj(self->faceAnims[racer][0]));
}
