typedef struct RaceMapHud {
    /* 0x00 */ u8 unk0[0x50];
    /* 0x50 */ void *numberModels[4][2];
    /* 0x70 */ u8 unk70[0x3C];
    /* 0xAC */ void *numberAnims[4][2];
    /* 0xCC */ u8 unkCC[0x30];
    /* 0xFC */ s32 playerNo;
} RaceMapHud;

void Anm_SetFrame(void *anim, f32 frame);
void *Anm_GetObj(void *anim);
void Model_SetAnim(void *model, void *animObj);

/* Sets the number of laps on the lap display of all four players. At most 9 is shown; a negative number hides
 * the display. The parameter and the field playerNo hold this number of laps, in spite of their name. */
void CRaceMapHud_SetLapCount(RaceMapHud *self, s32 playerNo) {
    s32 i;

    self->playerNo = playerNo;
    if (playerNo < 0) {
        return;
    }
    if (playerNo > 9) {
        self->playerNo = 9;
    }
    for (i = 0; i < 4; i++) {
        if (self->numberModels[i][0] != NULL) {
            /* the frame of the animation is the digit */
            Anm_SetFrame(self->numberAnims[i][0], self->playerNo);
            Model_SetAnim(self->numberModels[i][0], Anm_GetObj(self->numberAnims[i][0]));
        }
    }
}
