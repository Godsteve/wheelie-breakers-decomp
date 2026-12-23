/* game/story/menu_storytitleview__800BF0D0.c: StoryTitleView_Draw. Belongs to game/story/menu_storytitleview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BF0D0 size 0xDC tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
#include "wb/story.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
extern void *gFontMgr;
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *self);
typedef struct SaveSlot {
    u8 unk0[0x98A];
    s16 stage;              /* 0x98A */
} SaveSlot;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);

typedef struct TitleView {
    void *models[27];       /* 0x000: 0 is the frame, then one per stage */
    StoryVec3 pos[18];      /* 0x06C */
    u8 unk144[4];
    s32 visible;            /* 0x148 */
    u8 unk14C[0xD8];
    f32 wideScale;          /* 0x224 */
} TitleView;

/* Draws the title screen: the background and the title picture of the present stage. */
void StoryTitleView_Draw(TitleView *self, void *layer) {
    s32 stage = GameData_GetActiveSlot(gGameData)->stage;

    if (self->visible) {
        Mtx34 mtx;
        StoryVec3 scale;

        Mtx34_ctor(&mtx);
        /* Model 0 is the background; it is not narrowed on a 16:9 picture. */
        Mtx34_SetTrans(&mtx, &self->pos[0]);
        Model_DrawMtx(self->models[0], layer, &mtx, NULL);
        /* Models 1 to 12 are the titles of the stages. */
        Mtx34_SetTrans(&mtx, &self->pos[stage + 1]);
        scale.x = self->wideScale;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Mtx34_Scale(&mtx, &scale);
        Model_DrawMtx(self->models[stage + 1], layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}
