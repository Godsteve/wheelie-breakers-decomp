/* game/menu/tune_dwhell_tune_edit__800CC56C.c: CDwhellTuneEditMain_CreateListPanel. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CC56C size 0x478 tested: model e2010, node panes passed to CCardListPanel | live: off: card list pointers missing, list cannot open */
#include "wb/menu.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct TuneRecipe {
    s32 bike;                   /* 0x00 */
    s32 slotCount;              /* 0x04 */
    s16 *cards;                 /* 0x08 -1: empty slot */
    void *bikeParam;            /* 0x0C receives the result of GameData_CalcBikeParam */
    u32 ownedBikes;             /* 0x10 */
    const char *name;           /* 0x14 */
} TuneRecipe; /* size 0x18 */
typedef struct TuneEditMain {
    void **vtable;              /* 0x000 */
    CTextPaneSet *cardPanes;    /* 0x004 */
    struct TuneView *view;      /* 0x008 */
    void *cardListPanel;        /* 0x00C */
    CCardDetailPanel *detail;   /* 0x010 */
    u8 state;                   /* 0x014 */
    u8 unk15;
    u8 slot;                    /* 0x016 */
    u8 unk17;
    s32 unk18;
    CCardSet *cardSet;          /* 0x01C */
    CScrollList *scrollList;    /* 0x020 */
    u8 tab;                     /* 0x024 */
    CTextPaneSet *panes;        /* 0x028 */
    TuneRecipe recipe;          /* 0x02C */
    s32 unk44;
    const char *helpText[2];    /* 0x048 */
    const char *helpTextClassic[2]; /* 0x050 */
    CButtonGuide *buttonGuide;  /* 0x058 */
    u8 unk5C;
    u8 unk5D[0x2C7];
    u8 classicHelp;             /* 0x324 */
    s32 helpIndex;              /* 0x328 */
} TuneEditMain;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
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

static inline CTextPaneSet *CTextPaneSet_NewArray(s32 count) {
    return (CTextPaneSet *)__construct_new_array(operator_new_array(count * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), count);
}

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
extern const char lbl_803B14E8[4]; /* "ref" */
extern const char lbl_80256D64[];  /* "e2010" */
extern void *gMenuData;
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *data);
void *G3dResource_dtor(void *self, s32 flag);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);

/* Places the card list, the button help and the panel with the card data as the layout model says. */
void CDwhellTuneEditMain_CreateListPanel(TuneEditMain *self) {

    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    void *layout = operator_new(0x34, 1);
    if (layout != NULL) {
        layout = Model_ctorResByName(layout, res, lbl_80256D64);
    }
    const char *nodeNames[11] = {"Model2", "Model3", "Model4", "Model5", "Model6", "Model7", "Model8", "Model9", "Model10", "Model14", "BtnHelp"};
    ResNode *nodes = (ResNode *)__construct_new_array(operator_new_array(0x3C, 1), (void *)ResNode_ctor, NULL, 4, 11);

    for (s32 i = 0; i < 11; i++) {
        Model_FindNode(layout, nodeNames[i], &nodes[i]);
    }
    CCardListPanel_SetScrollPane(self->cardListPanel, &nodes[9]);
    CCardListPanel_SetHeaderPane(self->cardListPanel, 0, nodes);
    for (s32 i = 0; i < 4; i++) {
        VEC3 pos; const VEC3 &t = ResNode_ref(&nodes[i + 5], lbl_803B14E8)->translate; pos.x = t.x; pos.y = t.y; pos.z = t.z;

        CCardListPanel_SetSlotPane(self->cardListPanel, i, &pos, &nodes[i + 1]);
    }
    CCardListPanel_SetCursorSlot(self->cardListPanel, 0);
    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = (CButtonGuide *)CButtonGuide_ctor(guide, 0x12, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
    {
        Vec3f pos = *(Vec3f *)&ResNode_ref(&nodes[10], lbl_803B14E8)->translate;

        CButtonGuide_SetPos(self->buttonGuide, &pos);
    }
    ResNode node = NULL;
    self->cardPanes = CTextPaneSet_NewArray(4);
    memset(self->cardPanes, 0, 4 * sizeof(CTextPaneSet));
    const char *paneNames[4] = {"Model11", "Model12", "Model13", "Model15"};
    for (s32 i = 0; i < 4; i++) {
        Model_FindNode(layout, paneNames[i], &node);
        CTextPaneSet_CreateFromNode(&self->cardPanes[i], &node);
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
    if (res != NULL) {
        G3dResource_dtor(res, 1);
    }
    CTextPaneSet *header = (CTextPaneSet *)operator_new(sizeof(CTextPaneSet), 1);
    if (header != NULL) {
        header = CTextPaneSet_ctor(header);
    }
    self->panes = header;
    CTextPaneSet_CreateFromNode(self->panes, nodes);
    ResNode_DeleteArray(nodes);

    CCardDetailPanel *detail = (CCardDetailPanel *)operator_new(0xE0, 1);
    if (detail != NULL) {
        detail = CCardDetailPanel_ctor(detail);
    }
    self->detail = detail;
    CCardDetailPanel_Create(self->detail);
    CCardDetailPanel_SetFramePos(self->detail, &self->cardPanes[1].pos);
    CCardDetailPanel_SetIconPos(self->detail, &self->cardPanes[2].pos);
    CCardDetailPanel_SetLevelIconPos(self->detail, &self->cardPanes[3].pos);
    CTextPaneSet *panes = &self->cardPanes[2];
    CCardDetailPanel_SetLabelPanes(self->detail, CTextPaneSet_GetPane(panes, 0), CTextPaneSet_GetPane(panes, 1), CTextPaneSet_GetPane(panes, 2));
    CTextPaneSet *panes2 = &self->cardPanes[1];
    CCardDetailPanel_SetLevelPane(self->detail, CTextPaneSet_GetPane(panes2, 3));
    CCardDetailPanel_SetMonsterTypePane(self->detail, CTextPaneSet_GetPane(panes2, 2));
    CCardDetailPanel_SetDescriptionPane(self->detail, CTextPaneSet_GetPane(panes2, 1));
    CCardDetailPanel_SetNamePane(self->detail, CTextPaneSet_GetPane(panes2, 0));
}
}
#pragma cplusplus reset
