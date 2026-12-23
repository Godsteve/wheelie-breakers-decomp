/* game/menu/tune_dekki_edit_main__800D9378.c: CDekkiEditView_CreateListPanel. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D9378 size 0x2C4 tested: creates CCardListPanel and detail window | live: once from Create; afterwards the list panel and detail panel are filled and visible, their addresses are the ones drawn */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ Vec3f scale;
    /* 0x2C */ Vec3f rotate;
    /* 0x38 */ Vec3f translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1558[4]; /* "ref" */
extern const char lbl_803B1584[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1558);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ u8 unk4[0x2C];
    /* 0x30 */ CTextPaneSet *panes;
    /* 0x34 */ CCardDetailPanel *detail;
} EditView;

void ResNode_ctor(ResNode *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void operator_delete_array(void *ptr);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
CCardListPanel *CardListView_ctor(CCardListPanel *self, s32 kind);
void CCardListPanel_Create(CCardListPanel *self, s32 kind);
void CCardListPanel_SetScrollPane(CCardListPanel *self, ResNode *node);
void CCardListPanel_SetHeaderPane(CCardListPanel *self, s32 index, ResNode *node);
void CCardListPanel_SetSlotPane(CCardListPanel *self, u8 slot, Vec3f *pos, ResNode *node);
void CCardListPanel_SetCursorSlot(CCardListPanel *self, u32 slot);
CCardDetailPanel *CCardDetailPanel_ctor(CCardDetailPanel *self);
s32 CCardDetailPanel_Create(CCardDetailPanel *self);
void CCardDetailPanel_SetFramePos(CCardDetailPanel *self, Vec3f *pos);
void CCardDetailPanel_SetIconPos(CCardDetailPanel *self, Vec3f *pos);
void CCardDetailPanel_SetLevelIconPos(CCardDetailPanel *self, Vec3f *pos);
void CCardDetailPanel_SetLabelPanes(CCardDetailPanel *self, CTextPane *pane0, CTextPane *pane1, CTextPane *pane2);
void CCardDetailPanel_SetLevelPane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetMonsterTypePane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetDescriptionPane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetNamePane(CCardDetailPanel *self, CTextPane *pane);

/* Creates the card list and the small card box of the deck edit screen and gives them their places from the
 * layout nodes. */
void CDekkiEditView_CreateListPanel(EditView *self, void *layoutModel) {
    ResNode *nodes;
    CCardListPanel *panel;
    s32 i4;
    Vec3f pos;
    s32 i6;
    CTextPaneSet *panes;
    CCardDetailPanel *detail;
    s32 i;
    panel = operator_new(sizeof(CCardListPanel), 1);

    if (panel != NULL) {
        panel = CardListView_ctor(panel, 0);
    }
    self->listPanel = panel;
    CCardListPanel_Create(self->listPanel, 0);
    {
    /* node 0 = header, 1 to 4 and 5 to 8 = the four rows, 9 = scroll bar */
    const char *names[10] = {"Model2", "Model3", "Model4", "Model5", "Model6", "Model7", "Model8", "Model9", "Model10", "Model14"};

    nodes = __construct_new_array(operator_new_array(10 * sizeof(ResNode) + 0x10, 1), ResNode_ctor, NULL, sizeof(ResNode), 10);
    for (i4 = 0; i4 < 10; i4++) {
        Model_FindNode(layoutModel, names[i4], &nodes[i4]);
    }
    }
    CCardListPanel_SetScrollPane(self->listPanel, &nodes[9]);
    CCardListPanel_SetHeaderPane(self->listPanel, 0, nodes);
    /* each row has a position node and a node with its text panes */
    for (i6 = 0; i6 < 4; i6++) {

        ResNode_GetTranslate(&nodes[i6 + 5], &pos);
        CCardListPanel_SetSlotPane(self->listPanel, i6, &pos, &nodes[i6 + 1]);
    }
    CCardListPanel_SetCursorSlot(self->listPanel, 0);
    if (nodes != NULL) {
        if (nodes != NULL) {
            /* the memory block starts 0x10 bytes before the first node */
            operator_delete_array((u8 *)nodes - 0x10);
        }
    }
    /* small box with the data of the card at the cursor */
    detail = operator_new(sizeof(CCardDetailPanel), 1);
    if (detail != NULL) {
        detail = CCardDetailPanel_ctor(detail);
    }
    self->detail = detail;
    CCardDetailPanel_Create(self->detail);
    CCardDetailPanel_SetFramePos(self->detail, &self->panes[3].pos);
    CCardDetailPanel_SetIconPos(self->detail, &self->panes[4].pos);
    CCardDetailPanel_SetLevelIconPos(self->detail, &self->panes[5].pos);
    panes = &self->panes[4];
    /* text panes for the labels, level, type, description and name */
    CCardDetailPanel_SetLabelPanes(self->detail, CTextPaneSet_GetPane(panes, 0), CTextPaneSet_GetPane(panes, 1), CTextPaneSet_GetPane(panes, 2));
    {
    CTextPaneSet *panes = &self->panes[3];
    CCardDetailPanel_SetLevelPane(self->detail, CTextPaneSet_GetPane(panes, 3));
    CCardDetailPanel_SetMonsterTypePane(self->detail, CTextPaneSet_GetPane(panes, 2));
    CCardDetailPanel_SetDescriptionPane(self->detail, CTextPaneSet_GetPane(panes, 1));
    CCardDetailPanel_SetNamePane(self->detail, CTextPaneSet_GetPane(panes, 0));
    }
}
#pragma pop
