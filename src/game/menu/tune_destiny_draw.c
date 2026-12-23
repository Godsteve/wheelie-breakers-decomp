/* game/menu/tune_destiny_draw.c  0x800DB1A8-0x800DB37C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
s32 *CCardThumb_dtor(s32 *arg0, s32 arg1);
void *CDeckView_dtor(void *arg0, s32 arg1);
void CDestinyDraw_Release(void *arg0);
s32 CDestinyDraw_ctor(void *arg0);
s32 CDestinyDraw_dtor(s32 arg0, s32 arg1);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
s32 CYesNoWindow_dtor(s32 arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800DB1A8 size 0x28 tested: 0x34 object of CDestinyDrawTask | live: one call when Destiny Draw setting opens; the object goes to WaitLoad and Exec */
s32 CDestinyDraw_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x10) = 0;
    return (s32) arg0;
}

/* 800DB1D0 size 0x54 proven: Release then delete */
s32 CDestinyDraw_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CDestinyDraw_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800DB224 size 0xC4 proven: frees deck view, dialog, thumb, panes */
void CDestinyDraw_Release(void *arg0) {
    CTextPaneSet *temp_r3_3;
    s32 *temp_r3_2;
    s32 *temp_r3_4;
    s32 temp_r3;
    void *temp_r0;

    temp_r0 = M2C_FIELD(arg0, void **, 8);
    if (temp_r0 != NULL) {
        CDeckView_dtor(temp_r0, 1);
        M2C_FIELD(arg0, void **, 8) = NULL;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3 != 0) {
        CYesNoWindow_dtor(temp_r3, 1);
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 **, 0x14);
    if (temp_r3_2 != NULL) {
        CCardThumb_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, s32 **, 0x14) = NULL;
    }
    temp_r3_3 = M2C_FIELD(arg0, CTextPaneSet **, 0x18);
    if (temp_r3_3 != NULL) {
        CTextPaneSet_dtor(temp_r3_3, 1);
        M2C_FIELD(arg0, CTextPaneSet **, 0x18) = NULL;
    }
    CCardInfoWindow_DeleteInstance();
    temp_r3_4 = M2C_FIELD(arg0, s32 **, 0x20);
    if (temp_r3_4 != NULL) {
        G3dResource_dtor(temp_r3_4, 1);
        M2C_FIELD(arg0, s32 **, 0x20) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 4) = 0;
}

/* 800DB2E8 size 0x94 proven: starts loads */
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
