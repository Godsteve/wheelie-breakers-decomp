typedef struct PauseButton {
    /* 0x0 */ void *anms[6];  /* index 4: decide animation */
} PauseButton;

typedef struct PauseMenu {
    /* 0x0 */ u8 unk0_[0x5C];
    /* 0x5C */ void *models[5];
    /* 0x70 */ PauseButton buttons[4];
    /* 0xD0 */ s32 pauseType;
    /* 0xD4 */ s32 retryType;
    /* 0xD8 */ s32 mode;  /* 0 pause, 1 result */
    /* 0xDC */ u8 unkDC_[0x4];
    /* 0xE0 */ s32 state;
    /* 0xE4 */ s32 cursor;
    /* 0xE8 */ u8 unkE8_[0xC];
    /* 0xF4 */ s32 result;
} PauseMenu;

extern s32 sPauseMenuResults[][4];
extern s32 sRetryMenuResults[][4];
void CRacePauseMenu_ExecPause(PauseMenu *self);
void CRacePauseMenu_ExecResult(PauseMenu *self);
s32 Anm_IsEnd(void *self);
void Anm_UpdateFrame(void *self);

/* Runs one frame of the menu during or after a race. mode 0 = pause menu, 1 = menu after the race. When the
 * button animation has ended, the result of the chosen entry is stored for the race. */
void CRacePauseMenu_Update(PauseMenu *self) {
    s32 i;

    /* read the buttons */
    switch (self->mode) {
    case 0:
        CRacePauseMenu_ExecPause(self);
        break;
    case 1:
        CRacePauseMenu_ExecResult(self);
        break;
    }
    /* state 4: an entry was chosen, wait for its animation */
    if (self->state == 4) {
        s32 isEnd = 1;
        s32 cursor = self->cursor;

        if (cursor >= 0 && self->models[cursor] != NULL) {
            isEnd = Anm_IsEnd(self->buttons[cursor].anms[4]);
        }
        if (isEnd) {
            if (self->mode == 0) {
                /* a table tells what each entry means */
                self->result = sPauseMenuResults[self->pauseType][self->cursor];
            } else {
                self->result = sRetryMenuResults[self->retryType][self->cursor];
            }
            /* 5 = finished */
            self->state = 5;
        }
    }
    /* move all animations on while something is visible */
    if (self->state == 1 || self->state == 2 || self->state == 3 || self->state == 4) {
        for (i = 0; i < 24; i++) {
            if (self->buttons[0].anms[i] != NULL) {
                Anm_UpdateFrame(self->buttons[0].anms[i]);
            }
        }
    }
}
