/* game/menu/cardshop_card_list_panel__800C8330.c: CCardListPanel_Create. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C8330 size 0x43C tested: builds 7 part models (e_m02/e_m03/e_m08/e_m34) from menu archive, then CreateSlots | live: off: no model pointers in the panel, shop stays black */
#include "wb/menu.h"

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
    /* 0x00 */ char tabModel[6];        /* "e_m34" */
    /* 0x06 */ char texture[10];        /* "main01_06" */
    /* 0x10 */ char headerAnim[9];      /* "e_m02_01" */
    /* 0x19 */ char scrollAnim[9];      /* "e_m08_01" */
    /* 0x22 */ char unk22[0x26];
} CardListPanelText;
extern const CardListPanelText lbl_80256B2C;
typedef struct CardListPartInfo {
    const char *model;
    const char *texture;
    CardListPart *part;
} CardListPartInfo;
typedef struct CardListPartInfos {
    CardListPartInfo info[7];
} CardListPartInfos;
extern const CardListPartInfos lbl_80256AB8;
typedef struct CursorAnimNames {
    const char *names[1];
} CursorAnimNames;
extern const CursorAnimNames lbl_803B3CD4;  /* "e_m09_01" */
extern void *gTextData;
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);
void CTextPaneSet_Init(CTextPaneSet *self);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void CCardListPanel_CreateSlots(CardListPanel *self);

static inline CTextPaneSet *CTextPaneSet_New(void) {
    CTextPaneSet *panes = (CTextPaneSet *)operator_new(0x14, 1);

    if (panes != NULL) {
        panes = CTextPaneSet_ctor(panes);
    }
    return panes;
}

typedef struct AnmNameList {
    u8 count;
    const char **names;
} AnmNameList;

/* the two halves of `new G3dResource(file)`: constructor call behind the null test, allocation */
static inline void *G3dResource_Construct(void *res) {
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    return res;
}
static inline void *G3dResource_New(void) {
    return G3dResource_Construct(operator_new(4, 1));
}

static inline void CardListPanel_CreateHeader(CardListPanel *self) {
    const char *name;
    void *texture = NULL;

    CTextPaneSet_Init(self->header.panes);
    texture = G3dResource_GetResTexByName(self->res, lbl_80256B2C.texture);
    Model_BindTexture(self->header.model, &texture);
    name = lbl_80256B2C.headerAnim;
    {
        void *anm = operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->header.model, 0, name, 1);
        }
        self->headerAnims[0] = anm;
    }
    Anm_Stop(self->headerAnims[0]);
    Anm_SetRate(self->headerAnims[0], 0.0f);
    self->headerAnims[1] = NULL;
    {
        void *anm = operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->header.model, 2, name, 1);
        }
        self->headerAnims[1] = anm;
    }
    Anm_Stop(self->headerAnims[1]);
    Anm_SetRate(self->headerAnims[1], 0.0f);
    self->tab = 0;
}

static inline void CardListPanel_CreateScrollBar(CardListPanel *self) {
    void *texture;

    CTextPaneSet_Init(self->scrollBar.panes);
    texture = NULL;
    texture = G3dResource_GetResTexByName(self->res, lbl_80256B2C.texture);
    Model_BindTexture(self->scrollBar.model, &texture);
    {
        void *anm = operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->scrollBar.model, 0, lbl_80256B2C.scrollAnim, 1);
        }
        self->scrollAnim = anm;
    }
    Anm_Stop(self->scrollAnim);
    Anm_SetRate(self->scrollAnim, 0.0f);
}

static inline void CardListPanel_CreateTabs(CardListPanel *self) {
    void *texture = NULL;

    for (s32 i = 0; i < 4; i++) {
        CardListPart *part = &self->tabs[i];

        {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, lbl_80256B2C.tabModel);
            }
            part->model = model;
        }
        Model_SetZTest(part->model, 1);
        texture = G3dResource_GetResTexByName(self->res, lbl_80256B2C.texture);
        Model_BindTexture(part->model, &texture);
    }
}

/* Builds the card list: header, scroll bar, four slots and cursor from the menu layout file, then their
 * animations, the slot contents and the four category names. kind is stored in the list. */
void CCardListPanel_Create(CardListPanel *self, u8 kind) {
    void *cursorTexture;
    CardListPartInfos parts;
    CardListPart *part;

    self->unkDD0 = kind;
    self->res = G3dResource_New();
    cursorTexture = NULL;
    parts = lbl_80256AB8;
    /* The table knows the model name of each part; the addresses are filled in here. */
    parts.info[0].part = &self->header;
    parts.info[1].part = &self->scrollBar;
    parts.info[2].part = &self->slots[0].part;
    parts.info[3].part = &self->slots[1].part;
    parts.info[4].part = &self->slots[2].part;
    parts.info[5].part = &self->slots[3].part;
    parts.info[6].part = &self->cursor;
    for (s32 i = 0; i < 7; i++) {
        part = parts.info[i].part;
        self->parts2[i] = part;
        self->parts[i] = part;
        {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, parts.info[i].model);
            }
            part->model = model;
        }
        Model_SetZTest(part->model, 1);
        /* Every part gets its own set of text places. */
        part->panes = CTextPaneSet_New();
        part->visible = 1;
    }
    /* Parts that need more than a model. */
    CardListPanel_CreateHeader(self);
    CardListPanel_CreateScrollBar(self);
    CardListPanel_CreateTabs(self);
    cursorTexture = G3dResource_GetResTexByName(self->res, lbl_80256B2C.texture);
    Model_BindTexture(self->cursor.model, &cursorTexture);
    Model_SetZTest(self->cursor.model, 1);
    CursorAnimNames names = lbl_803B3CD4;
    /* The cursor has a list of animations, but only one entry. */
    AnmNameList list = {1};
    const char *name;

    list.names = names.names;
    self->cursorAnims = (void **)operator_new_array(list.count * sizeof(void *), 1);
    self->cursorAnimCount = list.count;
    for (s32 i = 0; i < self->cursorAnimCount; i++) {
        name = list.names[i];

        {
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->cursor.model, 2, name, 1);
            }
            self->cursorAnims[i] = anm;
        }
        Anm_Restart(self->cursorAnims[i]);
    }
    CCardListPanel_CreateSlots(self);
    {
        void *textData = gTextData;

        /* Names of the four card categories. */
        self->tabNames[0] = TextData_GetText(textData, 17, 0, 0x51F);
        self->tabNames[1] = TextData_GetText(textData, 17, 1, 0x5F6);
        self->tabNames[2] = TextData_GetText(textData, 17, 1, 0x402);
        self->tabNames[3] = TextData_GetText(textData, 17, 1, 0x401);
    }
}
}
#pragma cplusplus reset
