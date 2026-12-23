/* game/menu/menu_deck_view__800D1F1C.c: CDeckView_Create. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D1F1C size 0xB8 tested: opens menu archive, panes, models | live: off: models and panes missing, list does not open */
#include "wb/menu.h"

typedef struct DeckView {
    /* 0x0000 */ void *menuData;
    /* 0x0004 */ u8 unk4[0x33B5];
    /* 0x33B9 */ u8 mode;
    /* 0x33BA */ u8 unk33BA[0xA];
    /* 0x33C4 */ Vec3f scale;
    /* 0x33D0 */ void *res;
} DeckView;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *file);
void *MenuData_GetFile(void *self, s32 index);

/* Prepares the deck view: sets the drawing scale (x is 0.75 on a wide screen), opens the layout archive and
 * creates the text panes and models. */
void CDeckView_Create(DeckView *self) {
    void *res;

    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    self->mode = 0;
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(self->menuData, 0));
    }
    self->res = res;
    CDeckView_CreatePanes(self);
    CDeckView_CreateModels(self);
}
