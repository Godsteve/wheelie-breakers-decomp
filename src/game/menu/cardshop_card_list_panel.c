/* game/menu/cardshop_card_list_panel.c  0x800C80B8-0x800C8330. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800C80B8 size 0x278 proven: loops 4 slots of 0x2c8 bytes, 0x7e card thumbnails each (new 0x30), textures main01_06 */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
#define CARD_COUNT 126

typedef struct CardListPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *panes;     /* text places read from the layout */
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ u8 visible;
} CardListPart; /* size 0x18 */

typedef struct CardListSlot {
    /* 0x000 */ CardListPart part;
    /* 0x018 */ void *anims[2];         /* card kind: frame colour and icon */
    /* 0x020 */ void *blend;
    /* 0x024 */ const char *name;
    /* 0x028 */ s32 unk28[2];
    /* 0x030 */ s32 deckCount;
    /* 0x034 */ s32 stockCount;
    /* 0x038 */ s32 cardId;
    /* 0x03C */ u8 unk3C[0x80];
    /* 0x0BC */ u8 flags[3];
    /* 0x0C0 */ CCardThumb *thumbs[CARD_COUNT];
    /* 0x2B8 */ CCardThumb *thumb;      /* the one shown now */
    /* 0x2BC */ void *model2;
    /* 0x2C0 */ CNewMark *newMark;
    /* 0x2C4 */ void *model3;
} CardListSlot; /* size 0x2C8 */

typedef struct CardListPanel {
    /* 0x000 */ CardListPart header;
    /* 0x018 */ void *headerAnims[2];
    /* 0x020 */ u8 tab;
    /* 0x024 */ u8 unk24[0x190];
    /* 0x1B4 */ CardListPart scrollBar;
    /* 0x1CC */ void *scrollAnim;
    /* 0x1D0 */ CardListPart cursor;
    /* 0x1E8 */ void **cursorAnims;
    /* 0x1EC */ s32 cursorAnimCount;
    /* 0x1F0 */ CardListSlot slots[4];
    /* 0xD10 */ CardListPart tabs[4];
    /* 0xD70 */ u8 unkD70[8];
    /* 0xD78 */ s32 tabCount[4];
    /* 0xD88 */ CardListPart *parts[7];
    /* 0xDA4 */ CardListPart *parts2[7];
    /* 0xDC0 */ const char *tabNames[4];
    /* 0xDD0 */ u8 unkDD0;
    /* 0xDD4 */ Vec3f scale;
    /* 0xDE0 */ void *res;
} CardListPanel;
extern void *gMenuData;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(void *anm);
void Anm_Restart(void *anm);
void Anm_SetRate(void *anm, f32 rate);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *animObj);
void Model_SetZTest(void *model, s32 enable);
void Model_BindTexture(void *model, void **texture);
void *G3dResource_GetResTexByName(void *self, const char *name);

typedef struct CardListPanelText {
    /* 0x00 */ char scrollModel[6];     /* "e_m34" */
    /* 0x06 */ char texture[10];        /* "main01_06" */
    /* 0x10 */ char headerAnim[9];      /* "e_m02_01" */
    /* 0x19 */ char scrollAnim[9];      /* "e_m08_01" */
    /* 0x22 */ char unk22[0x26];
} CardListPanelText;
extern const CardListPanelText lbl_80256B2C;
typedef struct SlotAnimNames {
    const char *names[2];
} SlotAnimNames;
typedef struct SlotAnimKinds {
    s32 kinds[2];
} SlotAnimKinds;
extern const SlotAnimNames lbl_803B3CA0;    /* "e_m03_01" twice */
extern const SlotAnimKinds lbl_803B3CA8;    /* 4, 2 */
extern const char *lbl_803B14C8;            /* "C_so01" */
extern const char *lbl_803B14CC;            /* "C_dsd01" */
void CTextPaneSet_Init(CTextPaneSet *self);
void *AnmBlend_ctor(void *self, void *model, s32 kind, s32 max);
s32 AnmBlend_Add(void *blend, void *animObj);
void *AnmBlend_GetObj(void *blend);
CCardThumb *CCardThumb_ctor(CCardThumb *self);
void CCardThumb_SetCard(CCardThumb *self, u8 card);
void CCardThumb_SetSize(CCardThumb *self, u32 size);
CNewMark *CNewMark_ctor(CNewMark *self, void *menuData);
void CNewMark_SetScale(CNewMark *self, const Vec3f *offset);

static inline CCardThumb *CCardThumb_New(void) {
    CCardThumb *thumb = (CCardThumb *)operator_new(0x30, 1);

    if (thumb != NULL) {
        thumb = CCardThumb_ctor(thumb);
    }
    return thumb;
}

static inline CNewMark *CNewMark_New(void) {
    CNewMark *mark = (CNewMark *)operator_new(0x34, 1);

    if (mark != NULL) {
        mark = CNewMark_ctor(mark, gMenuData);
    }
    return mark;
}

static inline void CardListSlot_CreateBlend(CardListSlot *slot) {
    void *blend;

    blend = operator_new(0x24, 1);
    if (blend != NULL) {
        blend = AnmBlend_ctor(blend, slot->part.model, 4, 2);
    }
    AnmBlend_Add(blend, Anm_GetObj(slot->anims[0]));
    Model_SetAnim(slot->part.model, AnmBlend_GetObj(blend));
    slot->blend = blend;
}

static inline void CardListSlot_CreateThumbs(CardListSlot *slot) {
    for (s32 i = 0; i < CARD_COUNT; i++) {
        slot->thumbs[i] = CCardThumb_New();
        CCardThumb_SetCard(slot->thumbs[i], i);
        CCardThumb_SetSize(slot->thumbs[i], 0);
    }
}

/* Fills the four slots of the card list: animations for the kind of card, card pictures, the NEW mark and two
 * more models that are drawn over a slot. */
void CCardListPanel_CreateSlots(CardListPanel *self) {
    const char *name;
    s32 loop;
    SlotAnimNames animNames = lbl_803B3CA0;
    SlotAnimKinds animKinds = lbl_803B3CA8;
    void *texture = NULL;

    for (s32 i = 0; i < 4; i++) {
        CardListSlot *slot = &self->slots[i];
        Vec3f offset;

        CTextPaneSet_Init(slot->part.panes);
        texture = G3dResource_GetResTexByName(self->res, lbl_80256B2C.texture);
        Model_BindTexture(slot->part.model, &texture);
        for (s32 j = 0; j < 2; j++) {
            /* The first animation is made without the loop flag, the second one with it. */
            loop = 1;
            if (j == 0) {
                loop = 0;
            }
            name = animNames.names[j];
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, slot->part.model, animKinds.kinds[j], name, loop);
            }
            slot->anims[j] = anm;
            /* They never run; the frame is set by hand to show the kind of the card. */
            Anm_Stop(slot->anims[j]);
            Anm_SetRate(slot->anims[j], 0.0f);
        }
        CardListSlot_CreateBlend(slot);
        /* One picture for every card; the slot shows one of them at a time. */
        CardListSlot_CreateThumbs(slot);
        slot->thumb = NULL;
        {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, lbl_803B14C8);
            }
            slot->model2 = model;
        }
        Model_BindTexture(slot->model2, &texture);
        Model_SetZTest(slot->model2, 1);
        slot->newMark = CNewMark_New();
        /* The NEW mark is drawn at 70 percent. */
        offset.x = 0.7f;
        offset.y = 0.7f;
        offset.z = 0.7f;
        CNewMark_SetScale(slot->newMark, &offset);
        {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                /* The mark for the Destiny Draw card. */
                model = Model_ctorResByName(model, self->res, lbl_803B14CC);
            }
            slot->model3 = model;
        }
        Model_BindTexture(slot->model3, &texture);
        Model_SetZTest(slot->model3, 1);
    }
}
}
#pragma cplusplus reset
#pragma pop
