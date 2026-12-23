/* game/race1/race_race_manager_2__80042510.c: RaceManager_UpdateActors. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80042510 size 0x120 likely: updates stage, racers, collision and HUD without race logic | live: ran only where expected */
#include "wb/race1.h"

extern SoundManager *gSoundManager;
void Racer_Update(void *racer, RaceCollision *collision, s32 a, s32 b);
void RaceCollision_Resolve(RaceCollision *self);
RaceVec3 RaceCamera_GetPos(void *camera);
void RaceCamera_GetDirection(RaceVec3 *out, void *camera);
RaceVec3 RaceCamera_GetUp(void *camera);
void SoundManager_SetListener(SoundManager *self, s32 listener, RaceVec3 *pos, RaceVec3 *direction, RaceVec3 *up);
void SoundManager_SetSoundAreaListenerPos(SoundManager *self, s32 listener, RaceVec3 *pos);

/* Runs one step of the race world: racers, collisions, cameras, display and the recording for the replay. Then
 * the listeners of the 3D sound are placed at the cameras. */
void RaceManager_UpdateActors(RaceManager *self) {
    s32 i;
    RaceVec3 pos;
    RaceVec3 direction;
    RaceVec3 up;

    /* Each racer moves and adds his bike to the collision list; after that all hits are worked out together. */
    RaceCollision_Clear(self->collision);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Update(self->racers[i], self->collision, 0, 1);
    }
    RaceCollision_Resolve(self->collision);
    for (i = 0; i < self->cameraCount; i++) {
        RaceCamera_Update(self->cameras[i]);
    }
    RaceHud_Update(self->hud);
    ReplayRecorder_Advance(self->recorder);
    for (i = 0; i < self->cameraCount; i++) {
        /* One listener for each camera. */
        pos = RaceCamera_GetPos(self->cameras[i]);
        RaceCamera_GetDirection(&direction, self->cameras[i]);
        up = RaceCamera_GetUp(self->cameras[i]);
        SoundManager_SetListener(gSoundManager, i, &pos, &direction, &up);
        SoundManager_SetSoundAreaListenerPos(gSoundManager, i, &pos);
    }
}
