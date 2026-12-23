extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *StoryTitleCtrl_ctor(void *self);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void MenuData_StopBgm(void *self);
s32 TextData_Create(void);
void TextData_Load(void *self);
void FontMgr_LoadFont(void *self, s32 font);

/* First step of the stage title task: creates the controller, stops the menu music and requests menu files,
 * texts and fonts. The loading goes on in the background and is awaited in the main step. */
s32 CStoryTitleTask_Init(MenuTask *self) {
    void *ctrl;

    self->base.step = 0;
    ctrl = operator_new(0x28, 0);
    if (ctrl != NULL) {
        ctrl = StoryTitleCtrl_ctor(ctrl);
    }
    self->ctrl = ctrl;
    /* The menu files may still be there from the screen before. */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->menuBase = gMenuData;
    MenuData_StopBgm(self->menuBase);
    TextData_Create();
    TextData_Load(gTextData);
    /* Fonts 1 and 2 are needed. */
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}
