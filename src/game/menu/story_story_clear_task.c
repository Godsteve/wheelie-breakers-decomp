/* game/menu/story_story_clear_task.c  0x800FCF28-0x800FD114. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryClearMenu_Draw(void *arg0);
s32 CStoryClearMenu_Exec(void *arg0);
s32 CStoryClearMenu_ExecInput(void *arg0);
void CStoryClearMenu_Start(MenuObject *self, void *menuCommon);
s32 CStoryClearMenu_ctor(void *arg0);
void *CStoryClearMenu_dtor(void *arg0, s32 arg1);
void CStoryClearView_Create(void *arg0, s32 arg1);
M2C_UNK CStoryClearView_Draw(s32, s32, u8);
void CStoryClearView_Reset(void *arg0);
void *CStoryClearView_ctor(void *view);
void *CStoryClearView_dtor(void *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
s32 TextData_GetText(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void __dl__FPv(s32 arg0);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B16D8[1];
extern s32 lbl_803B16DC[1];
extern s32 lbl_803B2028[1];
void *operator_new(u32 size, s32 heap);

/* 800FCF28 size 0x20 tested: clears members | live: task created from the main menu with CGame..Task_ctor(p,2): one call from the task Init, the object then goes to Start, Exec, Draw */
s32 CStoryClearMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800FCF48 size 0x88 tested: frees members then delete | live: one call with flag 1 on the same object when the screen is left with OK */
void *CStoryClearMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            CStoryClearView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            MenuDialogOk_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800FCFD0 size 0xAC tested: title and view creation | live: one call when loading is done, before the first Exec; it makes the view and the picture appears */
/* Opens the screen for the ending picture with Yusei after Story Mode: looks up its title text, creates the
 * view and shows it. menuCommon is the common menu data with the loaded files. */
void CStoryClearMenu_Start(MenuObject *self, void *menuCommon) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    /* title text; the table has one entry */
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B16D8[i], lbl_803B2028[i], lbl_803B16DC[i]);
        }
    }
    /* make the view and load its picture */
    view = operator_new(0x28, 0);
    if (view != NULL) {
        view = CStoryClearView_ctor(view);
    }
    self->view = view;
    CStoryClearView_Create(self->view, self->menuCommon);
    CStoryClearView_Reset(self->view);
    /* start values of the menu */
    self->result = 0;
    self->unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk10 = 0;
    self->state = 1;
}

/* 800FD07C size 0x48 tested: returns 0 when finished | live: off (returns 1): OK does nothing, the screen stays; on: OK leaves it */
s32 CStoryClearMenu_Exec(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CStoryClearMenu_ExecInput(arg0);
        break;
    }
    return var_r4;
}

/* 800FD0C4 size 0x50 tested: camera setup and draw | live: off: black screen */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void CStoryClearMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    CStoryClearView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager
