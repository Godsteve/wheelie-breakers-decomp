/* game/menu/race_race_hud_ranking.c  0x800E52B4-0x800E54C8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E52B4 size 0x214 tested: clears 8x2 models and anims | live: one call from RaceHud_Init per race load; the object is the one that Create, Update, Draw and the dtor get later */
typedef struct TextRow { const char *text[8]; } TextRow;
typedef struct RankingHud {
    /* 0x0 */ TextRow rows[2];
    /* 0x40 */ void *res;
    /* 0x44 */ void *frameModel;
    /* 0x48 */ void *baseModel;
    /* 0x4C */ void *models[2][8];
    /* 0x8C */ void *anms[2][64];
    /* 0x28C */ void *blends[2][8];
    /* 0x2CC */ u8 unk2CC_[0x140];
    /* 0x40C */ const char *slotName[8];
    /* 0x42C */ const char *slotTime[8];
    /* 0x44C */ const char *racerName[16];
    /* 0x48C */ const char *racerTime[16];
    /* 0x4CC */ CTextPaneSet *framePanes;
    /* 0x4D0 */ CTextPaneSet *basePanes;
    /* 0x4D4 */ CTextPaneSet *slotPanes[8];
} RankingHud;

/* Constructor of the ranking display of the race HUD: clears all models, animations, names and text panes. */
RankingHud *RaceRankingHud_ctor(RankingHud *self) {
    s32 i;
    s32 j;
    s32 k;

    self->frameModel = NULL;
    self->baseModel = NULL;
    /* two sets of models with eight places; each place has eight animations */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            self->rows[i].text[j] = NULL;
            self->models[i][j] = NULL;
            self->blends[i][j] = NULL;
        }
        for (k = 0; k < 64; k++) {
            self->anms[i][k] = NULL;
        }
    }
    self->res = NULL;
    for (i = 0; i < 8; i++) {
        self->slotName[i] = NULL;
        /* slotTime and racerTime hold the names of the Duel Runners, not times */
        self->slotTime[i] = NULL;
        self->slotPanes[i] = NULL;
    }
    for (i = 0; i < 16; i++) {
        self->racerName[i] = NULL;
        self->racerTime[i] = NULL;
    }
    self->framePanes = NULL;
    self->basePanes = NULL;
    return self;
}
