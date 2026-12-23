extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *ProfileDataCtrl_ctor(void *self, u8 mode);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void MenuData_PlayBgm(void *self, s32 track);
s32 TextData_Create(void);
void TextData_Load(void *self);
void FontMgr_LoadFont(void *self, s32 font);

/* First step of the task: creates the controller and requests the menu files, texts and fonts. The loading goes
 * on in the background and is awaited in the main step. */
s32 CProfileDataTask_Init(CProfileDataTask *self) {
    void *ctrl;

    self->base.step = 0;
    /* The controller gets the mode: 1 loads the chosen slot, 0 does not. */
    ctrl = operator_new(0x34, 0);
    if (ctrl != NULL) {
        ctrl = ProfileDataCtrl_ctor(ctrl, self->mode);
    }
    self->ctrl = ctrl;
    /* The menu files may still be there from the screen before; then only the music is started. */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    } else {
        MenuData_PlayBgm(gMenuData, 0);
    }
    self->menuBase = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    /* Fonts 1 and 2 are needed. */
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}
