/* game/menu/race_race_hud_ranking__800E54C8.c: RaceRankingHud_dtor. Belongs to game/menu/race_race_hud_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 800E54C8 size 0x1B8 tested: frees models and anims | live: one call from RaceHud_dtor when the race is left with Exit, on the object that Update and Draw got each frame, with delete flag 1; never at any other time */
#include "wb/menu.h"

typedef struct RankingHud {
    /* 0x0 */ void *text[2][8];
    /* 0x40 */ void *res;
    /* 0x44 */ void *frameModel;
    /* 0x48 */ void *baseModel;
    /* 0x4C */ void *models[2][8];
    /* 0x8C */ void *anms[2][64];
    /* 0x28C */ void *blends[2][8];
    /* 0x2CC */ u8 unk2CC_[0x200];
    /* 0x4CC */ CTextPaneSet *panes4CC;
    /* 0x4D0 */ CTextPaneSet *panes4D0;
    /* 0x4D4 */ CTextPaneSet *slotPanes[8];
} RankingHud;

void operator_delete_array(void *p);

/* Destructor of the ranking display: frees the two plates, both sets of eight place models with their files and
 * animations, the archive and the text panes. destroy > 0 also frees the object itself. */
void *RaceRankingHud_dtor(RankingHud *self, s32 destroy) {
    s32 i;
    s32 j;

    if (self != NULL) {
        if (self->frameModel != NULL) {
            Model_dtor(self->frameModel, 1);
            self->frameModel = NULL;
        }
        if (self->baseModel != NULL) {
            Model_dtor(self->baseModel, 1);
            self->baseModel = NULL;
        }
        /* two sets of models with eight places */
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                /* this is the copy of the model file of this place */
                if (self->text[i][j] != NULL) {
                    operator_delete_array(self->text[i][j]);
                    self->text[i][j] = NULL;
                }
                if (self->models[i][j] != NULL) {
                    Model_dtor(self->models[i][j], 1);
                    self->models[i][j] = NULL;
                }
                if (self->blends[i][j] != NULL) {
                    AnmBlend_dtor(self->blends[i][j], 1);
                    self->blends[i][j] = NULL;
                }
            }
            /* eight animations for each of the eight places */
            for (j = 0; j < 64; j++) {
                if (self->anms[i][j] != NULL) {
                    Anm_dtor(self->anms[i][j], 1);
                    self->anms[i][j] = NULL;
                }
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        for (i = 0; i < 8; i++) {
            /* text panes of the places and of the two plates */
            if (self->slotPanes[i] != NULL) {
                CTextPaneSet_dtor(self->slotPanes[i], 1);
                self->slotPanes[i] = NULL;
            }
        }
        if (self->panes4CC != NULL) {
            CTextPaneSet_dtor(self->panes4CC, 1);
            self->panes4CC = NULL;
        }
        if (self->panes4D0 != NULL) {
            CTextPaneSet_dtor(self->panes4D0, 1);
            self->panes4D0 = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
