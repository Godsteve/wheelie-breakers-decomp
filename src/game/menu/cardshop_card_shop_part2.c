/* game/menu/cardshop_card_shop_part2.c  0x800C9D04-0x800C9D98. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardShop_Load(CCardShop *self);
void CCardShop_SetState(CCardShop *self, s8 arg1);
void CardInfo_Create(void *self);
void CardInfo_Load(void *self, const char *path);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void LayoutText_CreateInstance(void);
void MenuData_Create(void);
void MenuData_Load(void *self);
s32 TextData_Create(void);
extern void *gCardInfo;
extern void *gFontMgr;
extern void *gMenuData;

/* 800C9D04 size 0x94 proven: starts loading text, /Card/CardInfo.dat, fonts, menu data */
/* Requests all files of the shop: texts, card data, two fonts and the menu files. This is only done in state 0;
 * then the state changes to 1, which waits for them. */
void CCardShop_Load(CCardShop *self) {
    void *fontMgr;

    if (self->state == 0) {
        TextData_Create();
        CardInfo_Create(gCardInfo);
        CardInfo_Load(gCardInfo, "/Card/CardInfo.dat");
        fontMgr = gFontMgr;
        FontMgr_LoadFont(fontMgr, 1);
        FontMgr_LoadFont(fontMgr, 2);
        MenuData_Create();
        self->menuCommon = gMenuData;
        MenuData_Load(self->menuCommon);
        LayoutText_CreateInstance();
        CCardShop_SetState(self, 1);
    }
}
