void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CKonamiLogoTask[];

typedef struct CKonamiLogoTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
} CKonamiLogoTask;

/* Constructor of the task that shows the KONAMI logo. The logo and its file are made later. */
void *CKonamiLogoTask_ctor(CKonamiLogoTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->menu = 0;
    self->vtable = __vt__CKonamiLogoTask;
    self->menuCommon = 0;
    return self;
}
