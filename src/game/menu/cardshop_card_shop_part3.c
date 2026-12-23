/* game/menu/cardshop_card_shop_part3.c  0x800CA0C4-0x800CA3C0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CA0C4 size 0x2FC tested: model e5000, text panes Model1/BtnHelp/Model11..15 | live: off: card detail, price and money lose their places (drawn in the corner) */
#pragma push
#pragma readonly_strings on
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
typedef struct ResNodeData ResNodeData;
typedef ResNodeData *ResNode; /* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_dtor(void *self, s32 flag);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);

static inline CTextPaneSet *CTextPaneSet_NewArray(s32 count) {
    return (CTextPaneSet *)__construct_new_array(operator_new_array(count * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), count);
}
extern void *gTextData;
extern const char lbl_80256BF8[]; /* 0x13 "e5000" */
const char *TextData_GetText(void *self, s32 group, s32 sub, s32 id);
void *G3dResource_GetResTexByName(void *self, const char *name);
void Model_BindTexture(void *self, void **texture);
typedef struct WindowEntry {
    const char *model;
    const char *texture;
    u8 pane;
} WindowEntry;
typedef struct TextId {
    s32 group;
    s32 sub;
    s32 id;
} TextId;

/* a model that is only needed while a view is created */
typedef struct LayoutFile {
    void *model;
} LayoutFile;

/* Reads the places of the texts from the layout model and creates the window of the shop. */
void CCardShop_CreateLayout(CardShop *self) {
    LayoutFile layout;
    ResNode node;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 centre;
    char name[0x20];

    layout.model = operator_new(0x34, 1);
    if (layout.model != NULL) {
        layout.model = Model_ctorResByName(layout.model, self->res, lbl_80256BF8 + 0x13);
    }
    node = NULL;
    self->layoutPanes = CTextPaneSet_NewArray(6);
    memset(self->layoutPanes, 0, 6 * sizeof(CTextPaneSet));
    {
        const char *nodeNames[6] = {"Model1", "BtnHelp", "Model11", "Model12", "Model13", "Model15"};

        for (s32 pane = 0; pane < 6; pane++) {
            memset(name, 0, sizeof(name));
            memcpy(name, nodeNames[pane], sizeof(name));
            Model_FindNode(layout.model, name, &node);
            CTextPaneSet_CreateFromNode(&self->layoutPanes[pane], &node);
        }
    }
    if (layout.model != NULL) {
        Model_dtor(layout.model, 1);
    }
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    centre = (x + width) / 2;
    {
        CTextPaneSet *panes = self->layoutPanes;

        for (u32 i = 0; i < panes->count; i++) {
            CTextPaneSet_GetPane(panes, i)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, i)->pos.x - centre) + centre;
        }
    }
    {
        void *texture = NULL;
        WindowEntry entries[1] = { {"e_m32", "main01_06", 0} };

        for (s32 i = 0; i < 1; i++) {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, entries[i].model);
            }
            self->windows[i].model = model;
            self->windows[i].pos = &self->layoutPanes[entries[i].pane];
            texture = G3dResource_GetResTexByName(self->res, entries[i].texture);
            Model_BindTexture(self->windows[i].model, &texture);
        }
    }
    {
        TextId textIds[2] = {{0x11, 0, 0x5FA}, {0x11, 3, 0x590}};

        for (s32 i = 0; i < 2; i++) {
            self->texts[i] = TextData_GetText(gTextData, textIds[i].group, textIds[i].sub, textIds[i].id);
        }
    }
}
}
#pragma cplusplus reset
#pragma pop
