/* game/menu/menu_card_detail_panel__8010E0B8.c: CCardDetailPanel_Init. Belongs to game/menu/menu_card_detail_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 8010E0B8 size 0xD8 proven: defaults and widescreen scale */
#include "wb/menu.h"

extern u8 *g_graphics;

/* Sets the start values of the small card box used in the shop and in deck lists: no models yet, distance of
 * the NEW mark from the card picture, and a width of 3/4 on wide screens. */
void CCardDetailPanel_Init(CCardDetailPanel *self) {
    self->unk84 = 0xFF;
    self->menuCommon = NULL;
    self->res = NULL;
    self->newMark = NULL;
    /* two frames, three icons and the text panes are empty */
    memset(&self->frameModel, 0, 0x20);
    memset(self->icons, 0, sizeof(self->icons));
    self->thumb = NULL;
    self->unk85 = 0;
    memset(&self->unk86_[2], 0, 0x40);
    /* distance of the NEW mark from the card picture */
    self->thumbOffset.x = -20.0f;
    self->thumbOffset.y = 2.0f;
    self->thumbOffset.z = -80.0f;
    /* byte 0x18 = wide screen */
    if (g_graphics[0x18] != 0) {
        self->scale.x = 0.75f;
        self->scale.z = 1.0f;
        self->scale.y = 1.0f;
        self->thumbOffset.x *= self->scale.x;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
