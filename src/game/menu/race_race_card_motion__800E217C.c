/* game/menu/race_race_card_motion__800E217C.c: CRaceCardMotion_UpdateMatrix. Belongs to game/menu/race_race_card_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800E217C size 0x2F4 tested: effect matrices from a1 matrix and offsets | live: off: the effect counts on but is not put at the racer, nothing visible */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off

#include "wb/nw4r_vec3.h"


typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

/* one record of the race card motion table */
typedef struct CardMotionParam {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ s16 lastFrame;
    /* 0x004 */ u8 unk4[0xC8];
    /* 0x0CC */ VEC3 effectPos[2];
    /* 0x0E4 */ f32 effectScale[2];
    /* 0x0EC */ u8 unkEC[4];
    /* 0x0F0 */ s16 modelStart;
    /* 0x0F2 */ u8 unkF2[0xE];
    /* 0x100 */ f32 modelScale;
} CardMotionParam;

typedef struct CardMotion {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ CardMotionParam *param;
    /* 0x08 */ void *effects[2];
    /* 0x10 */ void *model;
    /* 0x14 */ void *anims;
    /* 0x18 */ Mtx34 mtx;
    /* 0x48 */ s32 frame;
    /* 0x4C */ u8 unk4C[0x10];
    /* 0x5C */ u8 effectActive[4];
    /* 0x60 */ u32 soundHandles[4];
    /* 0x70 */ u8 soundsPlaying;
    /* 0x74 */ f32 modelScale;
} CardMotion;

extern "C" {
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_Translate(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 &scale);
void Mtx34_GetTrans(VEC3 *out, const Mtx34 *mtx);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
void Effect_SetPos(void *self, VEC3 pos);
void Effect_SetScale(void *self, VEC3 scale);
void Effect_SetRot(void *self, VEC3 rot);
void Effect_Update(void *self);

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

/* place the effects and the model of the card on the matrix of its owner */
void CRaceCardMotion_UpdateMatrix(CardMotion *self, Mtx34 *mtx) {
    if (self->param != NULL && self->frame <= self->param->lastFrame) {
        for (s32 i = 0; i < 2; i++) {
            if (self->effectActive[i] && self->effects[i] != NULL) {
                Mtx34 effectMtx = *mtx;
                VEC3 pos;
                f32 scale;

                Mtx34_Translate(&effectMtx, &self->param->effectPos[i]);
                scale = 0.1f * self->param->effectScale[i];
                Effect_SetScale(self->effects[i], VEC3(scale, scale, scale));
                Mtx34_GetTrans(&pos, &effectMtx);
                f32 inv = 1.0f / scale; pos *= inv;
                Effect_SetPos(self->effects[i], pos);
                Effect_SetRot(self->effects[i], VEC3(0.0f, Atan2Rad(effectMtx.m[0][2], effectMtx.m[2][2]), 0.0f));
                Effect_Update(self->effects[i]);
                Mtx34_dtor(&effectMtx, -1);
            }
        }
        if (self->model != NULL && self->frame >= self->param->modelStart) {
            f32 scale;

            self->mtx = *mtx;
            scale = 0.1f * self->param->modelScale * self->modelScale;
            Mtx34_Scale(&self->mtx, VEC3(scale, scale, scale));
        }
    }
}
}
#pragma cplusplus reset
