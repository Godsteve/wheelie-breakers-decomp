/* game/menu/menu_card_info_window__800CF444.c: CCardInfoWindow_WaitLoad. Belongs to game/menu/menu_card_info_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800CF444 size 0x7B4 tested: polls text and menu archive, builds e6100, 126 thumbs once, returns 1 | live: off: models are never made, card details empty */
#include "wb/menu.h"

/* wb-in-file: only the same behind its real neighbours */
#pragma readonly_strings on
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CardRecord CardRecord;
typedef struct WindowModel {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    u8 isVisible;               /* 0x10 */
} WindowModel; /* size 0x14 */
typedef struct WindowPart {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    u8 isVisible;               /* 0x10 */
    struct Anm **anims;         /* 0x14 */
    s32 animCount;              /* 0x18 */
} WindowPart; /* size 0x1C */
typedef struct CardInfoWindow {
    WindowModel models[3];      /* 0x000 */
    CCardThumb *thumbs[126];    /* 0x03C one picture per card */
    CCardThumb *thumb;          /* 0x234 the shown card */
    const CardRecord *card;     /* 0x238 */
    s32 unk23C;
    const char *title;          /* 0x240 */
    u8 unk244;
    u8 isLoaded;                /* 0x245 */
    CTextPaneSet *panes;        /* 0x248 name, effect, status values, picture */
    WindowPart parts[3];        /* 0x24C one mark per status value; the last one also marks a trap */
    CTextPaneSet *textPane;     /* 0x2A0 */
    const char *texts[4];       /* 0x2A4 */
    VEC3 scale;                 /* 0x2B4 */
    CButtonGuide *buttonGuide;  /* 0x2C0 */
    CTextPaneSet *guidePane;    /* 0x2C4 */
    CNewMark *newMark;          /* 0x2C8 */
    u8 isNew;                   /* 0x2CC */
    void *res;                  /* 0x2D0 */
} CardInfoWindow;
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
void Model_dtor(void *self, s32 flag);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);

static inline CTextPaneSet *CTextPaneSet_NewArray(s32 count) {
    return (CTextPaneSet *)__construct_new_array(operator_new_array(count * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), count);
}
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
extern void *gMenuData;
extern void *gTextData;
extern const char lbl_80256F88[]; /* "e6100", 0x6 "Model1", 0xD "BtnHelp" */
s32 TextData_IsReady(void *self);
s32 MenuData_IsReady(void *self);
void *MenuData_GetFile(void *self, s32 index);
const char *TextData_GetText(void *self, s32 group, s32 sub, s32 id);
void *G3dResource_ctor(void *self, void *data);
void *G3dResource_GetResTexByName(void *self, const char *name);
void Model_BindTexture(void *self, void **texture);
void Model_SetZTest(void *self, s32 enable);
struct Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(struct Anm *self);
void Anm_SetRate(struct Anm *self, f32 rate);
CCardThumb *CCardThumb_ctor(void *self);
void CCardThumb_SetCard(CCardThumb *self, u8 card);
void CCardThumb_SetSize(CCardThumb *self, u32 size);
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);
CNewMark *CNewMark_ctor(void *self, void *menuData);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);

typedef struct WindowModelEntry {
    const char *model;
    const char *texture;
    s32 pane;
} WindowModelEntry;
typedef struct WindowPartEntry {
    const char *model;
    const char *texture;
    u8 animCount;
    const char *anim;
} WindowPartEntry;

static inline void *MenuData_Get(void) { return gMenuData; }

/* a model that is only needed while a view is created */
typedef struct LayoutFile {
    void *model;
} LayoutFile;

/* Creates the window once its files are loaded; 1 when it can be used. */
s32 CCardInfoWindow_WaitLoad(CardInfoWindow *self) {
    if (!TextData_IsReady(gTextData)) {
        return 0;
    }
    if (!MenuData_IsReady(gMenuData)) {
        return 0;
    }
    if (self->isLoaded == 1) {
        return 1;
    }

    void *menuData = MenuData_Get();
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(menuData, 0));
    }
    self->res = res;
    LayoutFile layout;
    layout.model = operator_new(0x34, 1);
    if (layout.model != NULL) {
        layout.model = Model_ctorResByName(layout.model, self->res, lbl_80256F88);
    }
    const char *nodeNames[4] = {"Model2", "Model3", "Model4", "Model5"};
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre = (x + width) / 2;
    ResNode node = NULL;
    self->panes = CTextPaneSet_NewArray(4);
    CTextPaneSet *panes;
    s32 i;
    for (i = 0; i < 4; i++) {
        Model_FindNode(layout.model, nodeNames[i], &node);
        CTextPaneSet_CreateFromNode(&self->panes[i], &node);
        panes = &self->panes[i];
        for (u32 j = 0; j < panes->count; j++) {
            CTextPaneSet_GetPane(panes, j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, j)->pos.x - centre) + centre;
            CTextPaneSet_GetPane(panes, j)->scale.x = self->scale.x * CTextPaneSet_GetPane(panes, j)->scale.x;
        }
    }
    CTextPaneSet *textPane = (CTextPaneSet *)operator_new(sizeof(CTextPaneSet), 1);
    if (textPane != NULL) {
        textPane = CTextPaneSet_ctor(textPane);
    }
    self->textPane = textPane;
    Model_FindNode(layout.model, lbl_80256F88 + 0x6, &node);
    CTextPaneSet_CreateFromNode(self->textPane, &node);
    panes = self->textPane;
    for (u32 j = 0; j < panes->count; j++) {
        CTextPaneSet_GetPane(panes, j)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, j)->pos.x - centre) + centre;
        CTextPaneSet_GetPane(panes, j)->scale.x = self->scale.x * CTextPaneSet_GetPane(panes, j)->scale.x;
    }
    CTextPaneSet *guidePane = (CTextPaneSet *)operator_new(sizeof(CTextPaneSet), 1);
    if (guidePane != NULL) {
        guidePane = CTextPaneSet_ctor(guidePane);
    }
    self->guidePane = guidePane;
    Model_FindNode(layout.model, lbl_80256F88 + 0xD, &node);
    CTextPaneSet_CreateFromNode(self->guidePane, &node);
    if (layout.model != NULL) {
        Model_dtor(layout.model, 1);
    }

    Vec3f thumbPos;
    memcpy(&thumbPos, &self->panes[3].pos, sizeof(Vec3f));
    for (s32 i = 0; i < 126; i++) {
        CCardThumb *thumb = (CCardThumb *)operator_new(sizeof(CCardThumb), 1);
        if (thumb != NULL) {
            thumb = CCardThumb_ctor(thumb);
        }
        self->thumbs[i] = thumb;
        CCardThumb_SetCard(self->thumbs[i], i);
        CCardThumb_SetSize(self->thumbs[i], 3);
        CCardThumb_SetPos(self->thumbs[i], &thumbPos);
    }
    self->thumb = self->thumbs[0];

    CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 8, menuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->guidePane->pos);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);

    WindowModelEntry modelTable[3] = {{"e_11", "main01_06", 0}, {"e_12", "main01_06", 1}, {"e_13", "main01_06", 2}};
    void *texture = NULL;
    for (s32 i = 0; i < 3; i++) {
        WindowModel *target = &self->models[i];
        target->isVisible = 1;
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, modelTable[i].model);
        }
        target->model = model;
        texture = G3dResource_GetResTexByName(self->res, modelTable[i].texture);
        Model_BindTexture(target->model, &texture);
        memcpy(&target->pos, &self->panes[modelTable[i].pane].pos, sizeof(Vec3f));
    }

    VEC3 markPos;
    memcpy(&markPos, &self->panes[3].pos, sizeof(VEC3));
    CNewMark *newMark = (CNewMark *)operator_new(sizeof(CNewMark), 1);
    if (newMark != NULL) {
        newMark = CNewMark_ctor(newMark, menuData);
    }
    self->newMark = newMark;
    CNewMark_SetPos(self->newMark, &markPos);

    WindowPartEntry partTable[3] = {{"e_m33", "main01_06", 1, "e_m29_01"}, {"e_m33", "main01_06", 1, "e_m29_02"}, {"e_m33", "main01_06", 1, "e_m29_03"}};
    void *partTexture = NULL;
    for (s32 i = 0; i < 3; i++) {
        WindowPart *part = &self->parts[i];
        const WindowPartEntry &entry = partTable[i];
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, entry.model);
        }
        part->model = model;
        Model_SetZTest(model, 1);
        memcpy(&part->pos, &self->textPane->pos, sizeof(Vec3f));
        part->isVisible = 0;
        partTexture = G3dResource_GetResTexByName(self->res, entry.texture);
        Model_BindTexture(part->model, &partTexture);
        part->anims = (struct Anm **)operator_new_array(entry.animCount * sizeof(void *), 1);
        part->animCount = entry.animCount;
        for (s32 j = 0; j < part->animCount; j++) {
            struct Anm *anm = (struct Anm *)operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, part->model, 4, entry.anim, 1);
            }
            part->anims[j] = anm;
            Anm_Stop(part->anims[j]);
            Anm_SetRate(part->anims[j], 0.0f);
        }
    }

    void *textData = gTextData;
    self->title = NULL;
    self->title = TextData_GetText(textData, 0x11, 3, 0x5B8);
    s32 groups[4] = {0x11, 0x11, 0x11, 0x11};
    s32 subs[4] = {0, 0, 0, 0};
    s32 ids[4] = {0x1edc, 0x1edd, 0x1ede, 0x3fe};
    for (s32 i = 0; i < 4; i++) {
        self->texts[i] = TextData_GetText(gTextData, groups[i], subs[i], ids[i]);
    }
    CTextPaneSet_GetPane(self->panes, 2)->pos.z += 5.0f;
    self->isLoaded = 1;
    return 1;
}
}
#pragma cplusplus reset
