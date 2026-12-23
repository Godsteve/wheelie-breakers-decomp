/* game/menu/story_gp_over_task__800F4D24.c: CGPOverView_Draw. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4D24 size 0x130 tested: camera setup and draw | live: off: nothing on the screen */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *modelScale);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct OverView {
    /* 0x0 */ CTextPaneSet *paneSets;
    /* 0x4 */ void *models[3];
    /* 0x10 */ void *posModels[3];
    /* 0x1C */ void *anms[2];
    /* 0x24 */ Vec3f pos[3];
    /* 0x48 */ u8 unk48_[0x14];
    /* 0x5C */ s32 visible;
    /* 0x60 */ s32 textIndex;
    /* 0x64 */ const char *text[33];  /* [0] title, [1..16] first line, [17..32] second line */
    /* 0xE8 */ f32 scaleX;
} OverView;

typedef struct PaneNames {
    const char *name[2];
} PaneNames;

extern const PaneNames lbl_803B4BA0; /* "font_18_C_a", "font_18_L_a" */

CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);

/* Draws the lost race window: the three pictures and two texts for the chosen character. Does nothing while the
 * view is hidden. layer is the scene layer the models are added to. */
void CGPOverView_Draw(OverView *self, void *layer) {
    s32 i;

    if (self->visible) {
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        for (i = 0; i < 3; i++) {
            Vec3f scale;

            /* build the matrix from position and width scale */
            Mtx34_SetTrans(&mtx, &self->pos[i]);
            scale.x = self->scaleX;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            Model_DrawMtx(self->models[i], layer, &mtx, NULL);
        }
        {
            /* texts 1-16 and 17-32 are two lists with one entry per character */
            PaneNames paneNames = lbl_803B4BA0;

            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[1], paneNames.name[0]), self->text[self->textIndex + 1], 1, -1);
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[1], paneNames.name[1]), self->text[self->textIndex + 17], 1, -1);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
