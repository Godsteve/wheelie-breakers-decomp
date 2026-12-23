/* game/story/menu_menubaseview__800ABBFC.c: MenuBaseView_Draw. Belongs to game/story/menu_menubaseview.c, kept apart because its declarations differ from its neighbours'. */
/* 800ABBFC size 0x268 tested: draws the models, then texts, button guide; title bar and scrolling help; class name invented | live: off: this part of the picture vanishes */
#include "wb/story.h"

extern void *g_sceneManager;
extern void *gFontMgr;

typedef struct GraphicsWidth {
    u8 unk0[0x1A];
    u16 width; /* 0x1A */
} GraphicsWidth;
extern GraphicsWidth *g_graphics;

typedef struct MenuBaseView {
    void *models[6]; /* 0x000 */
    StoryVec3 modelPos[3]; /* 0x018 */
    StoryVec3 textPos[3]; /* 0x03C */
    StoryVec3 textSize[3]; /* 0x060 */
    u8 unk84[0x28];
    u8 showHelp; /* 0x0AC */
    u8 unkAD[0x3];
    const char *title; /* 0x0B0 */
    const char *helpText; /* 0x0B4 */
    u8 unkB8[0x6];
    u8 scrollHelp; /* 0x0BE: the help line is wider than the screen */
    u8 unkBF[0x1];
    f32 helpOffset; /* 0x0C0 */
    f32 helpWidth; /* 0x0C4 */
    u8 unkC8[0x4];
    f32 wideScale; /* 0x0CC */
} MenuBaseView;

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void *SceneManager_GetLayer(void *self, s32 layer);

/* Draws the menu frame with the title and the help line. A help text that is wider than the screen is printed
 * at a moving place, a short one is centred. */
void MenuBaseView_Draw(MenuBaseView *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 1);
    f32 mtx[3][4];
    StoryVec3 scale;

    Mtx34_ctor(mtx);
    for (s32 i = 0; i < 3; i++) {
        Mtx34_SetTrans(mtx, &self->modelPos[i]);
        scale.x = self->wideScale;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Mtx34_Scale(mtx, &scale);
        /* Title bar; not drawn without a title. */
        if (i == 2) {
            if (self->title != NULL) {
                f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + self->textSize[i].x, 0.0f, -1, 2,
                                     self->title);
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
            }
        /* Help bar, on layer 18. */
        } else if (i == 1) {
            if (self->showHelp) {
                Model_DrawMtx(self->models[i], SceneManager_GetLayer(g_sceneManager, 18), mtx, NULL);
                if (self->helpText != NULL) {
                    /* This first print is fully transparent. It only measures where the text ends. */
                    self->helpWidth = FontMgr_Print(gFontMgr, 0, self->helpOffset + self->textPos[i].x, self->textPos[i].z,
                                                    0.0f, 0xFFFFFF00, 0, self->helpText);
                    if (self->helpWidth >= g_graphics->width) {
                        self->scrollHelp = 1;
                    }
                    /* Too long: print it at the scroll position. Else centre it on the screen. */
                    if (self->scrollHelp) {
                        self->helpWidth = FontMgr_Print(gFontMgr, 0, self->helpOffset + self->textPos[i].x,
                                                        self->textPos[i].z, 0.0f, -1, 0, self->helpText);
                    } else {
                        FontMgr_PrintAligned(gFontMgr, 0, 0.0f, self->textPos[i].z, 640.0f, 0.0f, -1, 0, self->helpText);
                    }
                }
            }
            layer = SceneManager_GetLayer(g_sceneManager, 1);
        } else {
            Model_DrawMtx(self->models[i], layer, mtx, NULL);
        }
    }
    Mtx34_dtor(mtx, -1);
}
}
#pragma cplusplus reset
