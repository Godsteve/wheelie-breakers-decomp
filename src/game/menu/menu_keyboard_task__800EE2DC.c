/* game/menu/menu_keyboard_task__800EE2DC.c: CKeybordTask_Init. Belongs to game/menu/menu_keyboard_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EE2DC size 0x98 proven: vtable slot +30 of RTTI class CKeybordTask */
#include "wb/menu.h"

extern void *gMenuData;
extern void *gTextData;
extern void *gFontMgr;
void *operator_new(u32 size, s32 heap);
void *CKeybord_ctor(void *self, u8 mode);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
s32 TextData_Create(void);
void TextData_Load(void *self);
void FontMgr_LoadFont(void *self, s32 font);

typedef struct KeybordTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ s32 step;
    /* 0x1C */ void *keyboard;
    /* 0x20 */ void *menuCommon;
    /* 0x24 */ u8 mode;
} KeybordTask;

/* First step of the player name task: creates the screen object and starts loading menu data (only if it is not
 * there yet), texts and two fonts. */
s32 CKeybordTask_Init(KeybordTask *self) {
    void *keyboard;

    self->step = 0;
    keyboard = operator_new(0x24, 0);
    if (keyboard != NULL) {
        keyboard = CKeybord_ctor(keyboard, self->mode);
    }
    self->keyboard = keyboard;
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->menuCommon = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}
