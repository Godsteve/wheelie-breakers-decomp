/* game/menu/tune_dekki_edit_main.c  0x800D7C4C-0x800D7D60. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
void CDekkiEditMain_Release(void *arg0);
void *CDekkiEditView_dtor(void *arg0, s32 arg1);
s32 CScrollList_dtor(CScrollList *self, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);

/* 800D7C4C size 0x90 proven: writes RTTI vtable lbl_8026F728 */
typedef struct DekkiEditMain {
    /* 0x000 */ void **vtable;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 unk5;
    /* 0x008 */ void *unk8;
    /* 0x00C */ void *unkC;
    /* 0x010 */ void *unk10;
    /* 0x014 */ void *unk14;
    /* 0x018 */ void *unk18;
    /* 0x01C */ void *unk1C;
    /* 0x020 */ void *unk20;
    /* 0x024 */ void *owner;
    /* 0x028 */ void *unk28;
    /* 0x02C */ void *unk2C;
    /* 0x030 */ u8 unk30[0xC0];
    /* 0x0F0 */ void *unkF0;
    /* 0x0F4 */ s32 unkF4[4];
} DekkiEditMain;

extern void *__vt__CDekkiEditMain[];
void *CTuneProcBase_ctor(DekkiEditMain *self);
void *memset(void *dst, s32 value, u32 size);

/* Constructor of the deck edit screen. tab (0 deck, 1 trunk) and filter are the values from the last visit; all
 * parts are created later. */
DekkiEditMain *CDekkiEditMain_ctor(DekkiEditMain *self, void *owner, u8 tab, u8 filter) {
    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiEditMain;
    self->owner = owner;
    self->unk4 = tab;
    self->unk2C = NULL;
    self->unk28 = NULL;
    self->unkF0 = NULL;
    memset(self->unkF4, 0, sizeof(self->unkF4));
    self->unk5 = filter;
    self->unk8 = NULL;
    self->unk10 = NULL;
    self->unkC = NULL;
    self->unk18 = NULL;
    self->unk14 = NULL;
    self->unk20 = NULL;
    self->unk1C = NULL;
    return self;
}

/* 800D7CDC size 0x84 proven: vtable slot +14 of RTTI class CDekkiEditMain */
void CDekkiEditMain_Release(void *arg0) {
    CScrollList *temp_r0;
    void *temp_r3;
    void *temp_r3_2;

    temp_r0 = M2C_FIELD(arg0, CScrollList **, 0x2C);
    if (temp_r0 != NULL) {
        CScrollList_dtor(temp_r0, 1);
        M2C_FIELD(arg0, CScrollList **, 0x2C) = NULL;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x28);
    if (temp_r3 != NULL) {
        CDekkiEditView_dtor(temp_r3, 1);
        M2C_FIELD(arg0, void **, 0x28) = NULL;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0xF0);
    if (temp_r3_2 != NULL) {
        MenuDialogOk_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, void **, 0xF0) = NULL;
    }
    CCardInfoWindow_DeleteInstance();
}
