/* game/menu/tune_player_edit_task__80114E9C.c: CPlayerEditMenu_Start. Belongs to game/menu/tune_player_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80114E9C size 0x118 tested: title and view creation | live: one call after loading, before the first Exec; the screen title and list appear then */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
void MenuData_SetHelpText(void *menuData, const char *text);
void *CRidePreview_ctor(void *preview);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1760[1];
extern s32 lbl_803B1764[1];
extern s32 lbl_803B1768[1];

typedef struct CPlayerEditView {
    u8 unk0[0xE4];
    s32 cursor;
} CPlayerEditView;

typedef struct CPlayerEditMenu {
    MenuObject base;
    void *preview;
} CPlayerEditMenu;

/* unk21 of MenuObject: opened from the story */
void *CPlayerEditView_ctor(void *view, u8 fromStory);
void CPlayerEditView_Create(void *view, void *menuCommon);
void CPlayerEditView_Reset(void *view);
s32 CPlayerEditView_GetIndex(void *view);
void CRidePreview_SetRider(void *preview, s16 character, s16 costume);

/* Opens the "Character Design" screen: sets the title, creates the list and the 3D preview and shows the
 * current look of the player. menuCommon is the common menu data. */
void CPlayerEditMenu_Start(CPlayerEditMenu *self, void *menuCommon) {
    void *object;
    void *textData;
    s32 i;

    self->base.menuCommon = menuCommon;
    self->base.visible = 1;
    textData = gTextData;
    /* title text; the table has one entry */
    if (textData != NULL) {
        for (i = 0; i < 1; i++) {
            (&self->base.title)[i] = TextData_GetText(textData, lbl_803B1760[i], lbl_803B1764[i], lbl_803B1768[i]);
        }
    }
    MenuData_SetTitle(self->base.menuCommon, self->base.title);
    MenuData_SetHelpText(self->base.menuCommon, NULL);
    /* list; byte 0x21 of the menu tells that the screen is part of a chain of screens */
    object = operator_new(0xF58, 0);
    if (object != NULL) {
        object = CPlayerEditView_ctor(object, ((u8 *)self)[0x21]);
    }
    self->base.view = object;
    CPlayerEditView_Create(object, self->base.menuCommon);
    CPlayerEditView_Reset(self->base.view);
    self->base.result = ((CPlayerEditView *)self->base.view)->cursor;
    self->base.unk18 = 0;
    /* 3D preview with one view */
    object = operator_new(0x244, 0);
    if (object != NULL) {
        object = CRidePreview_ctor(object);
    }
    self->preview = object;
    CRidePreview_Load(object);
    CRidePreview_SetViewCount(self->preview, 1);
    CRidePreview_SetRiderEditView(self->preview);
    /* character 0 = the player; the list index is the look */
    CRidePreview_SetRider(self->preview, 0, CPlayerEditView_GetIndex(self->base.view));
    SceneManager_GetLayer(g_sceneManager, 10);
    self->base.state = 1;
    self->base.unk10 = 0;
}
