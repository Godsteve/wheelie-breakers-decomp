/* game/race2/menu_main_menu_task__8008B88C.c: MainMenu_Init. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008B88C size 0x11C proven: creates MainMenuDisp */
#include "wb/race2.h"

void *operator_new(u32 size, s32 heap);
typedef struct MainMenu {
    MenuData *menuData; /* 0x0 */
    void *disp; /* 0x4 */
    s32 state; /* 0x8 */
    s32 cursor; /* 0xC */
    u8 unk10; /* 0x10 */
    u8 unk11[3];
    const char *text[7]; /* 0x14 title first, then one help line per button */
    u8 decided; /* 0x30 */
} MainMenu;
extern GameData *gGameData;
extern TextData *gTextData;
extern void *g_sceneManager;
extern s32 lbl_80268F40[]; /* text group per line */
extern s32 lbl_802A6938[]; /* sub group per line */
extern s32 lbl_80268F5C[]; /* text id per line */
void *MainMenuDisp_dtor(void *self, s32 flags);
void *MainMenuDisp_ctor(void *self);
void MainMenuDisp_Load(void *self, MenuData *menuData);
void MainMenuDisp_Start(void *self);
void MenuData_SetTitle(MenuData *self, const char *text);
void MenuData_SetHelpText(MenuData *self, const char *text);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);
void *SceneManager_GetLayer(void *self, s32 layer);

/* Sets up the main menu: texts, title and help line, menu picture and the cursor position from last time. */
void MainMenu_Init(MainMenu *self, MenuData *menuData) {
    TextData *textData;
    s32 i;
    void *disp;

    self->decided = 0;
    self->menuData = menuData;
    /* Remove an old picture first. */
    if (self->disp != NULL) {
        MainMenuDisp_dtor(self->disp, 1);
        self->disp = NULL;
    }
    textData = gTextData;
    if (textData != NULL) {
        /* Three tables give the group and number of each text. Text 0 is the title, 1 to 6 are the help lines. */
        for (i = 0; i < 7; i++) {
            self->text[i] = TextData_GetText(textData, lbl_80268F40[i], lbl_802A6938[i], lbl_80268F5C[i]);
        }
    }
    MenuData_SetTitle(self->menuData, self->text[0]);
    MenuData_SetHelpText(self->menuData, self->text[1]);
    disp = operator_new(0x2B4, 0);
    if (disp != NULL) {
        disp = MainMenuDisp_ctor(disp);
    }
    self->disp = disp;
    MainMenuDisp_Load(self->disp, self->menuData);
    MainMenuDisp_Start(self->disp);
    self->cursor = gGameData->menuCursor[2];
    self->unk10 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->state = 1;
}
