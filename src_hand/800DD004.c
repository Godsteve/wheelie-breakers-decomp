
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

