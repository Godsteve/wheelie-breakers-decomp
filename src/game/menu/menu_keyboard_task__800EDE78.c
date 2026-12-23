/* game/menu/menu_keyboard_task__800EDE78.c: CKeybord_Start. Belongs to game/menu/menu_keyboard_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EDE78 size 0x124 proven: creates CKeyboardWindow, texts, max 8 letters */
#include "wb/menu.h"

extern void *gTextData;
extern void *gGameData;
extern void *g_sceneManager;

typedef struct Keyboard {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *window;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15[3];
    /* 0x18 */ const char *title;
    /* 0x1C */ const char *help;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 startEmpty;  /* do not take over the player name */
} Keyboard;

const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, const char *title);
void *operator_new(u32 size, s32 heap);
void *CKeyboardWindow_ctor(void *self);
void CKeyboardWindow_Create(void *self, void *menuData);
void CKeyboardWindow_Reset(void *self);
void CKeyboardWindow_SetMaxLength(void *self, s32 length);
void CKeyboardWindow_SetHelp(void *self, const char *text);
void CKeyboardWindow_SetText(void *self, const char *text);
void *GameData_GetActiveSlot(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);

static s32 sTextFile[2] = {19, 19};
static s32 sTextGroup[2] = {0, 0};
static s32 sTextIndex[2] = {1683, 1206};

/* Starts the screen for typing the player name: sets title and help text and creates the keyboard window with
 * at most 8 letters. Unless startEmpty is set, the name from the save slot is already filled in. */
void CKeybord_Start(Keyboard *self, void *menuData) {
    void *textData;
    void *window;
    s32 i;

    self->menuData = menuData;
    self->unk20 = 1;
    textData = gTextData;
    if (textData != NULL) {
        /* title and help text */
        for (i = 0; i < 2; i++) {
            (&self->title)[i] = TextData_GetText(textData, sTextFile[i], sTextGroup[i], sTextIndex[i]);
        }
    }
    MenuData_SetTitle(self->menuData, self->title);
    /* keyboard window */
    window = operator_new(0x15B8, 0);
    if (window != NULL) {
        window = CKeyboardWindow_ctor(window);
    }
    self->window = window;
    CKeyboardWindow_Create(self->window, self->menuData);
    CKeyboardWindow_Reset(self->window);
    CKeyboardWindow_SetMaxLength(self->window, 8);
    CKeyboardWindow_SetHelp(self->window, self->help);
    if (self->startEmpty == 0) {
        /* the player name is 4 bytes after the start of the save slot */
        CKeyboardWindow_SetText(self->window, (char *)GameData_GetActiveSlot(gGameData) + 4);
    }
    self->unk10 = 0;
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unkC = 0;
    self->state = 1;
    self->unk21 = 1;
}
