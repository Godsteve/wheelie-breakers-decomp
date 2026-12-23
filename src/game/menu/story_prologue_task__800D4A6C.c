/* game/menu/story_prologue_task__800D4A6C.c: CPrologue_Draw. Belongs to game/menu/story_prologue_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D4A6C size 0x230 tested: draws scrolling text lines | live: off: prologue picture and text gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;


typedef struct PrologueLine {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 y;
    /* 0x0C */ s32 visible;
    /* 0x10 */ const char *text;
} PrologueLine; /* size 0x14 */

typedef struct Prologue {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ PrologueLine *lines;
    /* 0x08 */ s32 lineCount;
    /* 0x0C */ f32 lineSpace;
    /* 0x10 */ void *background;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ VEC3 pos;
    /* 0x24 */ VEC3 scale;
    /* 0x30 */ CTextPaneSet *panes;
} Prologue;

extern "C" {
extern void *g_sceneManager;
extern void *gFontMgr;

void *SceneManager_GetLayer(void *self, s32 layer);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 FontMgr_AddText(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
void FontMgr_PrintRightZ(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_GetNextLineY(void *self); /* y below the text that was drawn last */
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);

/* Draws the prologue: every paragraph that is on the screen, then the background. It also places each paragraph
 * below the one before and hides those that have left the top of the screen. */
void CPrologue_Draw(Prologue *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    void *fontMgr = gFontMgr;
    CTextPane *pane = CTextPaneSet_GetPane(self->panes, 0);

    if (pane != NULL) {
        s32 fontKind = pane->fontSize;

        for (s32 i = 0; i < self->lineCount; i++) {
            PrologueLine *line = &self->lines[i];
            const char *text = line->text;
            f32 y = line->y;
            f32 z;

            /* below the screen: this and all later paragraphs are not visible yet */
            if (y > 480.0f) {
                break;
            }
            /* drawing depth from the layout */
            z = (pane->pos.y - 20.0f) / 50.0f;
            if (line->visible) {
                /* 0 left, 1 right, 2 centred */
                switch (pane->align) {
                case 0:
                    FontMgr_AddText(fontMgr, 1, line->x, y, z, pane->scale.x, -1, fontKind, text);
                    break;
                case 1:
                    FontMgr_PrintRightZ(gFontMgr, 1, line->x, y, z, pane->scale.x, -1, fontKind, text);
                    break;
                case 2: {
                    f32 width = pane->scale.x;
                    f32 left = line->x - width / 2.0f;

                    FontMgr_PrintAlignedZ(fontMgr, 1, left, y, z, left + width, width, -1, fontKind, text);
                    break;
                }
                }
                /* the end of the paragraph is above the screen */
                if (FontMgr_GetNextLineY(fontMgr) < 0.0f) {
                    line->visible = 0;
                }
                /* the next paragraph starts where this one ended */
                if (i + 1 < self->lineCount) {
                    line = &self->lines[i + 1];
                    line->y = FontMgr_GetNextLineY(fontMgr);
                    line->y += self->lineSpace;
                }
            }
        }
    }
    Mtx34 mtx;

    /* background picture */
    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->background, layer, &mtx, NULL);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
