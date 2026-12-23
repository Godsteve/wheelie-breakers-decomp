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
