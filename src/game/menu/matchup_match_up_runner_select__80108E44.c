/* game/menu/matchup_match_up_runner_select__80108E44.c: CMatchUpRunnerSelect_Release. Belongs to game/menu/matchup_match_up_runner_select.c, kept apart because its declarations differ from its neighbours'. */
/* 80108E44 size 0x14C proven: frees models, preview */
#include "wb/menu.h"

void *Anm_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *CButtonGuide_dtor(CButtonGuide *self, s32 mode);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));
void *CRidePreview_dtor(void *self, s32 mode);

typedef struct CMatchUpRunnerSelect {
    u8 unk0[8];
    CTextPaneSet *textPanes;
    u8 unkC[0x210];
    void *models[18];           /* 0x21C */
    void *models2[18];          /* 0x264 */
    void *cursorAnims[8];       /* 0x2AC */
    void *arrowAnims[4];        /* 0x2CC */
    u8 unk2DC[0xF0];
    void *preview;              /* 0x3CC */
    u8 unk3D0[8];
    CButtonGuide *guide;        /* 0x3D8 */
} CMatchUpRunnerSelect;

/* Frees everything the Duel Runner choice created: models, animations, text panes, button help and the 3D
 * preview. The screen object itself stays. */
void CMatchUpRunnerSelect_Release(CMatchUpRunnerSelect *self) {
    s32 i;

    /* pictures and the layout models that gave their places */
    for (i = 0; i < 18; i++) {
        if ((s32)self->models[i] != 0) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
        if ((s32)self->models2[i] != 0) {
            Model_dtor(self->models2[i], 1);
            self->models2[i] = NULL;
        }
    }
    for (i = 0; i < 4; i++) {
        /* controller number pictures */
        if ((s32)self->arrowAnims[i] != 0) {
            Anm_dtor(self->arrowAnims[i], 1);
            self->arrowAnims[i] = NULL;
        }
    }
    for (i = 0; i < 8; i++) {
        /* cursor animations, two per player */
        if ((s32)self->cursorAnims[i] != 0) {
            Anm_dtor(self->cursorAnims[i], 1);
            self->cursorAnims[i] = NULL;
        }
    }
    /* shared parts of the screen */
    if (self->textPanes != NULL) {
        __destroy_new_array(self->textPanes, CTextPaneSet_dtor);
        self->textPanes = NULL;
    }
    if (self->guide != NULL) {
        CButtonGuide_dtor(self->guide, 1);
        self->guide = NULL;
    }
    if (self->preview != NULL) {
        CRidePreview_dtor(self->preview, 1);
        self->preview = NULL;
    }
}
