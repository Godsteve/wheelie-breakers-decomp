/* game/menu/menu_deck_view__800D2454.c: CDeckView_CreateModels. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D2454 size 0x4FC tested: 6 button models e_m24 with anims | live: off: model pointers missing, list does not open */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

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
    Anm *anims[6];              /* 0x10 */
} DeckButton; /* size 0x28 */
typedef struct DeckView {
    void *menuData;             /* 0x0000 */
    DeckCard cards[25];         /* 0x0004 */
    DeckButton buttons[6];      /* 0x3204 */
    DeckPart parts[3];          /* 0x32F4 */
    void *cursorModel;          /* 0x3324 */
    Vec3f cursorPos;            /* 0x3328 */
    Anm *cursorAnim;            /* 0x3334 */
    void *setModel;             /* 0x3338 */
    Anm *setAnim;               /* 0x333C */
    void *kindModels[25];       /* 0x3340 */
    CTextPaneSet *panes;        /* 0x33A4 */
    CTextPaneSet *buttonPanes;  /* 0x33A8 */
    s32 unk33AC;
    s32 unk33B0;
    CCardDetailPanel *detailPanel; /* 0x33B4 */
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

void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *self, void **texture);
void Model_SetAnim(void *self, void *anmObj);
void *G3dResource_GetResTexByName(void *self, const char *name);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void Anm_Restart(Anm *self);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
CNewMark *CNewMark_ctor(void *self, void *menuData);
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
extern void *gMenuData;
extern const char lbl_802576D8[]; /* "e_m24" at 0x1C, "main01_06" 0x22, "e_m26" 0x2C, "e_m26_01" 0x32, "e_m09_01" 0x3B */
extern const char *lbl_803B14FC;  /* "C_dsd01" */

/* model and texture of one part */
typedef struct PartName {
    const char *model;
    const char *texture;
} PartName;

/* the two name tables of CDeckView_CreatePanes, which begin the constants of this file */
extern const char *const sPaneNodeNames[10] = {"Model7", "Model11", "Model37", "Model8", "Model1", "Model2", "Model3", "Model4", "Model5", "Model6"};
extern const char *const sButtonNodeNames[4] = {"Model10", "Model9", "Model7", "Model8"};

/* Loads the models of the deck view and hands the panes to the card detail panel. */
void CDeckView_CreateModels(DeckView *self) {
    void *texture = NULL;
    const char *buttonAnmNames[6] = {"m32_01", "m32_02", "m32_03", "m32_01", "m32_02", "m32_03"};
    s32 buttonAnmKinds[6] = {2, 2, 2, 0, 0, 0};

    for (s32 i = 0; i < 6; i++) {
        DeckButton *button = &self->buttons[i];
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, lbl_802576D8 + 0x1C);
        }
        button->model = model;
        texture = G3dResource_GetResTexByName(self->res, lbl_802576D8 + 0x22);
        Model_BindTexture(button->model, &texture);
        for (s32 j = 0; j < 6; j++) {
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, button->model, buttonAnmKinds[j], buttonAnmNames[j], 0);
            }
            button->anims[j] = (Anm *)anm;
        }
        Model_SetAnim(button->model, Anm_GetObj(button->anims[1]));
        Anm_SetFrame(button->anims[4], button->anims[4]->length);
        Model_SetAnim(button->model, Anm_GetObj(button->anims[4]));
    }
    void *cursorModel = operator_new(0x34, 1);
    if (cursorModel != NULL) {
        cursorModel = Model_ctorResByName(cursorModel, self->res, lbl_802576D8 + 0x2C);
    }
    self->cursorModel = cursorModel;
    texture = G3dResource_GetResTexByName(self->res, lbl_802576D8 + 0x22);
    Model_BindTexture(self->cursorModel, &texture);
    void *cursorAnim = operator_new(0x28, 1);
    if (cursorAnim != NULL) {
        cursorAnim = Anm_ctorName(cursorAnim, self->res, self->cursorModel, 0, lbl_802576D8 + 0x32, 1);
    }
    self->cursorAnim = (Anm *)cursorAnim;
    Anm_Stop(self->cursorAnim);
    Anm_SetRate(self->cursorAnim, 0.0f);
    {
        static const char sMain0106[] = "main01_06";
        PartName partNames[3] = {{"e_m25", sMain0106}, {"e_m22", sMain0106}, {"e_m23", sMain0106}};

        for (s32 i = 0; i < 3; i++) {
            DeckPart *part = &self->parts[i];
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, partNames[i].model);
            }
            part->model = model;
            texture = G3dResource_GetResTexByName(self->res, partNames[i].texture);
            Model_BindTexture(part->model, &texture);
        }
        static const PartName sSetName = {"e_m27", sMain0106};
        PartName setName = sSetName;
        void *setModel = operator_new(0x34, 1);
        if (setModel != NULL) {
            setModel = Model_ctorResByName(setModel, self->res, setName.model);
        }
        self->setModel = setModel;
        texture = G3dResource_GetResTexByName(self->res, setName.texture);
        Model_BindTexture(self->setModel, &texture);
    }
    void *setAnim = operator_new(0x28, 1);
    if (setAnim != NULL) {
        setAnim = Anm_ctorName(setAnim, self->res, self->setModel, 2, lbl_802576D8 + 0x3B, 1);
    }
    self->setAnim = (Anm *)setAnim;
    Anm_Restart(self->setAnim);

    void *detailPanel = operator_new(0xE0, 1);
    if (detailPanel != NULL) {
        detailPanel = CCardDetailPanel_ctor(detailPanel);
    }
    self->detailPanel = (CCardDetailPanel *)detailPanel;
    CCardDetailPanel_Create(self->detailPanel);
    CCardDetailPanel_SetFramePos(self->detailPanel, &self->buttonPanes[1].pos);
    CCardDetailPanel_SetIconPos(self->detailPanel, &self->buttonPanes[3].pos);
    CCardDetailPanel_SetLevelIconPos(self->detailPanel, &self->buttonPanes[2].pos);
    CTextPaneSet *statPanes = &self->buttonPanes[3];
    CCardDetailPanel_SetLabelPanes(self->detailPanel, CTextPaneSet_GetPane(statPanes, 0), CTextPaneSet_GetPane(statPanes, 1), CTextPaneSet_GetPane(statPanes, 2));
    CTextPaneSet *panes = &self->buttonPanes[1];
    CCardDetailPanel_SetLevelPane(self->detailPanel, CTextPaneSet_GetPane(panes, 3));
    CCardDetailPanel_SetMonsterTypePane(self->detailPanel, CTextPaneSet_GetPane(panes, 2));
    CCardDetailPanel_SetDescriptionPane(self->detailPanel, CTextPaneSet_GetPane(panes, 1));
    CCardDetailPanel_SetNamePane(self->detailPanel, CTextPaneSet_GetPane(panes, 0));

    memset(self->newMarks, 0, sizeof(self->newMarks));
    for (s32 i = 0; i < 6; i++) {
        void *mark = operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = (CNewMark *)mark;
    }
    for (s32 i = 0; i < 25; i++) {
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, lbl_803B14FC);
        }
        self->kindModels[i] = model;
    }
    self->selectedButton = 0;
}
}
#pragma cplusplus reset
