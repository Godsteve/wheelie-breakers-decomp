/* game/menu/menu_card_detail_panel.c  0x8010E034-0x8010E0B8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardDetailPanel_Init(CCardDetailPanel *self);
void CCardDetailPanel_Release(CCardDetailPanel *self);
CCardDetailPanel *CCardDetailPanel_ctor(CCardDetailPanel *self);
s32 CCardDetailPanel_dtor(CCardDetailPanel *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8010E034 size 0x30 proven: calls Init */
CCardDetailPanel *CCardDetailPanel_ctor(CCardDetailPanel *self) {
    CCardDetailPanel_Init(self);
    return self;
}

/* 8010E064 size 0x54 proven: Release then delete */
s32 CCardDetailPanel_dtor(CCardDetailPanel *self, s32 arg1) {
    if (self != NULL) {
        CCardDetailPanel_Release(self);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
