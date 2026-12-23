#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
void RacerStatusHud_SetRacerStatusIcon(void *hud, s32 racerNo, s32 icon);
void RacerStatusHud_SetMonsterStatusIcon(void *hud, s32 racerNo, s32 icon);
void RacerStatusHud_SetSetCardIcon(void *hud, s32 racerNo, s32 slot, s32 icon);
void RacerStatusHud_SetHandCardIcon(void *hud, s32 racerNo, s32 slot, s32 icon);
void RacerStatusHud_SetUsedCard(void *hud, s32 racerNo, s32 frame);
static inline void *GetStatusHud(RaceHud *hud) {
    return hud->racerStatus;
}

/* Sends the icon requests collected this frame to the racer status list and clears them. */
void RaceManager_FlushHudStatus(RaceManager *self) {
    void *hud = GetStatusHud(self->hud);
    s32 racerCount = self->racerCount;
    s32 i;

    for (i = 0; i < racerCount; i++) {
        s32 k;
        s32 j;

        for (s32 bit = 0; bit < 27; bit++) {
            if ((1 << bit) & self->hudFlagsA[i]) {
                RacerStatusHud_SetRacerStatusIcon(hud, i, bit);
            }
            if ((1 << bit) & self->hudFlagsB[i]) {
                RacerStatusHud_SetMonsterStatusIcon(hud, i, bit);
            }
        }
        for (s32 j = 0; j < 3; j++) {
            for (s32 k = 0; k < 2; k++) {
                if ((1 << k) & self->hudSetCard[i][j]) {
                    RacerStatusHud_SetSetCardIcon(hud, i, j, k);
                }
            }
        }
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 2; k++) {
                if ((1 << k) & self->hudHand[i][j]) {
                    RacerStatusHud_SetHandCardIcon(hud, i, j, k);
                }
            }
        }
        RacerStatusHud_SetUsedCard(hud, i, self->hudValue[i]);
    }
    for (i = 0; i < racerCount; i++) {
        self->hudFlagsA[i] = 0;
        self->hudFlagsB[i] = 0;
        for (s32 j = 0; j < 3; j++) {
            self->hudSetCard[i][j] = 0;
        }
        for (s32 j = 0; j < 6; j++) {
            self->hudHand[i][j] = 0;
        }
    }
}
}
#pragma cplusplus reset
