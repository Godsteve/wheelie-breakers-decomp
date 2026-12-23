/* game/engine/race_racer__8003093C.c: Racer_UpdateCollisionSound. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8003093C size 0x3F8 proven: impact and scrape sounds */
#include "wb/engine.h"

extern void *gSoundManager;
s16 BikeCollider_GetContactRacerNo(void *collider);
s32 rand(void);
extern const f32 lbl_803B2FA8; /* 1.0 */
void SoundManager_Play3D(void *manager, s32 sound, Vec3f *pos, u32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, u32 *handle, s32 enable);

typedef struct HitSound { s32 frames; f32 power; s32 wait; } HitSound;
#define HIT_SOUND(self) ((HitSound *)(self)->unk594)

/* Plays the crash sound when the bike hits the course or another bike. A sound starts after four frames of
 * contact, or when the contact ends before that; then no new one starts for 30 frames. The second collision
 * shape is checked in the same way. */
void Racer_UpdateCollisionSound(Racer *self) {
    f32 hitPower;
    u32 handle1;
    u32 handle2;

    /* Still waiting after the last sound. */
    if (HIT_SOUND(self)->wait > 0) {
        HIT_SOUND(self)->wait--;
        return;
    }
    hitPower = *(f32 *)((u8 *)self->collision + 0x40C); /* contact strength of this frame */
    /* A contact is running: add up its strength. */
    if (HIT_SOUND(self)->frames > 0) {
        s32 play = 0;

        if (hitPower > 0.0f) {
            HIT_SOUND(self)->frames++;
            HIT_SOUND(self)->power += hitPower;
            if (HIT_SOUND(self)->frames == 4) {
                play = 1;
            }
        } else {
            if (HIT_SOUND(self)->frames < 4) {
                play = 1;
            }
            HIT_SOUND(self)->frames = 0;
        }
        if (play) {
            s32 sound;

            /* No other racer: the bike hit the course. Five random sounds for a light hit and five for a hard one. */
            if (BikeCollider_GetContactRacerNo(self->collision) < 0) {
                sound = rand() % 5 + 0x405;
                if (HIT_SOUND(self)->power > 200000.0f) {
                    sound = rand() % 5 + 0x400;
                }
            } else {
                /* Hit another bike. */
                sound = rand() % 5 + 0x3FB;
                if (HIT_SOUND(self)->power > 150000.0f) {
                    sound = rand() % 5 + 0x3F6;
                }
            }
            if (self->raceManager->soundEnabled && self->soundEnabled) {
                SoundManager_Play3D(gSoundManager, sound, &self->pos, &handle1, 0, 0, 0, lbl_803B2FA8, 1.0f);
                if (self->inTunnel) {
                    SoundManager_SetFxSend(gSoundManager, &handle1, 1);
                } else {
                    SoundManager_SetFxSend(gSoundManager, &handle1, 0);
                }
            }
            HIT_SOUND(self)->wait = 30;
        }
    /* First frame of a new contact. */
    } else if (hitPower) {
        HIT_SOUND(self)->power = hitPower;
        HIT_SOUND(self)->frames = 1;
    } else {
        HIT_SOUND(self)->power = 0.0f;
        HIT_SOUND(self)->frames = 0;
    }
    /* Once more for the second collision shape. */
    if (self->collision2 != NULL) {
        hitPower = *(f32 *)((u8 *)self->collision2 + 0x40C); /* contact strength of this frame */
        if (HIT_SOUND(self)->frames > 0) {
            s32 play = 0;
    
            if (hitPower > 0.0f) {
                HIT_SOUND(self)->frames++;
                HIT_SOUND(self)->power += hitPower;
                if (HIT_SOUND(self)->frames == 4) {
                    play = 1;
                }
            } else {
                if (HIT_SOUND(self)->frames < 4) {
                    play = 1;
                }
                HIT_SOUND(self)->frames = 0;
            }
            if (play) {
                s32 sound;
    
                if (BikeCollider_GetContactRacerNo(self->collision2) < 0) {
                    sound = rand() % 5 + 0x405;
                    if (HIT_SOUND(self)->power > 200000.0f) {
                        sound = rand() % 5 + 0x400;
                    }
                } else {
                    sound = rand() % 5 + 0x3FB;
                    if (HIT_SOUND(self)->power > 150000.0f) {
                        sound = rand() % 5 + 0x3F6;
                    }
                }
                if (self->raceManager->soundEnabled && self->soundEnabled) {
                    SoundManager_Play3D(gSoundManager, sound, &self->pos, &handle2, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    if (self->inTunnel) {
                        SoundManager_SetFxSend(gSoundManager, &handle2, 1);
                    } else {
                        SoundManager_SetFxSend(gSoundManager, &handle2, 0);
                    }
                }
                HIT_SOUND(self)->wait = 30;
            }
        } else if (hitPower) {
            HIT_SOUND(self)->power = hitPower;
            HIT_SOUND(self)->frames = 1;
        } else {
            HIT_SOUND(self)->power = 0.0f;
            HIT_SOUND(self)->frames = 0;
        }
    }
}
