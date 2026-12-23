/* game/menu/tune_dekki_select_main_cpu.c  0x800F6F54-0x800F6FEC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800F6F54 size 0x98 proven: writes RTTI vtable lbl_80274300 */
extern void *__vt__CDekkiSelectMainCpu[];
extern const char lbl_80259C24[]; /* card info file name */
extern void *gFontMgr;
extern void *gMenuData;
extern void *gCardInfo;
void *CTuneProcBase_ctor(void *self);
void FontMgr_LoadFont(void *self, s32 font);
void MenuData_Create(void);
void MenuData_Load(void *self);
void CardInfo_Create(void *self);
void CardInfo_Load(void *self, const char *path);
s32 TextData_Create(void);
void LayoutText_CreateInstance(void);

typedef struct DekkiSelectMainCpu {
    /* 0x0 */ void **vtable;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} DekkiSelectMainCpu;

/* Constructor of the recipe select screen for one player. Starts loading the fonts, the menu files, the card
 * data and the texts. */
void *CDekkiSelectMainCpu_ctor(DekkiSelectMainCpu *self) {
    CTuneProcBase_ctor(self);
    self->unkC = 0;
    self->vtable = __vt__CDekkiSelectMainCpu;
    self->unk4 = 0;
    {
        void *fonts = gFontMgr;

        FontMgr_LoadFont(fonts, 1);
        FontMgr_LoadFont(fonts, 2);
    }
    MenuData_Create();
    MenuData_Load(gMenuData);
    /* card data and texts are needed for the recipe list */
    CardInfo_Create(gCardInfo);
    CardInfo_Load(gCardInfo, lbl_80259C24);
    TextData_Create();
    LayoutText_CreateInstance();
    return self;
}
