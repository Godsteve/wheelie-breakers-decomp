/* game/menu/race_race_card_motion__800E1B3C.c: CRaceCardMotion_Start. Belongs to game/menu/race_race_card_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1B3C size 0x184 tested: creates two effects (+9c ids) and model (+ec id) from the parameter record | live: after SetParam+Start with duel+2f4=1 a red pillar effect plays around the player; with Start off nothing appears */
#include "wb/menu.h"

#pragma use_lmw_stmw off
/* what one race card shows and plays (0x108 bytes read here) */
typedef struct CardMotionParam {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 length;
    /* 0x04 */ u8 unk4[0x14];
    /* 0x18 */ s16 soundIds[6];
    /* 0x24 */ s16 soundFrames[6][10];
    /* 0x9C */ s16 effectNo[2];
    /* 0xA0 */ u8 unkA0[4];
    /* 0xA4 */ s16 effectFrames[2][10];
    /* 0xCC */ Vec3f effectOffset[2];
    /* 0xE4 */ f32 effectScale[2];
    /* 0xEC */ s16 modelNo;
    /* 0xEE */ s16 unkEE;
    /* 0xF0 */ s16 modelFrame;
    /* 0xF2 */ u8 unkF2[0xE];
    /* 0x100 */ f32 modelScale;
} CardMotionParam;

typedef struct CardMotion {
    /* 0x00 */ void *resource;
    /* 0x04 */ CardMotionParam *param;
    /* 0x08 */ void *effects[2];
    /* 0x10 */ void *model;
    /* 0x14 */ void *anims;
    /* 0x18 */ f32 modelMtx[3][4];
    /* 0x48 */ s32 frame;
    /* 0x4C */ u8 unk4C[0x10];
    /* 0x5C */ u8 effectActive[2];
    /* 0x5E */ u8 unk5E[2];
    /* 0x60 */ s32 soundHandles[4];
    /* 0x70 */ u8 soundsPlaying;
    /* 0x71 */ u8 soundsEnabled;
    /* 0x72 */ u8 unk72[2];
    /* 0x74 */ f32 modelScale;
    /* 0x78 */ u8 unk78;
} CardMotion;
void *operator_new(u32 size, s32 heap);
void *Effect_dtor(void *self, s16 destroy);
void *RaceResource_GetEffectHandle(void *self, s32 effectNo);
void *RaceResource_GetModelEffectFile(void *self, s32 effectNo);
void *EffectManager_CreateEffect(void *self, void *handle);
void *Model_ctorFile(void *self, void *file, s32 index);
void Model_ClearOutlineIds(void *self);
void *AnmSet_ctorIndex(void *self, void *file, void *model, s32 index, s32 mode);
void AnmSet_Restart(void *self);
void AnmSet_SetRate(void *self, f32 rate);
extern void *g_effectManager;

/* Starts the effect of a used card from the beginning: creates the two particle effects and the model with its
 * animations that the parameter record names, and clears the sounds. */
void CRaceCardMotion_Start(CardMotion *self) {
    s32 i;
    void *file;

    self->frame = 0;
    for (i = 0; i < 2; i++) {
        /* remove the old effect; a negative number in the record means no effect */
        if (self->effects[i] != NULL) {
            Effect_dtor(self->effects[i], 1);
            self->effects[i] = NULL;
        }
        if (self->param->effectNo[i] >= 0) {
            self->effects[i] = EffectManager_CreateEffect(
                g_effectManager, RaceResource_GetEffectHandle(self->resource, self->param->effectNo[i]));
        }
    }
    /* a negative number means no model */
    if (self->param->modelNo >= 0) {
        file = RaceResource_GetModelEffectFile(self->resource, self->param->modelNo);
        if (file != NULL) {
            void *model;
            void *anims;

            /* replace model and animations */
            if (self->model != NULL) {
                Model_dtor(self->model, 1);
                self->model = NULL;
            }
            if (self->anims != NULL) {
                AnmSet_dtor(self->anims, 1);
                self->anims = NULL;
            }
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, file, 0);
            }
            self->model = model;
            Model_ClearOutlineIds(self->model);
            anims = operator_new(0x28, 1);
            if (anims != NULL) {
                anims = AnmSet_ctorIndex(anims, file, self->model, 0, 1);
            }
            self->anims = anims;
            AnmSet_Restart(self->anims);
            /* the animation stands still until its start frame is reached */
            AnmSet_SetRate(self->anims, 0.0f);
        }
    }
    /* no sound is playing yet */
    self->soundHandles[0] = 0;
    self->soundHandles[1] = 0;
    self->soundHandles[2] = 0;
    self->soundHandles[3] = 0;
    self->soundsEnabled = 1;
    self->modelScale = 1.0f;
    self->soundsPlaying = 0;
}
#pragma use_lmw_stmw on
