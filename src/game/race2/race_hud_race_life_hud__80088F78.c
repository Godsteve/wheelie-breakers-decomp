/* game/race2/race_hud_race_life_hud__80088F78.c: RaceLifeHud_Update. Belongs to game/race2/race_hud_race_life_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80088F78 size 0x394 proven: counts shown value to target with SE 4ED-4F1 */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* nw4r::g3d::AnmObj, only the slots used by the game */
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void SetFrame(f32 frame); /* +1C */
    virtual f32 GetFrame(); /* +20 */
    virtual void UpdateFrame(); /* +24 */
    virtual void SetUpdateRate(f32 rate); /* +28 */
    virtual f32 GetUpdateRate(); /* +2C */
    virtual void Bind(void *resMdl); /* +30 */
    virtual void Release(); /* +34 */
    virtual void v38();
    virtual void Attach(s32 index, void *anmObj); /* +3C */
    virtual void v40();
    virtual void DetachAll(); /* +44 */
    virtual void SetWeight(s32 index, f32 weight); /* +48 */
};
extern void *gSoundManager;
void SoundManager_Play(void *self, u32 seId, void *owner, s32 loop, s32 playParam, f32 volume, f32 pitch);
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
s32 Anm_IsEnd(Anm *anm);
AnmObj *Anm_GetObj(Anm *anm);
void RaceLifeHud_SetState(RaceLifeHud *self, s32 state);
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 value);
void RaceLifeHud_Update(RaceLifeHud *self);

#pragma dont_inline off
#pragma inline_depth(8)
inline s32 RaceLifeHud_IsStateAnmEnd(RaceLifeHud *self) {
    switch (self->state) {
    case 1:
        return Anm_IsEnd(self->anm34[1]);
    case 2:
        return self->prevFrame > Anm_GetObj(self->anm34[3])->GetFrame();
    case 3:
        return Anm_IsEnd(self->anm34[4]);
    case 4:
        break;
    }
    return 1;
}

/* Runs the life point display for one frame. States: 1 opening, 2 counting to the new value, 3 ending effect, 4
 * shown without movement, 0 hidden. */
void RaceLifeHud_Update(RaceLifeHud *self) {
    /* The animation of this state is over: go on to the next one. */
    if (RaceLifeHud_IsStateAnmEnd(self) != 0) {
        switch (self->state) {
        case 1:
            RaceLifeHud_SetState(self, 1);
            break;
        case 2:
            /* Points are left: play the ending. Otherwise (or with 3 or 4 players) keep the display on the screen. */
            if (self->layoutKind != 2 && self->targetValue > 0) {
                RaceLifeHud_SetState(self, 2);
            } else {
                RaceLifeHud_SetState(self, 3);
            }
            break;
        case 3:
            self->state = 0;
            self->digitState[0] = 0;
            self->digitState[1] = 0;
            self->digitState[2] = 0;
            self->digitState[3] = 0;
            break;
        }
    }
    switch (self->state) {
    case 1: {
        f32 frame = Anm_GetObj(self->anm34[1])->GetFrame();
        /* Opening sound once, at frame 10. */
        if (self->flag134[1] == 0 && frame >= 10.0f) {
            SoundManager_Play(gSoundManager, 0x4ED, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->flag134[1] = 1;
        }
        break;
    }
    case 2: {
        f32 frame = Anm_GetObj(self->anm34[3])->GetFrame();
        /* Counting takes 40 frames; flag 0 is set when it is finished. */
        if (40.0f > frame && frame >= 0.0f) {
            self->flag134[0] = 0;
        }
        if (self->flag134[0] == 0) {
            f32 ratio;
            s32 value;
            if (frame >= 40.0f) {
                self->flag134[0] = 1;
                ratio = 1.0f;
            } else {
                ratio = 0.0f;
                if (frame >= 0.0f) {
                    ratio = frame / 40.0f;
                }
            }
            /* Value between start and target for this frame. */
            value = ratio * (self->targetValue - self->startValue) + self->startValue;
            RaceLifeHud_SetDigits(self, value);
            if (self->shownValue != value) {
                /* Life has reached 0: special sound, once, and no counting sounds after it. */
                if (self->flag134[3] == 0 && self->targetValue - self->startValue < 0 && value <= 0) {
                    SoundManager_Play(gSoundManager, 0x4F1, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    self->flag134[3] = 1;
                }
                if (self->flag134[3] == 0) {
                    /* Different counting sounds for losing and gaining life. */
                    if (self->targetValue - self->startValue < 0) {
                        SoundManager_Play(gSoundManager, 0x4EF, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    } else {
                        SoundManager_Play(gSoundManager, 0x4F0, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                }
            }
            self->shownValue = value;
        }
        self->prevFrame = frame;
        break;
    }
    case 3:
        /* Sound of the ending, once. */
        if (self->flag134[2] == 0) {
            SoundManager_Play(gSoundManager, 0x4EE, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->flag134[2] = 1;
        }
        break;
    }
}
}
