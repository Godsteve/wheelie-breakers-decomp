/* game/race2/race_monster_action__80099818.c: MonsterAction_Update. Belongs to game/race2/race_monster_action.c, kept apart because its declarations differ from its neighbours'. */
/* 80099818 size 0x33C proven: plays SE and effects by frame number */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct ActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    u8 unk6[0x16];
    s16 seId[6]; /* 0x1C -1 none */
    s16 seFrame[6][10]; /* 0x28 */
    s16 effectIndex[2]; /* 0xA0 -1 none */
    s16 effectBone[2]; /* 0xA4 */
    s16 effectStart[2][10]; /* 0xA8 -1 none */
    u8 unkD0[0x20];
    s16 modelIndex; /* 0xF0 -1 none */
    s16 modelBone; /* 0xF2 */
    s16 modelStart; /* 0xF4 */
    u8 unkF6[0x1A];
    u32 flags; /* 0x110 1 = starts again at the end */
};
struct ActionView {
    void *files; /* 0x0 RaceFiles */
    ActionRecord *record; /* 0x4 */
    void *effect[2]; /* 0x8 */
    void *model; /* 0x10 */
    AnmSet *anmSet; /* 0x14 */
    f32 mtx[3][4]; /* 0x18 of the model */
    s32 frame; /* 0x48 */
    u8 unk4C[0x10];
    u8 effectOn[2]; /* 0x5C */
    u8 unk5E[2];
    s32 seHandle[6]; /* 0x60 */
};
void AnmSet_SetRate(AnmSet *self, f32 rate);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
void SoundManager_Play3D(void *self, s32 soundId, VEC3 *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_SetPosition(void *self, s32 *handle, VEC3 *pos);

/* One frame of a monster action: moves and starts its sounds, switches the particle effects on. */
void MonsterAction_Update(ActionView *self, VEC3 pos, s32 isInTunnel, s32 soundOn) {
    self->effectOn[0] = self->effectOn[1] = 0;
    if (self->record == NULL) {
        return;
    }
    if (self->frame > self->record->lastFrame) {
        if (self->record->flags & 1) {
            self->frame = 0;
        } else {
            return;
        }
    }
    void *sound = gSoundManager;
    for (s32 i = 0; i < 6; i++) {
        if (self->seHandle[i] != 0) {
            if (!SoundManager_IsPlaying(sound, &self->seHandle[i])) {
                self->seHandle[i] = 0;
            }
            if (self->seHandle[i] != 0) {
                SoundManager_SetPosition(sound, &self->seHandle[i], &pos);
                if (isInTunnel) {
                    SoundManager_SetFxSend(sound, &self->seHandle[i], 1);
                } else {
                    SoundManager_SetFxSend(sound, &self->seHandle[i], 0);
                }
            }
        }
    }
    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 10; j++) {
            if (self->frame == self->record->seFrame[i][j]) {
                s32 seId = self->record->seId[i];
                if (seId >= 0 && soundOn) {
                    SoundManager_Play3D(sound, seId, &pos, &self->seHandle[i], 0, 0, 0, lbl_803B2FA8, 1.0f);
                    if (isInTunnel) {
                        SoundManager_SetFxSend(sound, &self->seHandle[i], 1);
                    } else {
                        SoundManager_SetFxSend(sound, &self->seHandle[i], 0);
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < 2; i++) {
        self->effectOn[i] = 0;
        if (self->effect[i] != NULL) {
            for (s32 j = 0; j < 10; j++) {
                s32 start = self->record->effectStart[i][j];
                if (start >= 0 && self->frame >= start) {
                    self->effectOn[i] = 1;
                }
            }
        }
    }
    if (self->model != NULL && self->frame >= self->record->modelStart) {
        AnmSet_SetRate(self->anmSet, 1.0f);
    }
    self->frame++;
}
}
#pragma cplusplus reset
