/* game/menu/menu_deck_view.c  0x800D1BCC-0x800D1C80. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D1BCC size 0xB4 tested: 25 card slots, cleared members | live: off: 3300 words keep 4C */
typedef struct DeckCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;          /* 0x1FC */
} DeckCard; /* size 0x200 */
typedef struct DeckPart {
    void *model;
    u8 unk4[0xC];
} DeckPart; /* size 0x10 */
typedef struct DeckButton {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
    void *anims[6];             /* 0x10 */
} DeckButton; /* size 0x28 */
typedef struct DeckView {
    void *menuData;             /* 0x0000 */
    DeckCard cards[25];         /* 0x0004 */
    DeckButton buttons[6];      /* 0x3204 */
    DeckPart parts[3];          /* 0x32F4 */
    void *cursorModel;          /* 0x3324 */
    u8 unk3328[0xC];
    void *cursorAnim;           /* 0x3334 */
    void *setModel;             /* 0x3338 */
    void *setAnim;              /* 0x333C */
    void *kindModels[25];       /* 0x3340 */
    CTextPaneSet *panes;        /* 0x33A4 */
    CTextPaneSet *buttonPanes;  /* 0x33A8 */
    s32 unk33AC;
    s32 unk33B0;
    void *detailPanel;          /* 0x33B4 */
    u8 unk33B8;
    u8 mode;                    /* 0x33B9 */
    u8 unk33BA;
    u8 selectedButton;          /* 0x33BB */
    void *recipe;               /* 0x33BC */
    u8 unk33C0;
    s16 destinyCard;            /* 0x33C2 */
    Vec3f scale;                /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    void *buttonGuide;          /* 0x33D4 */
    void *buttonGuide2;         /* 0x33D8 */
    void *newMarks[6];          /* 0x33DC */
} DeckView;
extern void *gMenuData;
void *memset(void *dst, s32 value, u32 size);

/* Constructor of the deck view (the grid with the cards of a deck and the list of six recipe buttons): clears
 * all pointers and part lists. */
DeckView *CDeckView_ctor(DeckView *self) {
    self->menuData = gMenuData;
    self->unk33AC = 0;
    self->unk33B0 = 0;
    self->panes = NULL;
    self->buttonPanes = NULL;
    self->res = NULL;
    /* 0xFF = no card at the cursor */
    self->unk33BA = 0xFF;
    self->detailPanel = NULL;
    self->recipe = NULL;
    self->unk33C0 = 1;
    /* -1 = no Destiny Draw card */
    self->destinyCard = -1;
    self->setModel = NULL;
    self->setAnim = NULL;
    memset(self->cards, 0, sizeof(self->cards));
    memset(self->buttons, 0, sizeof(self->buttons));
    memset(self->parts, 0, sizeof(self->parts));
    memset(&self->cursorModel, 0, 0x14);
    return self;
}
