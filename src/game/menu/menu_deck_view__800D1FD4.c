/* game/menu/menu_deck_view__800D1FD4.c: CDeckView_CreatePanes. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D1FD4 size 0x480 tested: models e8100/e8101, 36 panes "Model%d" | live: off: everything drawn in the screen corner */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct DeckCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;          /* 0x1FC */
} DeckCard; /* size 0x200 */
typedef struct DeckPart {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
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
    Vec3f cursorPos;            /* 0x3328 */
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
    u8 isShort;                 /* 0x33C1 more cards in the deck than owned */
    s16 destinyCard;            /* 0x33C2 */
    VEC3 scale;                 /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    CButtonGuide *buttonGuide;          /* 0x33D4 */
    CButtonGuide *buttonGuide2;         /* 0x33D8 */
    CNewMark *newMarks[6];      /* 0x33DC */
} DeckView;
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

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
extern void *gMenuData;
extern const char lbl_802576D8[]; /* "e8100", 0x6 "e8101", 0xC "Model%d", 0x14 "BtnHelp" */
extern const char lbl_803B14F8[4]; /* "ref" */
int sprintf(char *dst, const char *format, ...);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);

/* Reads the places of the cards, texts and buttons from the two layout models. */
void CDeckView_CreatePanes(DeckView *self) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre = (x + width) / 2;
    void *layouts[1];
    layouts[0] = operator_new(0x34, 1);
    if (layouts[0] != NULL) {
        layouts[0] = Model_ctorResByName(layouts[0], self->res, lbl_802576D8);
    }
    void *buttonLayouts[1];
    buttonLayouts[0] = operator_new(0x34, 1);
    if (buttonLayouts[0] != NULL) {
        buttonLayouts[0] = Model_ctorResByName(buttonLayouts[0], self->res, lbl_802576D8 + 0x6);
    }
    ResNode node = NULL;
    self->panes = CTextPaneSet_NewArray(36);
    memset(self->panes, 0, 36 * sizeof(CTextPaneSet));
    char name[0x20];
    const char *nodeNames[10] = {"Model7", "Model11", "Model37", "Model8", "Model1", "Model2", "Model3", "Model4", "Model5", "Model6"};
    s32 number = 12;
    s32 i;
    CTextPaneSet *panes;

    for (i = 0; i < 36; i++) {
        memset(name, 0, sizeof(name));
        if (i >= 10) {
            sprintf(name, lbl_802576D8 + 0xC, number);
            number++;
        } else {
            memcpy(name, nodeNames[i], sizeof(name));
        }
        if (i == 2) {
            Model_FindNode(buttonLayouts[0], name, &node);
        } else {
            Model_FindNode(layouts[0], name, &node);
        }
        CTextPaneSet_CreateFromNode(&self->panes[i], &node);
        panes = &self->panes[i];
        for (u32 j = 0; j < panes->count; j++) {
            CTextPaneSet_GetPane(panes, j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, j)->pos.x - centre) + centre;
        }
    }
    Model_FindNode(layouts[0], lbl_802576D8 + 0x14, &node);
    Vec3f pos = *(Vec3f *)&ResNode_ref(&node, lbl_803B14F8)->translate;

    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &pos);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
    CButtonGuide *guide2 = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide2 != NULL) {
        guide2 = CButtonGuide_ctor(guide2, 0x12, gMenuData);
    }
    self->buttonGuide2 = guide2;
    CButtonGuide_SetPos(self->buttonGuide2, &pos);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide); /* the first guide again, as in the original */
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }

    self->buttonPanes = CTextPaneSet_NewArray(30);
    const char *buttonNames[4] = {"Model10", "Model9", "Model7", "Model8"};
    s32 buttonNumber = 12;

    for (s32 i = 0; i < 30; i++) {
        memset(name, 0, sizeof(name));
        if (i >= 4) {
            sprintf(name, lbl_802576D8 + 0xC, buttonNumber);
            buttonNumber++;
        } else {
            memcpy(name, buttonNames[i], sizeof(name));
        }
        Model_FindNode(buttonLayouts[0], name, &node);
        CTextPaneSet_CreateFromNode(&self->buttonPanes[i], &node);
    }
    if (buttonLayouts[0] != NULL) {
        Model_dtor(buttonLayouts[0], 1);
    }
}
}
#pragma cplusplus reset
