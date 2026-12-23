/* game/race1/race_stage_part12.c  0x80054B28-0x80054C88. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void Stage_ParseBikeColor(Stage *self, s32 colorNo, const char *text);
void Stage_SetLensFlareEnabled(Stage *self, s32 arg1);
void Stage_SetViewCount(Stage *self, s32 arg1);
s32 atoi(const char *str);
u32 strlen(const char *str);

/* 80054B28 size 0x28 tested: live test: By code: 1 clears flag 0x400 and 0 sets it. The only reader I found draws the lens flare only when the flag is clear. It is called with 0 at the start of the VS intro and with 1 after it. I */
void Stage_SetLensFlareEnabled(Stage *self, s32 arg1) {
    if (arg1 != 0) {
        self->flags &= 0xFFFFFBFF;
        return;
    }
    self->flags |= 0x400;
}

/* 80054B50 size 0x18 tested: stores +0x291C | live: +0x291C = 2 in a two player race */
void Stage_SetViewCount(Stage *self, s32 arg1) {
    void *temp_r5;

    temp_r5 = self->lensFlare;
    self->viewCount = arg1;
    if (temp_r5 != NULL) {
        M2C_FIELD(temp_r5, s32 *, 4) = arg1;
    }
}

/* 80054B68 size 0x78 likely: gives the ten sound areas to the sound manager | live: ran only where expected */
typedef struct StageSoundArea { s32 used; u8 unk4[0x48]; } StageSoundArea; /* size 0x4C */
typedef struct StageSoundView { u8 unk0[0x2600]; /* 0x2600 */ StageSoundArea soundAreas[10]; } StageSoundView;
extern SoundManager *gSoundManager;

/* Tells the sound manager about the areas of the course that have their own sound. At most ten; unused places
 * are left out. */
void Stage_RegisterSoundAreas(StageSoundView *self) {
    SoundManager *sound = gSoundManager;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->soundAreas[i].used) {
            SoundManager_AddSoundArea(sound, &self->soundAreas[i]);
        }
    }
}

/* 80054BE0 size 0xA8 proven: parser for the bike colour text */
/* reads "r,g,b" into one of the three bike colours of the stage */
void Stage_ParseBikeColor(Stage *self, s32 colorNo, const char *text) {
    char number[128];
    s32 length = strlen(text) + 1;
    s32 n = 0;
    s32 component = 0;
    s32 i;

    for (i = 0; i < length; i++, text++) {
        if (*text == ',' || *text == '\0') {
            number[n] = '\0';
            self->bikeColor[colorNo][component] = atoi(number);
            n = 0;
            component++;
        } else {
            number[n] = *text;
            n++;
        }
    }
}
