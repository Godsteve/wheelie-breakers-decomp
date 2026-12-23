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
