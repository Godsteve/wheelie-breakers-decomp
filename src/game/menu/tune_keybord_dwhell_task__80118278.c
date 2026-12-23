/* game/menu/tune_keybord_dwhell_task__80118278.c: CKeybordDwhellTask_Init. Belongs to game/menu/tune_keybord_dwhell_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80118278 size 0x98 proven: vtable slot +30 of RTTI class CKeybordDwhellTask */
#include "wb/menu.h"

extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *CKeybordDwhellMenu_ctor(void *self, u8 fromStory);

typedef struct CKeybordDwhellTask {
    MenuTask task;
    u8 fromStory;
} CKeybordDwhellTask;

/* Makes the name menu, and asks for the menu files, the texts and both fonts to be loaded. */
s32 CKeybordDwhellTask_Init(CKeybordDwhellTask *self) {
    void *menu;

    self->task.step = 0;
    menu = operator_new(0x24, 0);
    if (menu != NULL) {
        menu = CKeybordDwhellMenu_ctor(menu, self->fromStory);
    }
    self->task.menu = menu;
    /* the menu data is shared; load it only when no other screen has done so */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->task.menuCommon = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}
