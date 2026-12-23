/* game/menu/cardshop_card_shop__800CA3C0.c: CCardShop_CreateListPanel. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CA3C0 size 0x2C4 tested: creates CCardListPanel (0xde4) and card detail window (0xe0) | live: off: no list panel is made, shop does not open */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CardShop {
    s32 unk0;
    CCardSet *cardSet;          /* 0x04 */
    void *menuData;             /* 0x08 */
    void *listPanel;            /* 0x0C CCardListPanel */
    struct YesNoWindow *dialog; /* 0x10 */
    void *shopList;             /* 0x14 */
    CScrollList *scrollList;    /* 0x18 */
    u8 category;                /* 0x1C */
    struct {
        void *model;
        CTextPaneSet *pos;
    } windows[1];               /* 0x20 */
    CTextPaneSet *layoutPanes;  /* 0x28 */
    CCardDetailPanel *detail;   /* 0x2C */
    const char *texts[2];       /* 0x30 word before a price, unit of money */
    s32 money;                  /* 0x38 */
    const char *title;          /* 0x3C */
    const char *helpText;       /* 0x40 */
    const char *helpTextClassic; /* 0x44 */
    CButtonGuide *buttonGuide;  /* 0x48 */
    Vec3f scale;                /* 0x4C */
    void *res;                  /* 0x58 */
    s32 classicHelp;            /* 0x5C */
} CardShop;
typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode; /* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_dtor(void *self, s32 flag);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);

/* nw4r::g3d::ResNode: one node of a model file; offsets are relative to the node */
struct ResNodeData {
    u8 unk0[0x20];
    VEC3 scale;                 /* 0x20 */
    VEC3 rotate;                /* 0x2C */
    VEC3 translate;             /* 0x38 */
};
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void ResNode_ctor(ResNode *self);
void operator_delete_array(void *array);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}
static inline ResNode *ResNode_NewArray(s32 count) {
    return (ResNode *)__construct_new_array(operator_new_array(count * sizeof(ResNode) + 0x10, 1), (void *)ResNode_ctor, NULL, sizeof(ResNode), count);
}
/* delete[] of an array that was created with a head of 0x10 bytes */
static inline void ResNode_DeleteArray(ResNode *nodes) {
    if (nodes != NULL) {
        if (nodes != NULL) {
            operator_delete_array((u8 *)nodes - 0x10);
        }
    }
}
void CCardListPanel_SetScrollPane(void *self, ResNode *node);
void CCardListPanel_SetHeaderPane(void *self, s32 unused, ResNode *nodes);
void CCardListPanel_SetSlotPane(void *self, u8 slot, const VEC3 *pos, ResNode *node);
void CCardListPanel_SetCursorSlot(void *self, u32 slot);
CCardDetailPanel *CCardDetailPanel_ctor(void *self);
s32 CCardDetailPanel_Create(CCardDetailPanel *self);
void CCardDetailPanel_SetFramePos(CCardDetailPanel *self, const Vec3f *pos);
void CCardDetailPanel_SetIconPos(CCardDetailPanel *self, const Vec3f *pos);
void CCardDetailPanel_SetLevelIconPos(CCardDetailPanel *self, const Vec3f *pos);
void CCardDetailPanel_SetLabelPanes(CCardDetailPanel *self, CTextPane *attack, CTextPane *defence, CTextPane *speed);
void CCardDetailPanel_SetLevelPane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetMonsterTypePane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetDescriptionPane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetNamePane(CCardDetailPanel *self, CTextPane *pane);
extern const char lbl_803B14D8[4]; /* "ref" */
void *CardListView_ctor(void *self, s32 kind);
void CCardListPanel_Create(void *self, u8 unkDD0);

/* Creates the card list and the panel with the card data; their places come from the layout model. */
void CCardShop_CreateListPanel(CardShop *self, void *layout) {
    void *panel = operator_new(0xDE4, 1);

    if (panel != NULL) {
        panel = CardListView_ctor(panel, 0);
    }
    self->listPanel = panel;
    CCardListPanel_Create(self->listPanel, 0);
    ResNode *nodes = ResNode_NewArray(10);
    const char *nodeNames[10] = {"Model2", "Model3", "Model4", "Model5", "Model6", "Model7", "Model8", "Model9", "Model10", "Model14"};

    for (s32 i = 0; i < 10; i++) {
        Model_FindNode(layout, nodeNames[i], &nodes[i]);
    }
    CCardListPanel_SetScrollPane(self->listPanel, &nodes[9]);
    CCardListPanel_SetHeaderPane(self->listPanel, 0, nodes);
    for (s32 i = 0; i < 4; i++) {
        VEC3 pos; const VEC3 &t = ResNode_ref(&nodes[i + 5], lbl_803B14D8)->translate; pos.x = t.x; pos.y = t.y; pos.z = t.z;

        CCardListPanel_SetSlotPane(self->listPanel, i, &pos, &nodes[i + 1]);
    }
    ResNode_DeleteArray(nodes);
    CCardListPanel_SetCursorSlot(self->listPanel, 0);

    CCardDetailPanel *detail = (CCardDetailPanel *)operator_new(0xE0, 1);
    if (detail != NULL) {
        detail = CCardDetailPanel_ctor(detail);
    }
    self->detail = detail;
    CCardDetailPanel_Create(self->detail);
    CCardDetailPanel_SetFramePos(self->detail, &self->layoutPanes[3].pos);
    CCardDetailPanel_SetIconPos(self->detail, &self->layoutPanes[4].pos);
    CCardDetailPanel_SetLevelIconPos(self->detail, &self->layoutPanes[5].pos);
    CTextPaneSet *panes = &self->layoutPanes[4];
    CCardDetailPanel_SetLabelPanes(self->detail, CTextPaneSet_GetPane(panes, 0), CTextPaneSet_GetPane(panes, 1), CTextPaneSet_GetPane(panes, 2));
    CTextPaneSet *panes2 = &self->layoutPanes[3];
    CCardDetailPanel_SetLevelPane(self->detail, CTextPaneSet_GetPane(panes2, 3));
    CCardDetailPanel_SetMonsterTypePane(self->detail, CTextPaneSet_GetPane(panes2, 2));
    CCardDetailPanel_SetDescriptionPane(self->detail, CTextPaneSet_GetPane(panes2, 1));
    CCardDetailPanel_SetNamePane(self->detail, CTextPaneSet_GetPane(panes2, 0));
}
}
#pragma cplusplus reset
