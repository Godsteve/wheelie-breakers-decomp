/* game/menu/tune_dekki_edit_main__800D8ED0.c: CDekkiEditView_Create. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D8ED0 size 0x4A8 tested: model e1000, text panes, tab anims | live: once on opening, on the new object, before the first Draw; builds the panel by CreateListPanel */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef;

typedef struct EditDeckIcon {
    /* 0x00 */ void *model;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ Vec3f *pos;
    /* 0x14 */ u8 visible;
} EditDeckIcon;

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ EditDeckIcon icons[1];
    /* 0x1C */ void *anims[2];
    /* 0x24 */ s32 deckCount;
    /* 0x28 */ s32 stockCount;
    /* 0x2C */ EditDeckIcon *shownIcons[1];
    /* 0x30 */ CTextPaneSet *panes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cursor;
    /* 0x3C */ const char *texts[4]; /* two of them are the count formats at 0x44 and 0x48 */
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ CButtonGuide *deckGuide;
    /* 0x5C */ CButtonGuide *stockGuide;
    /* 0x60 */ CButtonGuide *buttonGuide; /* the one shown now */
    /* 0x64 */ void *res;
    /* 0x68 */ u8 showStock;
} EditView;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern void *gMenuData;
extern void *gTextData;

void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void *MenuData_GetFile(void *self, s32 index);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_dtor(void *self, s32 flag);
void Model_SetZTest(void *self, s32 enable);
void Model_BindTexture(void *self, void **texture);
s32 Model_FindNode(void *self, const char *name, void **node);
void *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 attach);
void Anm_Stop(void *self);
void Anm_SetRate(void *self, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void CDekkiEditView_CreateListPanel(EditView *self, void *layoutModel);

static inline void *G3dResource_new(void) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    return res;
}

static const char sModel1[] = "Model1";
static const char sModel2[] = "Model2";
static const char sModel11[] = "Model11";
static const char sModel12[] = "Model12";
static const char sModel13[] = "Model13";
static const char sModel15[] = "Model15";
static const char sBtnHelp[] = "BtnHelp";

/* Builds the view of the deck edit screen from layout "e1000": seven text panes, two button guides, the
 * background icon, the card list and four texts. On a wide screen the header text panes are moved towards the
 * middle. */
void CDekkiEditView_Create(EditView *self) {
    void *layoutModel;
    void *texture;
    void *node;

    self->res = G3dResource_new();
    layoutModel = operator_new(0x34, 1);
    if (layoutModel != NULL) {
        layoutModel = Model_ctorResByName(layoutModel, self->res, "e1000");
    }
    texture = NULL;
    node = NULL;
    /* seven sets of text panes, each read from one layout node */
    self->panes = __construct_new_array(operator_new_array(7 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 7);
    {
        char name[0x20];
        const char *names[7] = {sModel1, sModel2, sModel11, sModel12, sModel13, sModel15, sBtnHelp};
        s32 i;

        for (i = 0; i < 7; i++) {
            memset(name, 0, sizeof(name));
            memcpy(name, names[i], sizeof(name));
            Model_FindNode(layoutModel, name, &node);
            CTextPaneSet_CreateFromNode(&self->panes[i], &node);
        }
    }
    {
        void *guide = operator_new(0x2C, 1);

        if (guide != NULL) {
            /* two button guides at the same place; SetMode shows deckGuide for the trunk list and stockGuide for the deck list */
            guide = CButtonGuide_ctor(guide, 17, gMenuData);
        }
        self->deckGuide = guide;
        CButtonGuide_SetPos(self->deckGuide, &self->panes[6].pos);
        CButtonGuide_SetWide(self->deckGuide, g_graphics->widescreen);
        guide = operator_new(0x2C, 1);
        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 1, gMenuData);
        }
        self->stockGuide = guide;
        CButtonGuide_SetPos(self->stockGuide, &self->panes[6].pos);
        CButtonGuide_SetWide(self->stockGuide, g_graphics->widescreen);
        self->buttonGuide = self->stockGuide;
    }
    {
        /* model that shows whether deck or trunk is open */
        EditDeckIcon *icon = &self->icons[0];
        void *object = operator_new(0x34, 1);

        if (object != NULL) {
            object = Model_ctorResByName(object, self->res, "e_m01");
        }
        icon->model = object;
        Model_SetZTest(icon->model, 1);
        icon->visible = 1;
        texture = G3dResource_GetResTexByName(self->res, "main01_06");
        Model_BindTexture(icon->model, &texture);
        object = operator_new(0x28, 1);
        if (object != NULL) {
            object = Anm_ctorName(object, self->res, icon->model, 0, "e_m01_01", 1);
        }
        self->anims[0] = object;
        /* the animations do not run; CDekkiEditView_SetMode sets their frame (0 deck, 1 trunk) */
        Anm_Stop(self->anims[0]);
        Anm_SetRate(self->anims[0], 0.0f);
        object = operator_new(0x28, 1);
        if (object != NULL) {
            object = Anm_ctorName(object, self->res, icon->model, 2, "e_m01_01", 1);
        }
        self->anims[1] = object;
        Anm_Stop(self->anims[1]);
        Anm_SetRate(self->anims[1], 0.0f);
        self->shownIcons[0] = icon;
        icon->pos = &self->panes[0].pos;
    }
    /* the layout model is only needed for the positions */
    CDekkiEditView_CreateListPanel(self, layoutModel);
    if (layoutModel != NULL) {
        Model_dtor(layoutModel, 1);
    }
    {
        /* texts for the header */
        TextRef refs[4] = {{17, 0, 1530}, {17, 1, 1424}, {17, 0, 1462}, {17, 0, 1463}};
        s32 i;

        for (i = 0; i < 4; i++) {
            self->texts[i] = TextData_GetText(gTextData, refs[i].file, refs[i].group, refs[i].index);
        }
    }
    /* models are squeezed on a wide screen */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    {
        CTextPaneSet *panes = &self->panes[0];
        s32 x, y, width, height;
        s32 centerX;
        u32 k;

        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        /* move the header text panes towards the middle by the same factor */
        centerX = (x + width) / 2;
        for (k = 0; k < panes->count; k++) {
            CTextPaneSet_GetPane(panes, k)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, k)->pos.x - centerX) + centerX;
        }
    }
}
