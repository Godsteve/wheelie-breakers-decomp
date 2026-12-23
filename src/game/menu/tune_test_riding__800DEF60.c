/* game/menu/tune_test_riding__800DEF60.c: CTestRidingView_Draw. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DEF60 size 0x2A0 proven: draws parts and course picture */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

/* a model with the text pane that gives its place and its animations */
typedef struct ViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ VEC3 *pos;
    /* 0x8 */ void **anims;
    /* 0xC */ s32 animCount;
} ViewPart; /* size 0x10 */

typedef struct TestRidingView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[2];
    /* 0x28 */ void *frameAnm;
    /* 0x2C */ CButtonGuide *buttonGuide;
    /* 0x30 */ CTextPaneSet *panes;
    /* 0x34 */ void *courseModel;
    /* 0x38 */ VEC3 *coursePos;
    /* 0x3C */ u8 unk3C[0xC];
    /* 0x48 */ const char *courseName;
    /* 0x4C */ u8 unk4C[4];
    /* 0x50 */ VEC3 scale;
    /* 0x5C */ void *res;
    /* 0x60 */ void *newMark;
    /* 0x64 */ u8 courseIsNew;
} TestRidingView; /* size 0x68 */

extern "C" {
extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern const char lbl_802581B4[]; /* pooled strings, "Model612" at 0xD */
extern const VEC3 lbl_802A6CC0; /* offset of the NEW mark from its pane */

void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void *memcpy(void *dst, const void *src, u32 size);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);
void CNewMark_SetPos(void *self, const VEC3 *pos);
void CNewMark_Draw(void *self);

/* Draws the test ride view: course button and arrows, course picture, course name, button guide and the NEW
 * mark for a new course. */
void CTestRidingView_Draw(TestRidingView *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34 mtx;
    s32 x, y, width, height;
    s32 centerX;
    s32 i;

    Mtx34_ctor(&mtx);
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    /* on a wide screen the distance from the middle is squeezed */
    centerX = (x + width) / 2;
    /* course button and arrows */
    for (i = 0; i < 2; i++) {
        ViewPart *part = &self->parts[i];

        if (part->pos != NULL) {
            VEC3 pos;

            memcpy(&pos, part->pos, sizeof(pos));
            if (g_graphics->widescreen) {
                pos.x = self->scale.x * (pos.x - centerX) + centerX;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(part->model, layer, &mtx, NULL);
        }
    }
    /* picture of the course */
    if (self->coursePos != NULL) {
        VEC3 pos;

        memcpy(&pos, self->coursePos, sizeof(pos));
        if (g_graphics->widescreen) {
            pos.x = self->scale.x * (pos.x - centerX) + centerX;
        }
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->courseModel, layer, &mtx, NULL);
    }
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->panes[1], lbl_802581B4 + 0xD), self->courseName, 0, -1);
    CButtonGuide_Draw(self->buttonGuide);
    /* NEW mark, moved a little from the position of pane set 1 */
    if (self->courseIsNew == 1) {
        VEC3 pos;

        memcpy(&pos, &self->panes[1].pos, sizeof(pos));
        pos += lbl_802A6CC0;
        if (g_graphics->widescreen) {
            pos.x = self->scale.x * (pos.x - centerX) + centerX;
        }
        CNewMark_SetPos(self->newMark, &pos);
        CNewMark_Draw(self->newMark);
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
