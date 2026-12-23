/* game/race1/race_race_manager_2__80044A00.c: RaceManager_StartStageIntro. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80044A00 size 0x164 tested: prepares state 1 | live: off: state 0 and the race picture instead of the stage fly-over (state 1) */
#include "wb/race1.h"

typedef struct RaceSetupView {
    u8 unk0[0x14];
    /* 0x14 */ s32 stageNo;
    u8 unk18[0x8];
    /* 0x20 */ s32 raceKind;
    /* 0x24 */ s32 raceNameId;
} RaceSetupView;
extern s32 lbl_80244CB8[];
extern SoundManager *gSoundManager;
extern const f32 lbl_803B2FA8;
void SoundManager_Play(SoundManager *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);

/* Starts the camera flight over the course: hides the racers, shows the title of the race and plays the intro
 * music. It lasts 480 frames. */
void RaceManager_StartStageIntro(RaceManager *self) {
    void *title;
    RaceSetupView *setup;
    s32 i;

    self->state = 1;
    self->timer = 480;
    for (i = 0; i < self->racerCount; i++) {
        /* 0x10000000 = the racer is not drawn. */
        Racer_SetFlags(self->racers[i], 0x10000000);
    }
    RaceCamera_Reset(self->cameras[0]);
    /* Camera mode 5 = intro flight. */
    RaceCamera_RequestMode(self->cameras[0], 5);
    RaceCamera_Update(self->cameras[0]);
    title = self->hud->part74;
    setup = (RaceSetupView *)self->setup;
    /* The name of the race depends on the kind: 0 story, 1 and 2 Grand Prix and versus, 4 no name of its own. */
    switch (setup->raceKind) {
    case 0:
        RaceTitleHud_SetRaceName(title, lbl_80244CB8[setup->raceNameId]);
        break;
    case 1:
        RaceTitleHud_SetRaceName(title, setup->raceNameId);
        break;
    case 2:
        RaceTitleHud_SetRaceName(title, setup->raceNameId);
        break;
    case 4:
        RaceTitleHud_SetRaceName(title, 0);
        break;
    }
    RaceTitleHud_SetRuleText(title, 1);
    RaceTitleHud_SetCourseName(title, ((RaceSetupView *)self->setup)->stageNo);
    RaceTitleHud_SetVisible(title, 1);
    /* Only the intro music plays now (sound 16). */
    SoundManager_StopAll(gSoundManager);
    SoundManager_Play(gSoundManager, 16, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
}
