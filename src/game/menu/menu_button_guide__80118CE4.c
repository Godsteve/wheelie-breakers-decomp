/* game/menu/menu_button_guide__80118CE4.c: CButtonGuide_SetWide. Belongs to game/menu/menu_button_guide.c, kept apart because its declarations differ from its neighbours'. */
/* 80118CE4 size 0x74 proven: x scale 0.75 or 1 */
#include "wb/menu.h"

/* Sets the size of the button help: 3/4 as wide in widescreen, else normal. */
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide) {
    memset(&self->scale, 0, sizeof(Vec3f));
    if (isWide) {
        f32 width = 0.75f;
        self->scale.z = 1.0f;
        self->scale.x = width;
        self->scale.y = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
