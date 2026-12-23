/* game/race2/race_hud_race_result_hud_part6.c  0x80090668-0x80090BE4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 RaceResultHud_IsFinished(RaceResultHud *self);
void RaceResultHud_Open(RaceResultHud *self);
void RaceResultHud_SetEntryName(RaceResultHud *self, s32 arg1, s32 arg2);

/* 80090668 size 0x10 proven: stores name pointer in row */
void RaceResultHud_SetEntryName(RaceResultHud *self, s32 arg1, s32 arg2) {
    self->rows[arg1].name = (void *) arg2;
}

/* 80090678 size 0x58 likely: first state 1 (or 12 when mode +780 is 2), clears row anims | live: ran only where expected */
void RaceResultHud_Open(RaceResultHud *self) {
    if ((s32) self->mode != 2) {
        self->state = 1;
    } else {
        self->state = 0xC;
    }
    self->nextState = 0;
    self->rows[0].anmState = 0;
    self->rows[1].anmState = 0;
    self->rows[2].anmState = 0;
    self->rows[3].anmState = 0;
    self->rows[4].anmState = 0;
    self->rows[5].anmState = 0;
    self->rows[6].anmState = 0;
    self->rows[7].anmState = 0;
    self->menuOpen = 0;
    self->unk77C = -1;
}

/* 800906D0 size 0x28 proven: state or next state is 15 */
s32 RaceResultHud_IsFinished(RaceResultHud *self) {
    if (((s32) self->state == 0xF) || ((s32) self->nextState == 0xF)) {
        return 1;
    }
    return 0;
}

/* 800906F8 size 0x4EC proven: 3 open, 4 select, 5 decide, 6 cancel */
#pragma push
#pragma use_lmw_stmw off
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0 */
void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void SoundManager_Play(void *self, u32 sound, void *owner, s32 loop, s32 playParam, f32 volume, f32 pitch);

#pragma dont_inline off
#pragma inline_depth(8)
/* play from the start, or show the last frame of, one of the six animations of a button */
static inline void ResultHud_PlayButtonAnm(RaceResultHud *self, s32 button, s32 anm) {
    s32 index = button * 6 + anm;

    Anm_Restart(self->buttonAnm[0][index]);
    Model_SetAnim(self->buttonModel[button], Anm_GetObj(self->buttonAnm[0][index]));
}
static inline void ResultHud_EndButtonAnm(RaceResultHud *self, s32 button, s32 anm) {
    s32 index = button * 6 + anm;

    Anm_SetFrame(self->buttonAnm[0][index], self->buttonAnm[0][index]->maxFrame - 1);
    Model_SetAnim(self->buttonModel[button], Anm_GetObj(self->buttonAnm[0][index]));
}
/* the same for the button under the cursor */
static inline void ResultHud_PlayCursorAnm(RaceResultHud *self, s32 anm) {
    s32 index = self->cursor * 6 + anm;

    Anm_Restart(self->buttonAnm[0][index]);
    Model_SetAnim(self->buttonModel[self->cursor], Anm_GetObj(self->buttonAnm[0][index]));
}

/* 3 open the menu, 4 move the cursor to button, 5 choose button, 6 choose button with another sound, else close */
void RaceResultHud_SetMenuState(RaceResultHud *self, s32 button, s32 state) {
    s32 i;

    switch (state) {
    /* Open: the given button looks selected, the others normal. Animations 0 and 1 = selected, 2 and 3 = normal, 4 and 5 = pressed. */
    case 3:
        self->menuOpen = 1;
        self->unk77C = -1;
        self->cursor = 0;
        for (i = 0; i < 4; i++) {
            if (self->buttonModel[i] != NULL) {
                if (button == i) {
                    ResultHud_PlayButtonAnm(self, i, 0);
                    ResultHud_PlayButtonAnm(self, i, 1);
                } else {
                    ResultHud_EndButtonAnm(self, i, 2);
                    ResultHud_EndButtonAnm(self, i, 3);
                }
            }
        }
        break;
    /* Move: the old button becomes normal, the new one selected, with the cursor sound. */
    case 4:
        if (self->cursor != button && self->buttonModel[button] != NULL) {
            if (self->cursor >= 0) {
                ResultHud_PlayCursorAnm(self, 2);
                ResultHud_PlayCursorAnm(self, 3);
            }
            ResultHud_PlayButtonAnm(self, button, 0);
            ResultHud_PlayButtonAnm(self, button, 1);
            self->cursor = button;
            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    /* Choose: pressed animation and confirm sound. */
    case 5:
        if (self->cursor != button && self->buttonModel[button] != NULL && self->cursor >= 0) {
            ResultHud_PlayCursorAnm(self, 2);
            ResultHud_PlayCursorAnm(self, 3);
        }
        ResultHud_PlayButtonAnm(self, button, 4);
        ResultHud_PlayButtonAnm(self, button, 5);
        self->cursor = button;
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        break;
    /* Choose with another sound (used for 'race again'); all else is the same as 5. */
    case 6:
        if (self->cursor != button && self->buttonModel[button] != NULL && self->cursor >= 0) {
            ResultHud_PlayCursorAnm(self, 2);
            ResultHud_PlayCursorAnm(self, 3);
        }
        ResultHud_PlayButtonAnm(self, button, 4);
        ResultHud_PlayButtonAnm(self, button, 5);
        self->cursor = button;
        SoundManager_Play(gSoundManager, 0x4FF, 0, 0, 0, lbl_803B2FA8, 1.0f);
        break;
    default:
        self->menuOpen = 0;
        break;
    }
}
#pragma pop
