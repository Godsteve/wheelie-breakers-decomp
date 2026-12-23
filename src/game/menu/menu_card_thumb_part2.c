/* game/menu/menu_card_thumb_part2.c  0x800D1B64-0x800D1BCC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_GetObj(void *anim);
void CCardThumb_SetFlag1E(CCardThumb *self, s8 arg1);
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos);
void CCardThumb_SetSize(CCardThumb *self, u32 size);
void Model_SetAnim(void *model, void *animObj);
void *memcpy(void *dst, const void *src, u32 size);

/* 800D1B64 size 0xC proven: copies vec3 to +4 */
/* Places a card thumbnail: copies the new position over the stored one. */
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos) {
    memcpy(&self->pos, pos, sizeof(Vec3f));
}

/* 800D1B70 size 0x54 tested: binds one of 4 anims e_cd_01..04 | live: called 0..3: four sizes of the card picture; 4 is ignored */
/* Chooses the size of the card picture by playing one of four animations: 0 and 1 small, 2 medium, 3 large.
 * Size 4 and above are ignored. */
void CCardThumb_SetSize(CCardThumb *self, u32 size) {
    if (size < 5 && size != 4) {
        Model_SetAnim(self->model, Anm_GetObj(self->anims[(u8)size]));
    }
}

/* 800D1BC4 size 0x8 guess: writes byte +1e | live: ran only where expected */
void CCardThumb_SetFlag1E(CCardThumb *self, s8 arg1) {
    self->unk1E = (u8) arg1;
}
