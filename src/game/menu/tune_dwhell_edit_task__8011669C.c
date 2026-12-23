/* game/menu/tune_dwhell_edit_task__8011669C.c: CDWhellEditMenu_Start. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011669C size 0x118 tested: title and view creation | live: one call after loading, before the first Exec; the screen title and list appear then */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
void MenuData_SetHelpText(void *menuData, const char *text);
void *CRidePreview_ctor(void *preview);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1780[1];
extern s32 lbl_803B1784[1];
extern s32 lbl_803B1788[1];

typedef struct CDWhellEditView {
    u8 unk0[0xE0];
    s32 cursor;
} CDWhellEditView;

typedef struct CDWhellEditMenu {
    MenuObject base;
    void *preview;
} CDWhellEditMenu;

void *CDWhellEditView_ctor(void *view);
void CDWhellEditView_Create(void *view, void *menuCommon);
void CDWhellEditView_Reset(void *view);
s32 CDWhellEditView_GetIndex(void *view);
void CRidePreview_SetBike(void *preview, s32 view, s16 bike, s16 colour);

/* Opens the Duel Runner design menu once its files are loaded: sets the title, builds the list and makes the 3D
 * preview of the rider on the Duel Runner. */
void CDWhellEditMenu_Start(CDWhellEditMenu *self, void *menuCommon) {
    void *object;
    void *textData;
    s32 i;

    self->base.menuCommon = menuCommon;
    self->base.visible = 1;
    /* the title text */
    textData = gTextData;
    if (textData != NULL) {
        for (i = 0; i < 1; i++) {
            (&self->base.title)[i] = TextData_GetText(textData, lbl_803B1780[i], lbl_803B1784[i], lbl_803B1788[i]);
        }
    }
    MenuData_SetTitle(self->base.menuCommon, self->base.title);
    MenuData_SetHelpText(self->base.menuCommon, NULL);
    /* the list on the screen */
    object = operator_new(0xF50, 0);
    if (object != NULL) {
        object = CDWhellEditView_ctor(object);
    }
    self->base.view = object;
    CDWhellEditView_Create(object, self->base.menuCommon);
    CDWhellEditView_Reset(self->base.view);
    self->base.result = ((CDWhellEditView *)self->base.view)->cursor;
    self->base.unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    /* the preview, which starts with the runner under the cursor */
    object = operator_new(0x244, 0);
    if (object != NULL) {
        object = CRidePreview_ctor(object);
    }
    self->preview = object;
    CRidePreview_Load(object);
    CRidePreview_SetViewCount(self->preview, 1);
    CRidePreview_SetRiderEditView(self->preview);
    CRidePreview_SetBike(self->preview, 0, 0, CDWhellEditView_GetIndex(self->base.view));
    /* state 1: read the buttons */
    self->base.state = 1;
    self->base.unk10 = 0;
}
