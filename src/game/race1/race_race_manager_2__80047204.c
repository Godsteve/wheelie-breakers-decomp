/* game/race1/race_race_manager_2__80047204.c: RaceManager_StepFade. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80047204 size 0x278 tested: steps fade counters +0x2D0..+0x2DC and the overlay alpha | live: off: no fade */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
void SceneLayer_SetFadeEnabled(void *layer, s32 enabled);
void SceneLayer_SetFadeColor(void *layer, u8 red, u8 green, u8 blue, u8 alpha);

static inline void *GetSceneManager(void) {
    return g_sceneManager;
}

/* how dark a layer is, it becomes clear within 120 frames */
static inline u8 GetDarkenAlpha(RaceManager *self, s32 i) {
    if (self->darkenKind[i]) {
        return 255.0f * (1.0f - self->darkenTimer[i] / 120.0f);
    }
    return 160.0f * (1.0f - self->darkenTimer[i] / 120.0f);
}

/* steps the fade of the whole picture and of the four darkened layers */
void RaceManager_StepFade(RaceManager *self) {
    void *sceneManager = GetSceneManager();
    s32 i;

    if (self->fading) {
        if (self->fadeLength > self->fadeFrame) {
            self->fadeFrame++;
            if (self->fadeType == 0) {
                self->unk2DC[0] = (s32)(255.0f * self->fadeFrame / self->fadeLength);
            } else {
                self->unk2DC[0] = (s32)(255.0f * (1.0f - (f32)self->fadeFrame / self->fadeLength));
                if (self->fadeLength == self->fadeFrame) {
                    self->fading = 0;
                }
            }
        }
        SceneManager_SetFadeEnabled(sceneManager, 1);
        SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->unk2DC[0]);
    } else {
        SceneManager_SetFadeEnabled(sceneManager, 0);
    }
    for (i = 0; i < 4; i++) {
        if (self->darkenActive[i]) {
            void *layer = SceneManager_GetLayer(sceneManager, i + 10);

            SceneLayer_SetFadeEnabled(layer, 1);
            if (self->darkenTimer[i] > 0) {
                self->darkenTimer[i]--;
            }
            SceneLayer_SetFadeColor(layer, 0, 0, 0, GetDarkenAlpha(self, i));
        }
    }
}
}
#pragma cplusplus reset
