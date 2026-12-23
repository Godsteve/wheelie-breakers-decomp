/* game/menu/race_race_pause_menu__800EA818.c: CRacePauseMenu_SetState. Belongs to game/menu/race_race_pause_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800EA818 size 0x5C8 proven: switch over 10 states with anims */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

typedef struct PauseMenu {
    /* 0x000 */ u8 unk0[0x5C];
    /* 0x05C */ void *buttonModels[5];
    /* 0x070 */ Anm *anms[4 * 6];   /* per button two each for selected, deselected and decide */
    /* 0x0D0 */ u8 unkD0[0x10];
    /* 0x0E0 */ s32 state;
    /* 0x0E4 */ s32 cursor;
    /* 0x0E8 */ u8 unkE8[0xC];
    /* 0x0F4 */ s32 result;
} PauseMenu;

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void SoundManager_Play(void *self, u32 soundId, s32 *handle, s32 loop, s32 a, f32 volume, f32 pitch);

#define PlayAnim(self, button, index) do { s32 anm = index; Anm_Restart(self->anms[anm]); Model_SetAnim(self->buttonModels[button], Anm_GetObj(self->anms[anm])); } while (0)
#define EndAnim(self, button, index) do { s32 anm = index; Anm_SetFrame(self->anms[anm], self->anms[anm]->length - 1); Model_SetAnim(self->buttonModels[button], Anm_GetObj(self->anms[anm])); } while (0)
static inline void PlaySound(s32 soundId) {
    SoundManager_Play(gSoundManager, soundId, NULL, 0, 0, lbl_803B2FA8, 1.0f);
}

/* Carries out an action of the pause menu and sets the new state. action: 0 hide, 1 open, 2 move the cursor, 3
 * choose, 4 cancel, 5 open help, 6 close help, 7 open help without the menu, 8 close that help, 9 choose with
 * another sound. state: 0 hidden, 1 menu, 2 and 3 help pages, 4 button animation, 5 finished. */
void CRacePauseMenu_SetState(PauseMenu *self, s32 cursor, u32 action) {
    s32 i;

    switch (action) {
    case 0:
        self->state = 0;
        break;
    case 1:
        self->state = 1;
        /* -1 = nothing chosen yet */
        self->result = -1;
        for (i = 0; i < 4; i++) {
            if (self->buttonModels[i] != NULL) {
                /* each entry has six animations: 0 and 1 chosen, 2 and 3 not chosen, 4 and 5 pressed */
                if (cursor == i) {
                    PlayAnim(self, i, i * 6 + 0);
                    PlayAnim(self, i, i * 6 + 1);
                } else {
                    EndAnim(self, i, i * 6 + 2);
                    EndAnim(self, i, i * 6 + 3);
                }
            }
        }
        self->cursor = cursor;
        break;
    case 2:
        /* old entry goes back, new entry is highlighted */
        if (self->cursor != cursor && self->buttonModels[cursor] != NULL) {
            if (self->cursor >= 0) {
                PlayAnim(self, self->cursor, self->cursor * 6 + 2);
                PlayAnim(self, self->cursor, self->cursor * 6 + 3);
            }
            PlayAnim(self, cursor, cursor * 6 + 0);
            PlayAnim(self, cursor, cursor * 6 + 1);
            self->cursor = cursor;
            PlaySound(0x4FB);
        }
        break;
    case 3:
        /* the pressed animation plays; Update stores the result at its end */
        self->state = 4;
        if (self->cursor != cursor && self->buttonModels[cursor] != NULL && self->cursor >= 0) {
            PlayAnim(self, self->cursor, self->cursor * 6 + 2);
            PlayAnim(self, self->cursor, self->cursor * 6 + 3);
        }
        PlayAnim(self, cursor, cursor * 6 + 4);
        PlayAnim(self, cursor, cursor * 6 + 5);
        self->cursor = cursor;
        PlaySound(0x4FC);
        break;
    /* cancel */
    case 4:
        self->state = 5;
        PlaySound(0x4F9);
        break;
    /* help page from the menu */
    case 5:
        self->state = 2;
        PlaySound(0x4FC);
        break;
    case 6:
        self->state = 1;
        self->result = -1;
        PlaySound(0x4F9);
        break;
    /* help page without the menu */
    case 7:
        self->state = 3;
        self->result = -1;
        break;
    case 8:
        self->state = 5;
        self->result = 0;
        PlaySound(0x4FC);
        break;
    /* like action 3 with sound 0x4FF */
    case 9:
        self->state = 4;
        if (self->cursor != cursor && self->buttonModels[cursor] != NULL && self->cursor >= 0) {
            PlayAnim(self, self->cursor, self->cursor * 6 + 2);
            PlayAnim(self, self->cursor, self->cursor * 6 + 3);
        }
        PlayAnim(self, cursor, cursor * 6 + 4);
        PlayAnim(self, cursor, cursor * 6 + 5);
        self->cursor = cursor;
        PlaySound(0x4FF);
        break;
    }
}
