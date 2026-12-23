/* game/menu/tune_dekki_tune_menu.c  0x800D6924-0x800D69DC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D6924 size 0x44 proven: writes RTTI vtable lbl_8026F678 */
typedef struct TuneMenuBase {
    /* 0x00 */ void **vtable;
} TuneMenuBase;

extern void *__vt__CDekkiTuneMenu[];
void *CTuneProcBase_ctor(TuneMenuBase *self);
void CDekkiTuneMenu_Load(TuneMenuBase *self);

/* Constructor of the deck tuning menu; it starts loading the needed files at once. */
TuneMenuBase *CDekkiTuneMenu_ctor(TuneMenuBase *self) {
    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiTuneMenu;
    CDekkiTuneMenu_Load(self);
    return self;
}

/* 800D6968 size 0x74 proven: writes vtable, calls Release and base dtor */
#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

extern "C" {
extern void *__vt__CDekkiTuneMenu[];
void dtor_800C96C8(TuneProc *self, s32 flag);
void __dl__FPv(void *ptr);

/* Destructor of the deck tuning menu: releases its parts, then runs the destructor of the base class. flag > 0
 * also frees the object itself. */
TuneProc *CDekkiTuneMenu_dtor(TuneProc *self, s32 flag) {
    if (self != NULL) {
        *(void ***)self = __vt__CDekkiTuneMenu;
        self->release();
        dtor_800C96C8(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

#pragma cplusplus reset
