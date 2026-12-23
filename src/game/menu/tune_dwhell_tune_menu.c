/* game/menu/tune_dwhell_tune_menu.c  0x800DC0DC-0x800DC194. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DC0DC size 0x44 proven: writes RTTI vtable lbl_8026F828 */
typedef struct TuneMenuBase {
    /* 0x00 */ void **vtable;
} TuneMenuBase;

extern void *__vt__CDwhellTuneMenu[];
void *CTuneProcBase_ctor(TuneMenuBase *self);
void CDwhellTuneMenu_Load(TuneMenuBase *self);

/* Constructor of the Duel Runner tuning menu; it starts loading the needed files at once. */
TuneMenuBase *CDwhellTuneMenu_ctor(TuneMenuBase *self) {
    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDwhellTuneMenu;
    CDwhellTuneMenu_Load(self);
    return self;
}

/* 800DC120 size 0x74 proven: writes vtable, Release, base dtor */
#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

extern "C" {
extern void *__vt__CDwhellTuneMenu[];
void dtor_800C96C8(TuneProc *self, s32 flag);
void __dl__FPv(void *ptr);

/* Destructor of the Duel Runner tuning menu: releases its parts, then runs the destructor of the base class.
 * flag > 0 also frees the object itself. */
TuneProc *CDwhellTuneMenu_dtor(TuneProc *self, s32 flag) {
    if (self != NULL) {
        *(void ***)self = __vt__CDwhellTuneMenu;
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
