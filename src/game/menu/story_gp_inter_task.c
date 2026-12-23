/* game/menu/story_gp_inter_task.c  0x800F111C-0x800F1328. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPInterMenu_Draw(void *arg0);
void CGPInterMenu_Start(MenuObject *self, void *menuCommon);
s32 CGPInterMenu_ctor(void *arg0);
void *CGPInterMenu_dtor(void *arg0, s32 arg1);
void CGPInterView_Create(void *arg0, s32 arg1);
M2C_UNK CGPInterView_Draw(s32, s32, u8);
void CGPInterView_Reset(void *arg0);
void *CGPInterView_ctor(void *view);
void *CGPInterView_dtor(void *arg0, s32 arg1);
M2C_UNK MenuData_Draw(s32);
void MenuData_SetHelpText(void *menuCommon, const char *text);
void MenuData_SetTitle(void *menuCommon, const char *title);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
s32 TextData_GetText(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void __dl__FPv(s32 arg0);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1648[1];
extern s32 lbl_803B164C[1];
extern s32 lbl_803B2000[1];
void *operator_new(u32 size, s32 heap);

/* 800F111C size 0x20 tested: clears members | live: task created from the main menu with CGame..Task_ctor(p,2): one call from the task Init, the object then goes to Start, Exec, Draw */
s32 CGPInterMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800F113C size 0x88 tested: frees members then delete | live: one call with flag 1 on the same object when the screen is left with OK */
void *CGPInterMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            CGPInterView_dtor(temp_r3, 1);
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

/* 800F11C4 size 0xC4 tested: title and view creation | live: one call when loading is done, before the first Exec; it makes the view and the picture appears */
/* Starts the menu between two Grand Prix races: sets the title, removes the help line and creates the view. */
void CGPInterMenu_Start(MenuObject *self, void *menuCommon) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    if (gTextData != NULL) {
        /* the loop is written for several texts, but there is only one */
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B1648[i], lbl_803B2000[i], lbl_803B164C[i]);
        }
    }
    MenuData_SetTitle(self->menuCommon, self->title);
    MenuData_SetHelpText(self->menuCommon, NULL);
    view = operator_new(0x2A4, 0);
    if (view != NULL) {
        view = CGPInterView_ctor(view);
    }
    self->view = view;
    CGPInterView_Create(self->view, self->menuCommon);
    CGPInterView_Reset(self->view);
    self->result = 0;
    self->unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk10 = 0;
    /* 1 = the player can choose */
    self->state = 1;
}

/* 800F1288 size 0x48 tested: returns 0 when finished | live: off (returns 1): OK does nothing, the screen stays; on: OK leaves it */
typedef struct InterMenu {
    /* 0x0 */ u8 unk0_[0xC];
    /* 0xC */ s32 state;  /* 1 input, 2 closed */
} InterMenu;

s32 CGPInterMenu_ExecInput(InterMenu *self);

/* Runs one frame of the menu between two Grand Prix races. Only state 1 reads the buttons. Returns 0 when an
 * entry was chosen, otherwise 1. */
s32 CGPInterMenu_Exec(InterMenu *self) {
    s32 running = 1;

    switch (self->state) {
    case 2:
        break;
    case 1:
        running = CGPInterMenu_ExecInput(self);
        break;
    }
    return running;
}

/* 800F12D0 size 0x58 tested: camera setup and draw | live: off: black screen */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void CGPInterMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CGPInterView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager
