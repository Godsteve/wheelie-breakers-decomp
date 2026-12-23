typedef struct RemoteSave {
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
} RemoteSave;

extern void *gFontMgr;
extern void *gMenuData;
void MenuData_Load(void *self);

/* Starts loading what the "write to Wii Remote" screen needs: texts, two fonts and the common menu data. Does
 * nothing if it was already started. */
void CWiiRemoteSave_Load(RemoteSave *self) {
    void *fontMgr;

    if (self->state == 0) {
        TextData_Create();
        fontMgr = gFontMgr;
        FontMgr_LoadFont(fontMgr, 1);
        FontMgr_LoadFont(fontMgr, 2);
        MenuData_Create();
        self->menuData = gMenuData;
        MenuData_Load(self->menuData);
        LayoutText_CreateInstance();
        CWiiRemoteSave_SetState(self, 1);
    }
}
