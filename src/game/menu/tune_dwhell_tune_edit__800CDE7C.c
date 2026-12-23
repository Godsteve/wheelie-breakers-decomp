/* game/menu/tune_dwhell_tune_edit__800CDE7C.c: CDwhellTuneView_CreatePanes. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CDE7C size 0x254 proven: model e2000, 14 text panes Model1..Model11, BtnHelp */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct TuneViewModel {
    void *model;                /* 0x0 */
    CTextPaneSet *pane;         /* 0x4 position in the layout */
    u8 isVisible;               /* 0x8 */
} TuneViewModel; /* size 0xC */
typedef struct TuneViewPart {
    void *model;                /* 0x00 */
    CTextPaneSet *pane;         /* 0x04 */
    u8 isVisible;               /* 0x08 */
    void **anims;               /* 0x0C */
    s32 animCount;              /* 0x10 */
} TuneViewPart; /* size 0x14 */
typedef struct TuneView {
    void *res;                  /* 0x000 */
    CTextPaneSet *panes;        /* 0x004 */
    TuneViewModel models[9];    /* 0x008 */
    TuneViewPart parts[6];      /* 0x074: gauges 0 to 2, 3 set effect, 4, 5 cursor */
    CCardThumb *thumbs[5];      /* 0x0EC */
    CCardThumb *setThumb;       /* 0x100 card that is being put in */
    s32 cards[5];               /* 0x104 -1: slot is empty */
    char bikeName[0x80];        /* 0x118 */
    const char *texts[3];       /* 0x198 */
    VEC3 scale;                 /* 0x1A4 */
    CButtonGuide *buttonGuide;  /* 0x1B0 */
    void *preview;              /* 0x1B4 CRidePreview */
    u8 unk1B8[0x48];
    const char *firstName;      /* 0x200 */
    u8 cursorSlot;              /* 0x204 */
    s16 bike;                   /* 0x206 */
    s16 colour;                 /* 0x208 */
    u8 isPreviewReady;          /* 0x20A */
    u8 previewDelay;            /* 0x20B */
    CNewMark *newMark;          /* 0x20C */
    u8 isNew[16];               /* 0x210 one per bike */
} TuneView;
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
void *Model_dtor(void *self, s32 flag);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);

static inline CTextPaneSet *CTextPaneSet_NewArray(s32 count) {
    return (CTextPaneSet *)__construct_new_array(operator_new_array(count * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), count);
}

extern const char lbl_80256E98[]; 

/* Reads the places of all pictures and texts from the layout model. */
void CDwhellTuneView_CreatePanes(TuneView *self) {
    void *layout = operator_new(0x34, 1);
    ResNode node;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 centre;

    if (layout != NULL) {
        layout = Model_ctorResByName(layout, self->res, lbl_80256E98);
    }
    node = NULL;
    self->panes = CTextPaneSet_NewArray(14);
    memset(self->panes, 0, 14 * sizeof(CTextPaneSet));
    {
        const char *nodeNames[14] = {
            "Model1", "Model2", "Model3", "BtnHelp", "Model10", "Model11", "Model12", "Model13", "Model4", "Model5", "Model6", "Model7",
            "Model8", "Model9",
        };

        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        centre = (x + width) / 2;
        CTextPaneSet *panes; s32 i; for (i = 0; i < 14; i++) {
            char name[0x20];

            memset(name, 0, sizeof(name));
            memcpy(name, nodeNames[i], sizeof(name));
            Model_FindNode(layout, name, &node);
            CTextPaneSet_CreateFromNode(&self->panes[i], &node);
            panes = &self->panes[i]; for (u32 j = 0; j < panes->count; j++) {
                CTextPaneSet_GetPane(panes, j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, j)->pos.x - centre) + centre;
            }
        }
    }
    if (layout != NULL) {
        Model_dtor(layout, 1);
    }
}
}
#pragma cplusplus reset
