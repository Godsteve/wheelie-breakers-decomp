/* game/menu/menu_card_info_window__800CFFA4.c: CCardInfoWindow_Draw. Belongs to game/menu/menu_card_info_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800CFFA4 size 0x224 tested: draws models, thumb, texts, button | live: off: window gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct WindowModel {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    u8 isVisible;               /* 0x10 */
} WindowModel; /* size 0x14 */
typedef struct WindowPart {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    s32 unk10;
    void **anims;               /* 0x14 */
    s32 animCount;              /* 0x18 */
} WindowPart; /* size 0x1C */
typedef struct InfoWindow {
    WindowModel models[3];      /* 0x000 */
    CCardThumb *thumbs[126];    /* 0x03C one picture per card */
    CCardThumb *thumb;          /* 0x234 the shown card */
    s32 unk238;
    s32 unk23C;
    const char *title;          /* 0x240 */
    s32 unk244;
    CTextPaneSet *panes;        /* 0x248 */
    WindowPart parts[3];        /* 0x24C */
    CTextPaneSet *textPane;     /* 0x2A0 */
    u8 unk2A4[0x10];
    VEC3 scale;                 /* 0x2B4 */
    CButtonGuide *buttonGuide;  /* 0x2C0 */
    CTextPaneSet *guidePane;    /* 0x2C4 */
    CNewMark *newMark;          /* 0x2C8 */
    u8 isNew;                   /* 0x2CC */
    u8 unk2CD[3];
    void *res;                  /* 0x2D0 */
} InfoWindow;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, VEC3 *scale);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
extern void *gMenuData;
extern const VEC3 lbl_802A6C88; /* offset of the new mark from the text pane */
void *memcpy(void *dst, const void *src, u32 size);
u32 CCardInfoWindow_WaitLoad(InfoWindow *self);
void CCardInfoWindow_DrawText(InfoWindow *self);
void CCardThumb_Draw(CCardThumb *self);
void MenuData_SetTitle(void *self, const char *title);
void CButtonGuide_Draw(CButtonGuide *self);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);

/* Draws the Card Details page once its files are loaded: window models, card picture, texts, screen title,
 * button guide and, for a new card, the NEW mark. */
void CCardInfoWindow_Draw(InfoWindow *self) {
    if (CCardInfoWindow_WaitLoad(self) == 1) {
        s32 x;
        s32 y;
        s32 width;
        s32 height;
        s32 centre;
        void *layer;
        Mtx34 mtx;
        s32 i;

        /* the middle of the screen is needed to squeeze the x positions on a wide screen */
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        centre = (x + width) / 2;
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34_ctor(&mtx);
        /* window models that are switched on */
        for (i = 0; i < 3; i++) {
            if (self->models[i].isVisible) {
                VEC3 pos;

                memcpy(&pos, &self->models[i].pos, sizeof(pos));
                if (g_graphics->isWide) {
                    pos.x = self->scale.x * (pos.x - centre) + centre;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->models[i].model, layer, &mtx, NULL);
            }
        }
        /* card picture and texts */
        CCardThumb_Draw(self->thumb);
        CCardInfoWindow_DrawText(self);
        if (self->title != NULL) {
            MenuData_SetTitle(gMenuData, self->title);
        }
        CButtonGuide_Draw(self->buttonGuide);
        /* NEW mark, moved a little from the position of pane 3 */
        if (self->isNew) {
            VEC3 pos;

            memcpy(&pos, &self->panes[3].pos, sizeof(pos));
            pos += lbl_802A6C88;
            if (g_graphics->isWide) {
                pos.x = self->scale.x * (pos.x - centre) + centre;
            }
            CNewMark_SetPos(self->newMark, &pos);
            CNewMark_Draw(self->newMark);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
