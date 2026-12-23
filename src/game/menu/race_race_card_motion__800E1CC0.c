/* game/menu/race_race_card_motion__800E1CC0.c: CRaceCardMotion_Stop. Belongs to game/menu/race_race_card_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1CC0 size 0x100 tested: deletes effects and model, stops four sounds | live: called during the effect: effect pointers 0 and the pillars vanish at once */
#include "wb/menu.h"

typedef struct CardMotion {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *param;
    /* 0x08 */ void *effects[2];
    /* 0x10 */ void *model;
    /* 0x14 */ void *anims;
    /* 0x18 */ u8 unk18[0x44];
    /* 0x5C */ u8 effectActive[4];
    /* 0x60 */ u32 soundHandles[4];
    /* 0x70 */ u8 soundsPlaying;
} CardMotion;

extern void *gSoundManager;
void SoundManager_Stop(void *self, u32 *handle, s32 fadeFrames);
void *Effect_dtor(void *self, s16 flag);

/* Stops the effect of a used card: deletes the particle effects, the model and its animations, and fades out
 * the sounds that are still playing. */
void CRaceCardMotion_Stop(CardMotion *self) {
    s32 i;
    void *soundManager;
    s32 sound;

    for (i = 0; i < 2; i++) {
        if (self->effects[i] != NULL) {
            Effect_dtor(self->effects[i], 1);
            self->effects[i] = NULL;
        }
    }
    if (self->model != NULL) {
        Model_dtor(self->model, 1);
        self->model = NULL;
    }
    if (self->anims != NULL) {
        AnmSet_dtor(self->anims, 1);
        self->anims = NULL;
    }
    /* fade out over 5 frames */
    if (self->soundsPlaying) {
        soundManager = gSoundManager;
        for (sound = 0; sound < 4; sound++) {
            if (self->soundHandles[sound] != 0) {
                SoundManager_Stop(soundManager, &self->soundHandles[sound], 5);
                self->soundHandles[sound] = 0;
            }
        }
    }
    /* forget all sounds */
    self->soundHandles[0] = 0;
    self->soundHandles[1] = 0;
    self->soundHandles[2] = 0;
    self->soundHandles[3] = 0;
    self->soundsPlaying = 0;
}
