/* game/menu/cardshop_card_shop.c  0x800C9AB0-0x800C9BAC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardShop_InitMembers(CCardShop *self);
void CCardShop_Release(CCardShop *self);
CCardShop *CCardShop_ctor(CCardShop *self);
s32 CCardShop_dtor(CCardShop *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800C9AB0 size 0x30 tested: 0x60 object owned by CCardShopTask +18 | live: off: fields keep 4C */
CCardShop *CCardShop_ctor(CCardShop *self) {
    CCardShop_InitMembers(self);
    return self;
}

/* 800C9AE0 size 0x54 tested: called from CCardShopTask dtor | live: off: object not taken apart */
s32 CCardShop_dtor(CCardShop *self, s32 arg1) {
    if (self != NULL) {
        CCardShop_Release(self);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 800C9B34 size 0x78 proven: zeroes members, sets 0.75 widescreen scale */
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;

/* Sets all fields of the shop to empty and the scale for the shape of the picture. */
void CCardShop_InitMembers(CCardShop *self) {
    self->panel = NULL;
    self->detail = NULL;
    self->dialog = NULL;
    self->menuCommon = NULL;
    self->money = 0;
    self->done = 0;
    self->state = 0;
    self->cardSet = NULL;
    self->scrollList = NULL;
    self->tab = 0;
    self->dialogCursor = 0;
    self->res = NULL;
    self->unk3C[0] = NULL;
    self->unk3C[1] = NULL;
    /* On a 16:9 picture everything is narrowed to 75 percent. */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
