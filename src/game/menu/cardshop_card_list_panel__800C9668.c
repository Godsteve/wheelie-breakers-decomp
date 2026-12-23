/* game/menu/cardshop_card_list_panel__800C9668.c: __sinit_card_list_panel. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9668 size 0x50 guess: static init of table lbl_802A6AD0, no callers | live: ran only where expected */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
static inline void VEC3_Set(VEC3 *self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
extern "C" {
static VEC3 sDestinyMarkOffset;
static VEC3 sNewMarkOffset;
static VEC3 sSelectOffset;

/* Static constructor of the file: places of the marks. The Destiny Draw and NEW marks are relative to the card
 * picture, the third one (Sold Out) to the row of the list. */
void __sinit_card_list_panel(void) {
    VEC3_Set(&sDestinyMarkOffset, 0.0f, 3.0f, 0.0f);
    VEC3_Set(&sNewMarkOffset, 0.0f, 2.0f, -10.0f);
    VEC3_Set(&sSelectOffset, 0.0f, 5.0f, 0.0f);
}
}
#pragma cplusplus reset
