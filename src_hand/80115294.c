extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *CPlayerEditMenu_ctor(void *self, u8 fromStory);

typedef struct CPlayerEditTask {
    MenuTask task;
    u8 fromStory;
} CPlayerEditTask;

/* Prepares the "Character Design" screen: creates the menu and starts loading the menu files (if they are not
 * there yet), texts and fonts. Always returns 0. */
s32 CPlayerEditTask_Init(CPlayerEditTask *self) {
    void *menu;

    self->task.step = 0;
    menu = operator_new(0x28, 0);
    if (menu != NULL) {
        menu = CPlayerEditMenu_ctor(menu, self->fromStory);
    }
    self->task.menu = menu;
    /* common menu files with the menu music */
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
