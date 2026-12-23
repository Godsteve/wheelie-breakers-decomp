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
