/* game/menu/tune_dwhell_tune_menu__800DC194.c: CDwhellTuneMenu_Load. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC194 size 0xBC proven: starts loads */
#include "wb/menu.h"

typedef struct DwhellTuneMenu {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x08 */ struct DwhellTuneMenu *owner;
    /* 0x0C */ void *view;
    /* 0x10 */ void *menuData;
    /* 0x14 */ void *proc;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C[3];
    /* 0x28 */ u8 unk28[0x48];
    /* 0x70 */ u8 unk70;
} DwhellTuneMenu;

extern void *gCardInfo;
extern void *gFontMgr;
extern void *gMenuData;
void *memset(void *dst, s32 value, u32 size);
void CardInfo_Create(void *self);
void CardInfo_Load(void *self, const char *path);
void MenuData_Load(void *self);

/* Clears the Duel Runner tuning menu and starts loading what it needs: texts, card data, two fonts and the
 * common menu data. */
void CDwhellTuneMenu_Load(DwhellTuneMenu *self) {
    void *fontMgr;

    TextData_Create();
    /* first screen is the menu itself */
    self->owner = self;
    self->unk70 = 0;
    self->unk6 = 0;
    self->menuData = NULL;
    self->state = 0;
    self->unk5 = 0;
    self->unk18 = 0;
    memset(self->unk1C, 0, sizeof(self->unk1C));
    CardInfo_Create(gCardInfo);
    CardInfo_Load(gCardInfo, "/Card/CardInfo.dat");
    fontMgr = gFontMgr;
    FontMgr_LoadFont(fontMgr, 1);
    FontMgr_LoadFont(fontMgr, 2);
    MenuData_Create();
    self->menuData = gMenuData;
    MenuData_Load(self->menuData);
    LayoutText_CreateInstance();
    memset(self->unk28, 0, sizeof(self->unk28));
}
