/* game/story/menu_cardlistview__800C7D48.c: CardListView_Clear. Belongs to game/story/menu_cardlistview.c, kept apart because its declarations differ from its neighbours'. */
/* 800C7D48 size 0x114 tested: memsets all arrays, sets the widescreen scale at +DD4 | live: off: 100 words of the panel keep the fill value 4C, normally 0 */
#include "wb/story.h"

extern void *g_graphics;
void *memset(void *dst, s32 value, u32 size);

typedef struct CardListViewWork {
    void *models[109];    /* 0x000 */
    void *resources[7];   /* 0x1B4 */
    void *unk1D0[8];      /* 0x1D0 */
    u8 unk1F0[0xB20];     /* 0x1F0 */
    void *unkD10[26];     /* 0xD10 */
    s32 unkD78[4];        /* 0xD78 */
    void *unkD88[7];      /* 0xD88 */
    void *unkDA4[7];      /* 0xDA4 */
    s32 unkDC0[4];        /* 0xDC0 */
    u8 unkDD0;            /* 0xDD0 */
    u8 listKind;          /* 0xDD1 */
    s16 selected;         /* 0xDD2 */
    f32 scaleX;           /* 0xDD4 */
    f32 scaleY;           /* 0xDD8 */
    f32 scaleZ;           /* 0xDDC */
    s32 unkDE0;           /* 0xDE0 */
} CardListViewWork;

/* Clears all fields of the card list and sets the scale for the shape of the picture. listKind is stored for
 * later. No card is selected at first. */
void CardListView_Clear(CardListViewWork *self, s32 listKind) {
    memset(self->unkD88, 0, sizeof(self->unkD88));
    memset(self->unkDA4, 0, sizeof(self->unkDA4));
    memset(self->models, 0, sizeof(self->models));
    memset(self->resources, 0, sizeof(self->resources));
    memset(self->unk1F0, 0, sizeof(self->unk1F0));
    memset(self->unk1D0, 0, 0x18);
    memset(self->unkD78, 0, sizeof(self->unkD78));
    memset(self->unkDC0, 0, sizeof(self->unkDC0));
    memset(self->unkD10, 0, 0x60);
    self->unkDD0 = 0;
    self->selected = -1;
    self->unkDE0 = 0;
    self->listKind = listKind;
    /* On a 16:9 picture everything is narrowed to 75 percent. */
    if (M2C_FIELD(g_graphics, u8 *, 0x18) != 0) {
        self->scaleX = 0.75f;
        self->scaleZ = 1.0f;
        self->scaleY = 1.0f;
    } else {
        self->scaleX = self->scaleY = self->scaleZ = 1.0f;
    }
}
