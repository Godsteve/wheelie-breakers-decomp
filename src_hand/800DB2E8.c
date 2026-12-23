typedef struct DestinyDraw {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ void *menuData;
} DestinyDraw;

extern void *gCardInfo;
extern void *gFontMgr;
extern void *gMenuData;
void CardInfo_Create(void *self);
void CardInfo_Load(void *self, const char *path);
void MenuData_Load(void *self);

/* Starts loading what the Destiny Draw setting screen needs: texts, two fonts, common menu data and card data.
 * Does nothing if it was already started. */
void CDestinyDraw_Load(DestinyDraw *self) {
    void *fontMgr;

    if (self->state == 0) {
        TextData_Create();
        fontMgr = gFontMgr;
        FontMgr_LoadFont(fontMgr, 1);
        FontMgr_LoadFont(fontMgr, 2);
        MenuData_Create();
        self->menuData = gMenuData;
        MenuData_Load(self->menuData);
        CardInfo_Create(gCardInfo);
        CardInfo_Load(gCardInfo, "/Card/CardInfo.dat");
        LayoutText_CreateInstance();
        CDestinyDraw_SetState(self, 1);
    }
}
