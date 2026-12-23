/* game/menu/tune_keybord_dwhell_task__80117E20.c: CKeybordDwhellMenu_Start. Belongs to game/menu/tune_keybord_dwhell_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80117E20 size 0x124 tested: title and view creation | live: one call after loading, before the first Exec; the screen title and list appear then */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
u8 *GameData_GetActiveSlot(void *gameData);
void *CKeyboardWindow_ctor(void *self);
void CKeyboardWindow_Create(void *self, void *menuCommon);
extern void *gTextData;
extern void *gGameData;
extern void *g_sceneManager;
extern s32 lbl_803B17A0[2];
extern s32 lbl_803B17A8[2];
extern s32 lbl_803B17B0[2];

typedef struct CKeybordDwhellMenu {
    void *menuCommon;
    CKeyboardWindow *keyboard;
    s32 isRunning;
    s32 unkC;
    s32 step;
    u8 unk14;
    const char *texts[2];   /* title, help */
    u8 visible;
    u8 unk21;
    u8 fromStory;
} CKeybordDwhellMenu;

/* Opens the screen where the player types the name of the Duel Runner. The name can have up to 12 characters. */
void CKeybordDwhellMenu_Start(CKeybordDwhellMenu *self, void *menuCommon) {
    void *textData;
    void *window;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    textData = gTextData;
    if (textData != NULL) {
        /* text 0 is the title, text 1 the help line */
        for (i = 0; i < 2; i++) {
            self->texts[i] = TextData_GetText(textData, lbl_803B17A0[i], lbl_803B17A8[i], lbl_803B17B0[i]);
        }
    }
    MenuData_SetTitle(self->menuCommon, self->texts[0]);
    /* on-screen keyboard */
    window = operator_new(sizeof(CKeyboardWindow), 0);
    if (window != NULL) {
        window = CKeyboardWindow_ctor(window);
    }
    self->keyboard = window;
    CKeyboardWindow_Create(window, self->menuCommon);
    CKeyboardWindow_Reset(self->keyboard);
    CKeyboardWindow_SetMaxLength(self->keyboard, 12);
    CKeyboardWindow_SetHelp(self->keyboard, self->texts[1]);
    /* not a new profile: start with the present name (+0x24 in the save slot) */
    if (self->fromStory == 0) {
        CKeyboardWindow_SetText(self->keyboard, GameData_GetActiveSlot(gGameData) + 0x24);
    }
    self->step = 0;
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unkC = 0;
    self->isRunning = 1;
    self->unk21 = 1;
}
