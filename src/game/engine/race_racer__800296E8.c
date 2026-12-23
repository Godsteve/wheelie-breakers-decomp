/* game/engine/race_racer__800296E8.c: Racer_UpdateDisplay. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 800296E8 size 0x294 likely: model matrices and motions for drawing | live: ran only where expected */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct ModelColor { u8 r, g, b; };
struct Model;
struct RacerDisplayView {
    u8 unk0[0x10];
    void *duel; /* 0x010 */
    void *monster; /* 0x014 */
    u8 unk18[0x8];
    void *stage; /* 0x020 */
    u8 unk24[0x14];
    void *bikeModel; /* 0x038, ModelGroup */
    void *bikeModel2; /* 0x03C, ModelGroup */
    u8 unk40[0x34];
    void *riderModel; /* 0x074, ModelGroup */
    u8 unk78[0x100];
    Model *partModels[5]; /* 0x178 */
    u8 unk18C[0x138];
    VEC3 followOffset; /* 0x2C4 */
    u8 unk2D0[0x3C];
    CMtx34 worldMtx; /* 0x30C */
    u8 unk33C[0x134];
    void *surface; /* 0x470 */
    u8 unk474; /* 0x474, blends the colour instead of setting it */
    u8 unk475[0xEB];
    u8 inTunnel; /* 0x560 */
    u8 unk561[0x19];
    u8 modelEffectOn; /* 0x57A */
    void *modelEffect; /* 0x57C, RacerEffect */
    u8 unk580[0x3C];
    s32 retireState; /* 0x5BC */
    s32 retireTimer; /* 0x5C0 */
};
void RaceMonster_UpdateEffects(void *self);
void RacerDuel_UpdateEffectModels(void *self);
void Mtx34_ctor(CMtx34 *self);
void Mtx34_dtor(CMtx34 *self, s16 inCharge);
void Mtx34_Translate(CMtx34 *self, const VEC3 *offset);
VEC3 Mtx34_GetTrans(const CMtx34 *self);
void RacerEffect_Update(void *self, VEC3 pos, s32 isLocal, s32 soundOn);
void RacerEffect_CalcEffects(void *self, CMtx34 *mtx);
s32 RacerEffect_IsEnd(void *self);
void RacerEffect_Stop(void *self);
void Racer_UpdateEffects(RacerDisplayView *self);
const ModelColor *Stage_GetBikeColor(void *self, void *surface);
void ModelGroup_BlendColor(void *self, s32 r, s32 g, s32 b);
void ModelGroup_SetColor(void *self, s32 r, s32 g, s32 b);
void ModelGroup_SetAlpha(void *self, u8 alpha);
void Model_SetAlpha(Model *self, u8 alpha);
/* everything that only changes how the racer looks: effects, colour of the light on the track, fading out after a retire */
void Racer_UpdateDisplay(RacerDisplayView *self) {
    const ModelColor *color;

    RaceMonster_UpdateEffects(self->monster);
    RacerDuel_UpdateEffectModels(self->duel);
    if (self->modelEffectOn) {
        CMtx34 mtx;
        s32 isLocal;
        VEC3 pos;

        Mtx34_ctor(&mtx);
        isLocal = self->inTunnel;
        mtx = self->worldMtx;
        Mtx34_Translate(&mtx, &self->followOffset);
        pos = Mtx34_GetTrans(&mtx);
        RacerEffect_Update(self->modelEffect, pos, isLocal, 1);
        RacerEffect_CalcEffects(self->modelEffect, &mtx);
        if (RacerEffect_IsEnd(self->modelEffect)) {
            RacerEffect_Stop(self->modelEffect);
            self->modelEffectOn = 0;
        }
        Mtx34_dtor(&mtx, -1);
    }
    Racer_UpdateEffects(self);
    color = Stage_GetBikeColor(self->stage, self->surface);
    if (self->unk474) {
        ModelGroup_BlendColor(self->bikeModel, color->r, color->g, color->b);
        if (self->bikeModel2 != NULL) {
            ModelGroup_BlendColor(self->bikeModel2, color->r, color->g, color->b);
        }
        ModelGroup_BlendColor(self->riderModel, color->r, color->g, color->b);
    } else {
        ModelGroup_SetColor(self->bikeModel, color->r, color->g, color->b);
        if (self->bikeModel2 != NULL) {
            ModelGroup_SetColor(self->bikeModel2, color->r, color->g, color->b);
        }
        ModelGroup_SetColor(self->riderModel, color->r, color->g, color->b);
    }
    if (self->retireState == 2 && self->retireTimer >= 0) {
        s32 alpha = 255.0f * (self->retireTimer / 180.0f);
        s32 i;

        ModelGroup_SetAlpha(self->bikeModel, alpha);
        ModelGroup_SetAlpha(self->riderModel, alpha);
        for (i = 0; i < 5; i++) {
            if (self->partModels[i] != NULL) {
                Model_SetAlpha(self->partModels[i], alpha);
            }
        }
    }
}
}
#pragma cplusplus reset
