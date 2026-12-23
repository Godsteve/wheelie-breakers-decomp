/* game/menu/menu_card_detail_panel_part2.c  0x8010E2CC-0x8010E670. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 8010E2CC size 0x3A4 proven: two frames and three icon parts from menu archive */
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct CardDetailFrame {
    void *model;
    Vec3f pos;
} CardDetailFrame;

typedef struct CardDetailIcon {
    void *model;
    Vec3f pos;
    void **anims;
    s32 animCount;
    s32 unk18;
} CardDetailIcon;

typedef struct CardDetailText {
    const char *text;
    CTextPane *pane;
} CardDetailText;

typedef struct CardDetailPanel {
    void *menuData;             /* 0x00 */
    void *res;
    CardDetailFrame frames[2];  /* 0x08 */
    CardDetailIcon icons[3];    /* 0x28 */
    void *newMark;              /* 0x7C */
    CCardThumb *thumb;
    u8 unk84;
    u8 unk85;
    CardDetailText texts[8];    /* 0x88 */
    Vec3f thumbOffset;          /* 0xC8 */
    Vec3f scale;                /* 0xD4 */
} CardDetailPanel;

typedef struct ModelNames {
    const char *model;
    const char *texture;
} ModelNames;

typedef struct IconNames {
    const char *model;
    const char *texture;
    u8 animCount;
    const char *anim;
} IconNames;

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;
} Graphics;

typedef struct TextIds {
    s32 id[8];
} TextIds;

typedef struct FrameNameTable {
    ModelNames name[2];
} FrameNameTable;

typedef struct IconNameTable {
    IconNames name[3];
} IconNameTable;

static char s_texture[16] = "main01_06";
static FrameNameTable s_frameNames = {{{"e_m31", s_texture}, {"e_m30", s_texture}}};
static char s_iconAnim1[12] = "e_m29_01";
static char s_iconAnim2[12] = "e_m29_02";
static char s_iconAnim3[16] = "e_m29_03";
static IconNameTable s_iconNames = {{
    {"e_m29", s_texture, 1, s_iconAnim1},
    {"e_m29", s_texture, 1, s_iconAnim2},
    {"e_m29", s_texture, 1, s_iconAnim3},
}};
static TextIds s_textFiles = {{17, 17, 17, -1, -1, -1, -1, 17}};
static TextIds s_textGroups = {{0, 0, 0, -1, -1, -1, -1, 0}};
static TextIds s_textIds = {{7900, 7901, 7902, -1, -1, -1, -1, 1022}};

extern Graphics *g_graphics;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *MenuData_GetFile(void *self, s32 index);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_SetZTest(void *self, s32 enabled);
void Model_BindTexture(void *self, void **texture);
void *Anm_ctorName(void *self, void *res, void *model, s32 type, const char *name, s32 heap);
void Anm_Stop(void *self);
void Anm_SetRate(void *self, f32 rate);
void *CNewMark_ctor(void *self, void *menuData);
void CNewMark_SetWide(void *self, s32 isWide);

/* Creates the small card box from the common menu file: two frames, three icons with their animations, the NEW
 * mark and eight fixed texts. The menu file must be loaded already. Always returns 1. */
s32 CCardDetailPanel_Create(CardDetailPanel *self) {
    self->menuData = gMenuData;
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(self->menuData, 0));
    }
    self->res = res;
    {
        void *texture = NULL;
        /* frames: model and texture from a table of names */
        FrameNameTable names = s_frameNames;

        CardDetailFrame *frame = self->frames;
        ModelNames *name = names.name;
        for (s32 i = 0; i < 2; i++, frame++, name++) {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, name->model);
            }
            frame->model = model;
            Model_SetZTest(frame->model, 1);
            texture = G3dResource_GetResTexByName(self->res, name->texture);
            Model_BindTexture(frame->model, &texture);
        }

        /* icons: the frame of the animation picks the picture of the icon */
        IconNameTable iconNames = s_iconNames;

        CardDetailIcon *icon = self->icons;
        IconNames *iconName = iconNames.name;
        for (s32 i = 0; i < 3; i++, icon++, iconName++) {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, iconName->model);
            }
            icon->model = model;
            Model_SetZTest(icon->model, 1);
            texture = G3dResource_GetResTexByName(self->res, iconName->texture);
            Model_BindTexture(icon->model, &texture);
            icon->anims = (void **)operator_new_array(iconName->animCount * sizeof(void *), 1);
            icon->animCount = iconName->animCount;
            for (s32 j = 0; j < icon->animCount; j++) {
                void *anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, icon->model, 4, iconName->anim, 1);
                }
                icon->anims[j] = anm;
                /* the animations never run by themselves */
                Anm_Stop(icon->anims[j]);
                Anm_SetRate(icon->anims[j], 0.0f);
            }
        }
    }
    /* NEW mark */
    void *newMark = operator_new(0x34, 1);
    if (newMark != NULL) {
        newMark = CNewMark_ctor(newMark, self->menuData);
    }
    self->newMark = newMark;
    CNewMark_SetWide(self->newMark, g_graphics->isWide);

    /* fixed texts; the ids come from three tables (file, group, index) */
    TextIds files = s_textFiles;
    TextIds groups = s_textGroups;
    TextIds indices = s_textIds;
    for (s32 i = 0; i < 8; i++) {
        self->texts[i].text = TextData_GetText(gTextData, files.id[i], groups.id[i], indices.id[i]);
    }
    return 1;
}
}
#pragma cplusplus reset
