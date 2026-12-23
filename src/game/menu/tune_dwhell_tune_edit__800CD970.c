/* game/menu/tune_dwhell_tune_edit__800CD970.c: CDwhellTuneView_Init. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CD970 size 0x248 tested: zeroes members, new 0x244 bike preview object | live: off: fields keep 4C, screen without models */
#include "wb/menu.h"

typedef struct TuneViewModel {
    /* 0x0 */ void *model;
    /* 0x4 */ CTextPaneSet *pane;   /* position in the layout */
    /* 0x8 */ u8 visible;
} TuneViewModel; /* size 0xC */

typedef struct TuneViewPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *pane;
    /* 0x08 */ u8 visible;
    /* 0x0C */ void **anims;
    /* 0x10 */ s32 animCount;
} TuneViewPart; /* size 0x14 */

typedef struct TuneView {
    /* 0x000 */ void *res;
    /* 0x004 */ CTextPaneSet *panes;
    /* 0x008 */ TuneViewModel models[4];
    /* 0x038 */ TuneViewModel slotModels[5];
    /* 0x074 */ TuneViewPart gauges[3];
    /* 0x0B0 */ TuneViewPart setEffect;
    /* 0x0C4 */ TuneViewPart unkC4;
    /* 0x0D8 */ TuneViewPart cursor;
    /* 0x0EC */ CCardThumb *thumbs[5];
    /* 0x100 */ CCardThumb *setThumb;       /* card that is being put in */
    /* 0x104 */ s32 cards[5];
    /* 0x118 */ char bikeName[0x80];
    /* 0x198 */ const char *texts[3];
    /* 0x1A4 */ u8 unk1A4[0x10];
    /* 0x1B4 */ void *preview;              /* CRidePreview */
    /* 0x1B8 */ u8 unk1B8[0x48];
    /* 0x200 */ const char *firstName;
    /* 0x204 */ u8 cursorSlot;
    /* 0x205 */ u8 unk205;
    /* 0x206 */ s16 bike;
    /* 0x208 */ s16 colour;
    /* 0x20A */ u8 unk20A;
    /* 0x20B */ u8 unk20B;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ u8 isNew[1];
} TuneView;
typedef struct TuneViewInit {
    void *res;                  /* 0x000 */
    CTextPaneSet *panes;        /* 0x004 */
    TuneViewModel models[9];    /* 0x008 */
    TuneViewPart parts[6];      /* 0x074 */
    CCardThumb *thumbs[5];      /* 0x0EC */
    CCardThumb *setThumb;       /* 0x100 */
    s32 cards[5];               /* 0x104 -1: slot is empty */
    char bikeName[0x80];        /* 0x118 */
    const char *texts[3];       /* 0x198 */
    Vec3f textScale;            /* 0x1A4 */
    void *buttonGuide;          /* 0x1B0 */
    void *preview;              /* 0x1B4 */
    u8 unk1B8[0x4C];
    u8 cursorSlot;              /* 0x204 */
    s16 bike;                   /* 0x206 */
    s16 colour;                 /* 0x208 */
    u8 unk20A;
    u8 unk20B;
    void *newMark;              /* 0x20C */
    u8 isNew[16];               /* 0x210 one per bike */
} TuneViewInit;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
typedef struct SaveSlot {
    u8 unk0[0x9B8];
    u32 newBikes;               /* 0x9B8 one bit per bike that was not looked at yet */
} SaveSlot;
extern Graphics *g_graphics;
extern void *gMenuData;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
void *CRidePreview_ctor(void *self);
void CRidePreview_Load(void *self);
void CRidePreview_SetViewCount(void *self, s32 count);
void *CNewMark_ctor(void *self, void *menuData);

/* Sets the fields of the Duel Runner tuning view to empty, starts loading the 3D preview of the runner, and
 * reads from the save slot which runners are new. */
void CDwhellTuneView_Init(TuneViewInit *self) {
    void *preview;
    void *newMark;
    SaveSlot *slot;
    u32 bit;
    s32 i;

    self->res = NULL;
    self->panes = NULL;
    self->setThumb = NULL;
    self->cursorSlot = 0;
    self->buttonGuide = NULL;
    self->bike = -1;
    self->colour = 0;
    self->unk20A = 0;
    self->unk20B = 0;
    memset(self->models, 0, sizeof(self->models));
    memset(self->parts, 0, sizeof(self->parts));
    memset(self->bikeName, 0, sizeof(self->bikeName));
    memset(self->texts, 0, sizeof(self->texts));
    memset(self->thumbs, 0, sizeof(self->thumbs));
    /* -1 means that a slot holds no card. */
    memset(self->cards, -1, sizeof(self->cards));
    /* On a 16:9 picture everything is narrowed to 75 percent. */
    if (g_graphics->isWide) {
        self->textScale.x = 0.75f;
        self->textScale.y = self->textScale.z = 1.0f;
    } else {
        self->textScale.x = self->textScale.y = self->textScale.z = 1.0f;
    }
    /* The preview shows one runner. */
    preview = operator_new(0x244, 1);
    if (preview != NULL) {
        preview = CRidePreview_ctor(preview);
    }
    self->preview = preview;
    CRidePreview_Load(self->preview);
    CRidePreview_SetViewCount(self->preview, 1);
    newMark = operator_new(0x34, 1);
    if (newMark != NULL) {
        newMark = CNewMark_ctor(newMark, gMenuData);
    }
    self->newMark = newMark;
    memset(self->isNew, 0, sizeof(self->isNew));
    slot = GameData_GetActiveSlot(gGameData);
    /* One bit for each of the 16 runners. */
    bit = 1;
    for (i = 0; i < 16; i++) {
        if (slot->newBikes & bit) {
            self->isNew[i] = 1;
        }
        bit <<= 1;
    }
}
