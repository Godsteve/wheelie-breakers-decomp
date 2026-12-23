/* game/menu/tune_dwhell_tune_edit__800CE0D0.c: CDwhellTuneView_CreateModels. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CE0D0 size 0x540 tested: 9 static and 6 animated models from table 80256D70 | live: off: model pointers missing, screen does not open */
#include "wb/menu.h"

#pragma readonly_strings on
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct TuneViewModel {
    void *model;                /* 0x0 */
    CTextPaneSet *pane;         /* 0x4 position in the layout */
    u8 isVisible;               /* 0x8 */
} TuneViewModel; /* size 0xC */
struct Anm;
typedef struct TuneViewPart {
    void *model;                /* 0x00 */
    CTextPaneSet *pane;         /* 0x04 */
    u8 isVisible;               /* 0x08 */
    struct Anm **anims;              /* 0x0C */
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
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
struct Anm {
    void *res;                  /* 0x00 */
    void *anmObj[5];            /* 0x04 */
    s32 ownsRes;                /* 0x18 */
    s32 kind;                   /* 0x1C 0 chr, 1 clr, 2 texsrt, 3 texpat, 4 vis */
    s32 maxFrame;               /* 0x20 */
    f32 rate;                   /* 0x24 */
}; /* size 0x28 */
typedef struct TuneGameData {
    u8 unk0[0x7B36];
    u8 player;                  /* 0x7B36 0: first player */
} TuneGameData;
extern TuneGameData *gGameData;
extern void *gMenuData;
extern const char lbl_80256E98[]; /* 0x6 "e_m20_01", 0xF "e_m20_02", 0x18 "e_m20_03", 0x21 "e_m28_01", 0x2A "e_m09_01" */
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *self, void **texture);
void Model_SetZTest(void *self, s32 enable);
void *G3dResource_GetResTexByName(void *self, const char *name);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void Anm_SetFrame(Anm *self, f32 frame);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);

typedef struct ModelEntry {
    const char *model;
    const char *texture;
    u8 pane;
} ModelEntry;
typedef struct PartEntry {
    const char *model;
    const char *texture;
    u8 pane;
    u8 animCount;
} PartEntry;

static const char *const sPaneNodes[14] = {
    "Model1", "Model2", "Model3", "BtnHelp", "Model10", "Model11", "Model12", "Model13", "Model4", "Model5", "Model6", "Model7",
    "Model8", "Model9",
};

/* Creates the models of the screen, their animations and the button help. */
void CDwhellTuneView_CreateModels(TuneView *self) {
    void *texture = NULL;
    ModelEntry models[9] = {
        {"e_m14", "main01_06", 0}, {"e_m15", "main01_06", 1}, {"e_m16", "main01_06", 2}, {"e_m18", "main01_11", 4}, {"e_m19", "main01_06", 8},
        {"e_m19", "main01_06", 9}, {"e_m19", "main01_06", 10}, {"e_m19", "main01_06", 11}, {"e_m19", "main01_06", 12},
    };

    {
        for (s32 i = 0; i < 9; i++) { TuneViewModel *target = &self->models[i];
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, models[i].model);
            }
            target->model = model;
            target->pane = &self->panes[models[i].pane];
            target->isVisible = 1;
            texture = G3dResource_GetResTexByName(self->res, models[i].texture);
            Model_BindTexture(target->model, &texture);
        }
    }

    PartEntry parts[6] = {
        {"e_m20", "main01_06", 5, 3}, {"e_m20", "main01_06", 6, 3}, {"e_m20", "main01_06", 7, 3}, {"e_m28", "main01_11", 13, 3}, {"C_m35", "main01_11", 0, 2},
        {"e_m17", "main01_06", 8, 1},
    };

    for (s32 i = 0; i < 6; i++) { TuneViewPart *part = &self->parts[i];
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, parts[i].model);
        }
        part->model = model;
        part->pane = &self->panes[parts[i].pane];
        part->isVisible = 1;
        part->anims = (Anm **)operator_new_array(parts[i].animCount * sizeof(void *), 1);
        part->animCount = parts[i].animCount;
        switch (i) {
        case 0:
        case 1:
        case 2:
            texture = G3dResource_GetResTexByName(self->res, parts[i].texture);
            Model_BindTexture(part->model, &texture);
            {
                Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 0, lbl_80256E98 + 0x6, 1);
                }
                part->anims[0] = anm;
            }
            Anm_Stop((Anm *)part->anims[0]);
            Anm_SetRate((Anm *)part->anims[0], 0.0f);
            {
                Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 2, lbl_80256E98 + 0xF, 1);
                }
                part->anims[1] = anm;
            }
            Anm_Stop((Anm *)part->anims[1]);
            Anm_SetRate((Anm *)part->anims[1], 0.0f);
            {
                Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 2, lbl_80256E98 + 0x18, 1);
                }
                part->anims[2] = anm;
            }
            Anm_Stop((Anm *)part->anims[2]);
            Anm_SetRate((Anm *)part->anims[2], 0.0f);
            break;
        case 3: {
            texture = G3dResource_GetResTexByName(self->res, parts[i].texture);
            Model_BindTexture(part->model, &texture);
            s32 kinds[3] = {0, 2, 4};

            for (s32 j = 0; j < 3; j++) {
                {
                    Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, part->model, kinds[j], lbl_80256E98 + 0x21, 1);
                    }
                    part->anims[j] = anm;
                }
                Anm_Stop((Anm *)part->anims[j]);
                Anm_SetRate((Anm *)part->anims[j], 0.0f);
            }
            Model_SetZTest(part->model, 1);
            part->isVisible = 0;
            break;
        }
        case 4: {
            texture = G3dResource_GetResTexByName(self->res, parts[i].texture);
            Model_BindTexture(part->model, &texture);
            s32 kinds[2] = {2, 2};
            const char *names[2] = {"C_m02L", "C_m02R"};

            for (s32 j = 0; j < 2; j++) {
                {
                    Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, part->model, kinds[j], names[j], 1);
                    }
                    part->anims[j] = anm;
                }
            }
            Anm_SetFrame((Anm *)part->anims[0], ((Anm *)part->anims[0])->maxFrame);
            Anm_SetFrame((Anm *)part->anims[1], ((Anm *)part->anims[1])->maxFrame);
            break;
        }
        case 5:
            {
                Anm *anm = (Anm *)operator_new(sizeof(Anm), 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 2, lbl_80256E98 + 0x2A, 1);
                }
                part->anims[0] = anm;
            }
            break;
        }
    }
    if (gGameData->player) {
        CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);

        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 2, gMenuData);
        }
        self->buttonGuide = guide;
    } else {
        CButtonGuide *guide = (CButtonGuide *)operator_new(0x2C, 1);

        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 14, gMenuData);
        }
        self->buttonGuide = guide;
    }
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
    CButtonGuide_SetPos(self->buttonGuide, &self->panes[3].pos);
}
}
#pragma cplusplus reset
