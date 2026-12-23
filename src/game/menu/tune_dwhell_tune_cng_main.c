/* game/menu/tune_dwhell_tune_cng_main.c  0x800DD004-0x800DD0B4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneCngMain_Release(void *arg0);
s32 CDwhellTuneCngView_dtor(s32 arg0, s32 arg1);

/* 800DD004 size 0x60 proven: writes RTTI vtable lbl_8026F8F8 */
typedef struct DwhellTuneCngMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 state;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void *view;
    /* 0x10 */ s8 cursor;
    /* 0x14 */ s32 bikeCount;
    /* 0x18 */ s16 cardCount;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 bikeIds[16];
} DwhellTuneCngMain; /* size 0x40 */

extern void *__vt__CDwhellTuneCngMain[];
void *CTuneProcBase_ctor(DwhellTuneCngMain *self);
/* Constructor of the "change Duel Runner" screen: no view yet, cursor 0, state 1 (loading). */
DwhellTuneCngMain *CDwhellTuneCngMain_ctor(DwhellTuneCngMain *self) {
    CTuneProcBase_ctor(self);
    self->state = 0;
    self->vtable = __vt__CDwhellTuneCngMain;
    self->unk8 = 0;
    self->view = NULL;
    self->unk1C = 0;
    self->cursor = 0;
    self->bikeCount = 0;
    if (self->state == 0) {
        self->state = 1;
    }
    return self;
}

/* 800DD064 size 0x50 proven: vtable slot +14 of RTTI class CDwhellTuneCngMain */
void CDwhellTuneCngMain_Release(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r0 != 0) {
        CDwhellTuneCngView_dtor(temp_r0, 1);
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
    }
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
